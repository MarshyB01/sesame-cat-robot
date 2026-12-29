# Quadrupedal Cat Robot (Sesame fork)

A cat-like walking robot based on the open-source [Sesame robot](https://github.com/dorianborian/sesame-robot). I modified the firmware, added animations and enlarged the frame to make room for the wiring.

![Cat robot, view 1](images/sesame1.jpg)

![Cat robot, view 2](images/sesame2.jpg)

![Cat robot, view 3](images/sesame3.jpg)

![Cat robot, view 4](images/sesame4.jpg)

## Code
- `sesame-firmware-main/`: modified robot firmware
- `tests/testmotor/`: serial tool for moving each servo

## Hardware
Lolin/WeMos ESP32-S2 Mini, 8x MG90S servos, 0.96" SSD1306 OLED, 5 V buck converter

## Setup
1. Install the ESP32 board package and the ESP32Servo, Adafruit GFX and Adafruit SSD1306 libraries.
2. Set the WiFi names and passwords at the top of `sesame-firmware-main.ino`.
3. Upload, join the robot's WiFi network and open the control page.

## Credit and license
The original project is by its authors at [dorianborian/sesame-robot](https://github.com/dorianborian/sesame-robot) and is licensed under Apache 2.0. This version keeps that license.

Part of [my portfolio](https://marshyb01.github.io/).
