# TechsPassion Arm MG996R

A 3D-printed robot arm with five **MG996R** servos, a **PCA9685** servo board and an **ESP32-S3 camera board**
riding on the gripper. The arm hosts its own web page: open it on your phone or computer and control the arm while
you watch through the gripper's camera. No app, no cloud.

![The TechsPassion Arm with the ESP32-S3-CAM on the gripper](images/arm.png)

## What it can do

- **Live camera** from the gripper, plus photos
- **Smooth motion**: joints speed up and slow down gently, and move together so they all arrive at once
- **Rest and Ready**: it starts at a safe Rest position you choose, lifts to Ready (all joints at 90°) for every move,
  and settles back to Rest
- **Built-in moves**: wave, nod, shake, bow, look around, dance, gripper snap, pick and place, stretch
- **Your own poses**: save up to 30 and play them back, once or in a loop
- **Follow and catch**: click a coloured object in the picture; the arm follows it, or reaches, grabs and lifts it
- **Safe limits** for every joint, with a slow test mode to find them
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
2. **Fill in `secrets.h`**: your 2.4 GHz Wi-Fi, a hotspot password (8+ characters) and an upload password.
   Wi-Fi uploads stay off until you change `CHANGE_ME`.
3. **Board settings**: ESP32S3 Dev Module, PSRAM **OPI PSRAM**, any partition scheme with OTA.
4. **Upload** over USB the first time. After that, over Wi-Fi: `.\upload.ps1 -Arm <the arm's address>`.

> Don't commit your real `secrets.h`. If you fork this repo, run `git update-index --skip-worktree secrets.h`.

## First start

1. Power it on. The serial monitor (115200) prints the address to open, or try `http://techspassion-arm.local`.
   No Wi-Fi? Join the `TPArm` hotspot and open `http://192.168.4.1`.
2. Every joint starts limited to 45°–135°. Turn on **Test limits** to find the real ones slowly, then use
   **Min here** / **Max here**.
3. Put the arm in a safe resting position (on the desk, little weight on the servos) and press **Use as rest**
   on each joint.
4. Try the moves one at a time with the arm clear of everything.

**Follow and catch**: click the object to pick its colour, hold it between the open jaws and press
**Teach grab spot**, then **Catch it**. Bright, plain colours work best. MG996R servos can lift light things only
(about 50–100 g close to the base).

## License

MIT, see [LICENSE](LICENSE). Made by [TechsPassion](https://www.youtube.com/@techs.passion).
