# TechsPassion Arm MG996R

A 3D-printed robot arm with five **MG996R** servos, driven by a **PCA9685** servo board and controlled by an
**ESP32-S3 camera board** that rides on the gripper. The arm serves its own web page, so you can control it from
any phone or computer browser on your Wi-Fi, with the live camera view from the gripper.

No app to install and no cloud. The arm hosts everything itself.

## Features

- **Live camera from the gripper** (MJPEG on its own server, so the video never slows down the controls), with
  picture size, flip, mirror, quality and Save photo
- **Smooth motion**: every joint speeds up and slows down gently, and when several joints move together they are
  timed to arrive at the same moment. Speed and Softness sliders
- **Control**: a slider and ±1 / ±5 buttons per joint, gripper Open / Close, keyboard keys on desktop
- **Rest and Ready**: Rest is a safe position you choose (for example the arm lying on the desk); Ready lifts every
  joint to 90°. The arm wakes up at Rest, one servo after another, so they never all pull current at once
- **Limits for every joint**, saved on the arm, with a slow **Test limits** mode to find them safely
- **Built-in moves**: Wave, Nod yes, Shake no, Bow, Look around, Dance, Gripper snap, Pick and place, Stretch.
  Each one goes Rest → Ready → move → Ready → Rest, and always stays inside your limits
- **Poses**: save up to 30 poses and play them back once or in a loop
- **Follow and catch**: click a coloured object in the camera picture; the arm follows it, and in Catch mode it
  reaches, closes the gripper and lifts it (the picture is analysed in your browser)
- **RGB light** on the board: on/off, colour, brightness
- **Wi-Fi fallback hotspot** when it can't reach your Wi-Fi
- **Over-the-air (OTA) updates**: send new code over Wi-Fi once the arm is built. The PCA9685 keeps holding the
  servos while the ESP32 restarts, so the arm doesn't drop

## Hardware

| Part | Notes |
|---|---|
| ESP32-S3-WROOM CAM board (N16R8) | 16 MB flash, 8 MB OPI PSRAM, OV2640 or OV3660 camera, RGB LED on GPIO 48 |
| PCA9685 16-channel servo board | I2C address `0x40` (no address pads soldered) |
| 5 × MG996R servos | base, shoulder, elbow, wrist, gripper |
| 2S Li-ion battery (7.4 V) | for example 2 × 18650 in a holder |
| 6 V step-down regulator, 10 A or more | servo power only. One MG996R can pull 2.5 A when it strains |
| 5 V step-down regulator, about 2 A | ESP32 power |
| Power switch, 1000 µF capacitor | the capacitor goes across the servo power at the PCA9685 |
| 3D-printed parts | the arm, the deck and the ESP32 holder for the gripper |

## Wiring

| PCA9685 | ESP32-S3-CAM |
|---|---|
| SDA | GPIO 2 |
| SCL | GPIO 1 |
| VCC | 3V3 (**not** 5 V: the board's pull-ups go to VCC, and the ESP32 pins only take 3.3 V) |
| GND | GND |
| OE | not connected |

Servos on the PCA9685: **channel 0 base, 1 shoulder, 2 elbow, 3 wrist, 4 gripper**. Brown/black wire to GND,
red to V+, orange/yellow to PWM.

Power:

```
2S battery ──┬── switch ──┬─► 6 V regulator (10 A) ─► PCA9685 blue screw terminal ─► servos
             │            │
             │            └─► 5 V regulator (2 A) ─► ESP32 5V pin
             │                                        └─ ESP32 3V3 ─► PCA9685 VCC
             └── all grounds joined (battery −, both regulators, PCA9685, ESP32)
```

- Feed the servos through the PCA9685's **screw terminal** with thick wire, never through the thin header pins.
- Don't power the ESP32 from the servo supply: the voltage dips when the servos start and the ESP32 resets.
- With the ESP32 on the gripper, run one 5-wire cable up the arm (5 V, GND, 3V3, SDA, SCL) with some slack at
  every joint.

## Software setup

### 1. Arduino IDE and the ESP32 core

Install the Arduino IDE 2, then in **Boards Manager** install **esp32 by Espressif Systems**, version **3.x**
(tested with 3.3.12). No extra libraries are needed: the camera, web server, Wi-Fi, mDNS, Preferences and
Update libraries come with the ESP32 core, and the PCA9685 is driven directly.

### 2. Your Wi-Fi and passwords

Open `secrets.h` and fill it in:

```cpp
#define WIFI_SSID     "YOUR_WIFI_NAME"      // must be a 2.4 GHz network
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define AP_SSID       "TPArm"               // the arm's own hotspot
#define AP_PASSWORD   "password"            // at least 8 characters, change it
#define OTA_PASSWORD  "CHANGE_ME"           // Wi-Fi uploads stay off until you change it
```

> Once your real passwords are in `secrets.h`, don't commit or share it. If you fork this repo, run
> `git update-index --skip-worktree secrets.h` so git ignores your local changes to it.

### 3. Board settings

| Setting | Value |
|---|---|
| Board | **ESP32S3 Dev Module** |
| PSRAM | **OPI PSRAM** |
| Partition Scheme | any scheme with OTA, for example the default |

### 4. Upload

The first time, upload over the USB cable from the Arduino IDE (or `.\upload.ps1 -Usb COM4` on Windows).
After that, send new code over Wi-Fi:

```powershell
.\upload.ps1 -Arm 192.168.x.x     # compile, then upload over Wi-Fi to the arm's address
.\upload.ps1 -CompileOnly
```

`upload.ps1` uses the arduino-cli that comes with the Arduino IDE 2 and posts the compiled file to
`http://<arm>/update` with your `OTA_PASSWORD`.

## Using the arm

1. Power it on. The serial monitor (115200) shows the address, for example `Open http://192.168.1.50`.
   `http://techspassion-arm.local` also works on most computers.
2. Until you save your own, every joint is limited to 45°–135° and Rest is 90° (gripper 45°).
3. **Find the limits**: turn on **Test limits** (slow, 15°/s, 0–180°), move each joint with +1 / −1 until it
   just touches something or the servo buzzes, back off 2–3°, then press **Min here** or **Max here**.
4. **Set Rest**: move the arm to a safe resting position (on the desk, little weight on the servos) and press
   **Use as rest** for each joint.
5. Try the moves one at a time with the arm clear of everything. If a joint turns the other way on your build,
   change the signs for that joint in the moves (`ACTS` in the .ino).

### Hotspot mode

If the arm can't join your Wi-Fi within 20 seconds, or `WIFI_SSID` is empty, it starts its own network
(`TPArm` by default). Join it and open `http://192.168.4.1`.

### Follow and catch

1. Click the object in the camera picture to pick its colour. A bright, plain colour on a plain background works best.
2. **Follow** turns the base and wrist to keep it at the grab spot. Tick **Swap left/right** or **Swap up/down**
   if the arm moves away from it.
3. For **Catch**, hold the object between the open jaws and press **Teach grab spot** (the camera only needs to
   see the object there, not the jaws). Press **Test forward**: if the arm pulls back, tick **Swap forward**.
4. **Catch it**: the arm lifts to Ready, opens, lines up, reaches until the object looks as big as when you taught
   it, closes and lifts.

MG996R servos can only lift light things with an arm this long: roughly 50–100 g close to the base, and almost
nothing at full reach.

## Web API

All `GET` unless noted. Every reply is JSON.

| Path | What it does |
|---|---|
| `/state` | everything: joints (position, target, rest, limits), settings, poses, moves |
| `/set?j=0..4&a=deg` | move one joint |
| `/jog?b=&s=&e=&w=&g=` | small moves (max 10° each) from where the joints are heading |
| `/home` | go to Rest (gently) |
| `/act?name=wave&loop=0` | play a built-in move (`ready` lifts to Ready and stays) |
| `/center` | every joint to 90° (for fitting the servo horns) |
| `/hold`, `/relax` | stop where it is; let every servo go limp |
| `/grip?open=1` | open or close the gripper |
| `/motion?speed=&accel=&gmax=` | speed (°/s), softness (°/s²), which way the gripper opens |
| `/cfg?j=&home=&min=&max=` | save Rest and limits (`here=1`, `minhere=1`, `maxhere=1` use the current position) |
| `/test?on=1` | Test limits mode |
| `/seq?op=add\|del\|go\|play\|stop\|clear` | poses |
| `/cam?fs=qvga\|vga\|svga\|xga&vf=&hm=&q=` | camera settings |
| `/light?on=&c=rrggbb&lv=` | the board's RGB light |
| `:81/stream`, `:81/capture` | camera video and a single photo |
| `POST /update` | new firmware, header `X-OTA-Password` |

## License

MIT, see [LICENSE](LICENSE). Made by [TechsPassion](https://www.youtube.com/@techs.passion).
