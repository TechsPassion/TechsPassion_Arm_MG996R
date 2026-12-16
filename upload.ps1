# Compile the arm firmware and send it to the arm.
#
#   .\upload.ps1                      compile, then upload over Wi-Fi (finds the arm by name or its last address)
#   .\upload.ps1 -Arm 192.168.0.50  compile, then upload over Wi-Fi to this address
#   .\upload.ps1 -Usb COM4            compile, then upload over the USB cable (first time, or rescue)
#   .\upload.ps1 -CompileOnly         only compile
#
# The Wi-Fi upload sends the file to http://<arm>/update with the password from secrets.h.
param(
  [string]$Arm = '',
  [string]$Usb = '',
  [switch]$CompileOnly
)
$ErrorActionPreference = 'Stop'
$here  = $PSScriptRoot
# arduino-cli from Arduino IDE 2 (installed for all users or just you), or one on the PATH
$cli = @(
  'C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe',
  "$env:LOCALAPPDATA\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
) | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $cli) { $cli = (Get-Command arduino-cli -ErrorAction SilentlyContinue).Source }
if (-not $cli) { throw 'arduino-cli not found: install Arduino IDE 2 (this script is for Windows).' }
$cfg   = "$env:USERPROFILE\.arduinoIDE\arduino-cli.yaml"
$fqbn  = 'esp32:esp32:esp32s3:PSRAM=opi'
$name  = Split-Path $here -Leaf                  # the sketch: folder and .ino share the name (TechsPassion_Arm_MG996R)
$build = "$env:LOCALAPPDATA\tp-arm-build-$name"   # outside OneDrive: thousands of small files
$bin   = "$build\$name.ino.bin"
$last  = "$here\.arm-address"                    # the address that worked last time

& $cli --config-file $cfg compile --fqbn $fqbn --build-path $build $here
if ($LASTEXITCODE -ne 0) { throw 'Compile failed, nothing was uploaded.' }
if ($CompileOnly) { return }

if ($Usb) {
  & $cli --config-file $cfg upload --fqbn $fqbn -p $Usb --input-dir $build $here
  if ($LASTEXITCODE -ne 0) { throw 'USB upload failed.' }
  return
}

function Test-Arm($address) {
  try { (Invoke-RestMethod "http://$address/status" -TimeoutSec 3).fw } catch { $null }
}

$tries = @($Arm)
if (Test-Path $last) { $tries += (Get-Content $last -Raw).Trim() }
$tries += 'techspassion-arm.local', '192.168.4.1'
$target = $null
foreach ($t in ($tries | Where-Object { $_ } | Select-Object -Unique)) {
  $fw = Test-Arm $t
  if ($fw) { $target = $t; Write-Host "Arm found at $t (firmware $fw)"; break }
}
if (-not $target) { throw 'Arm not found. Give its address (see README): .\upload.ps1 -Arm 192.168.x.x' }

$m = Select-String -Path "$here\secrets.h" -Pattern '^\s*#define\s+OTA_PASSWORD\s+"([^"]+)"' | Select-Object -First 1
if (-not $m) { throw 'OTA_PASSWORD is missing in secrets.h' }
$pass = $m.Matches[0].Groups[1].Value

$size = (Get-Item $bin).Length
Write-Host "Uploading $([math]::Round($size / 1KB)) KB over Wi-Fi..."
# the password goes to curl in a short-lived file in your own temp folder, not on the command line
# where other programs could read it
$hdr = Join-Path $env:TEMP ("tp-arm-" + [guid]::NewGuid() + '.txt')
[IO.File]::WriteAllText($hdr, "header = `"X-OTA-Password: $pass`"`n", (New-Object Text.UTF8Encoding $false))
try {
  $reply = & curl.exe --silent --show-error --max-time 180 -K $hdr -H 'Content-Type: application/octet-stream' -H 'Expect:' --data-binary "@$bin" "http://$target/update"
} finally { Remove-Item $hdr -Force -ErrorAction SilentlyContinue }
if ($LASTEXITCODE -ne 0 -or $reply -notmatch '^OK') { throw "Upload failed: $reply" }
Write-Host 'Uploaded. The arm is restarting...'

Start-Sleep -Seconds 8
for ($i = 0; $i -lt 15; $i++) {
  $fw = Test-Arm $target
  if ($fw) { Set-Content $last $target; Write-Host "Arm is back (firmware $fw)."; return }
  Start-Sleep -Seconds 2
}
throw 'The upload went through, but the arm has not answered again yet. Check the serial port.'
