# TechsPassion Arm MG996R

A 3D-printed robot arm with five **MG996R** servos, a **PCA9685** servo board and an **ESP32-S3 camera board**
riding on the gripper. The arm hosts its own web page: open it on your phone or computer and control the arm while
you watch through the gripper's camera. No app, no cloud.

- **Build video:** [I Built a 3D Printed Robot Arm That Can See](https://youtu.be/U-iNxv_DoQw)
- **3D print files (STL):** [Thingiverse](https://www.thingiverse.com/thing:7453053)
- **Parts list:** [Amazon](https://amzn.to/4lZIsEG) (affiliate link)

![The TechsPassion Arm with the ESP32-S3-CAM on the gripper](images/arm.png)

## What it can do

- **Live camera** from the gripper, plus photos saved straight from the page
- **Smooth motion**: joints speed up and slow down gently, and move together so they all arrive at once
- **Rest and Ready**: it starts at a safe Rest position you choose; every built-in move lifts to Ready (arm joints at
  90°, gripper closed), plays, and settles back to Rest
- **Built-in moves**: wave, nod, shake, bow, look around, dance, gripper snap, pick and place, stretch
- **Your own poses**: save up to 30 and play them back, once or in a loop
- **Follow and catch**: click a coloured object in the picture; the arm follows it, or reaches, grabs and lifts it
- **Safe limits** for every joint, with a slow test mode to find them. A joint never runs past its limit, even when
  you pull a slider back in a hurry
- **RGB light**, **Wi-Fi hotspot** fallback and **updates over Wi-Fi**

![The arm's web page](images/web-page.jpg)

## Parts

| Part | Notes |
|---|---|
| ESP32-S3-WROOM CAM board (N16R8) | OV2640 or OV3660 camera, 8 MB PSRAM |
| PCA9685 servo board | I2C address `0x40` |
| 5 × MG996R servos | base, shoulder, elbow, wrist, gripper |
| 2S Li-ion battery (7.4 V) | e.g. 2 × 18650 in a holder, with a switch |
| 6 V regulator, 10 A or more | servos only |
| 5 V regulator, about 2 A | ESP32 only |
| 1000 µF capacitor | across the servo power at the PCA9685 |
| 3D-printed parts | arm, gripper and the ESP32 holder for the gripper |

## Wiring

![Wiring diagram](images/wiring-diagram.svg)

| PCA9685 | ESP32-S3-CAM |
|---|---|
| SDA | GPIO 2 |
| SCL | GPIO 1 |
| VCC | 3V3 |
| GND | GND |

Servos plug into PCA9685 channels **0 base, 1 shoulder, 2 elbow, 3 wrist, 4 gripper**.

## Setup

1. **Arduino IDE 2** with **esp32 by Espressif Systems 3.x** (tested with 3.3.12). No extra libraries needed.
2. **Copy `secrets.h.example` to `secrets.h`** and fill it in: your 2.4 GHz Wi-Fi, a hotspot password
   (8+ characters) and an upload password. Wi-Fi uploads stay off until you change `CHANGE_ME`.
   `secrets.h` is ignored by git, so your passwords stay on your computer.
3. **Board settings**: ESP32S3 Dev Module, PSRAM **OPI PSRAM**, the default partition scheme (the sketch uses about
   82% of it, with room for updates over Wi-Fi).
4. **Upload** over USB the first time. After that, over Wi-Fi: `.\upload.ps1 -Arm <the arm's address>`
   (Windows with Arduino IDE 2; on other systems export the .bin from the IDE and POST it to `/update` with the
   header `X-OTA-Password`).

## First start

1. Power it on. The serial monitor (115200) prints the address to open, or try `http://techspassion-arm.local`.
   No Wi-Fi? Join the hotspot (`TPArm` unless you renamed it in `secrets.h`) and open `http://192.168.4.1`.
2. A new arm with nothing saved stays relaxed at power-on. Press **All to 90°** to fit the servo horns with every
   joint in the middle of its travel. Every joint starts limited to 45°–135°. Turn on **Test limits** to find the real ones slowly, then use
   **Min here** / **Max here**.
3. Put the arm in a safe resting position (on the desk, little weight on the servos) and press **Use as rest**
   on each joint.
4. Try the moves one at a time with the arm clear of everything.

**Follow and catch**: click the object to pick its colour, hold it between the open jaws and press
**Teach grab spot**. Press **Test forward** once: if the arm pulls back instead of reaching, tick **Swap forward**
(and **Swap left/right** or **Swap up/down** if Follow moves the wrong way). Then **Catch it**. Bright, plain colours work best. MG996R servos can lift light things only
(about 50–100 g close to the base).

## Your own scripts

The page talks to the arm with simple web requests, for example `/state`, `/home`, `/set?j=0&a=90`,
`/act?name=wave`, `/jog?b=5` and `/capture` (a photo). Commands need the header `X-Arm: 1`, so another web site
open in your browser can't move the arm:

```
curl -H "X-Arm: 1" http://techspassion-arm.local/act?name=wave
```

## License

MIT, see [LICENSE](LICENSE). Made by [TechsPassion](https://www.youtube.com/@techs.passion).
