# Robotic Arm Controller (ESP32 + Bluetooth)

A website that controls 8 two-motor robotic arms (16 MG996R 360 servos) over Bluetooth,
through an ESP32 and a PCA9685 16-channel servo board. All arms can move together,
or you can pick one arm.

**Website:** https://sarthak150.github.io/robotic-arm-controller/

## What you can do

- Set Motor 1 (base) and Motor 2 (top) for all 8 arms at once, or for a single arm
- See a live drawing of every arm
- Save 4 positions (P1–P4) and play them in a loop (the loop runs on the ESP32)
- STOP ALL MOTORS button
- Calibrate each 360 motor from the page (stop pulse, spin power, speed), saved in the ESP32
- Set zero / Nudge to fix drift

## Which browsers work

Web Bluetooth works in **Chrome** or **Edge** on Android, Windows, Mac, Linux and ChromeOS.
It does **not** work in Safari or on iPhone/iPad. On iPhone, use the free **Bluefy** browser app.
Bluetooth must be on (and on Android, Location too).

## Hardware

| Part | Notes |
|---|---|
| ESP32 Dev Module | Runs the Bluetooth (BLE) server |
| PCA9685 16-channel servo board | SDA → GPIO21, SCL → GPIO22, VCC → 3.3 V, GND → GND |
| 16 × MG996R 360 servos | Arm 1 = CH0 (base) + CH1 (top), Arm 2 = CH2 + CH3, … Arm 8 = CH14 + CH15 |
| 5–6 V power supply, 10 A or more | To the PCA9685 V+ terminal. Join its GND to the ESP32 GND. Never power servos from the ESP32. |

## Setup

1. In Arduino IDE install the **ESP32 board package** (Espressif) and the
   **Adafruit PWM Servo Driver Library**.
2. Open `firmware/arm_ble_controller/arm_ble_controller.ino`.
   Select **ESP32 Dev Module**. If the sketch is too big, set
   **Tools → Partition Scheme → Huge APP**. Upload.
3. Open the website in Chrome, tap **Connect**, choose **RobotArm**.
4. Open **Calibrate motors** and, for each motor:
   - tap **− 5 / + 5** until the motor is completely still (stop pulse)
   - tap **Spin forward 1 s**, type how many degrees it turned; same for **Spin back 1 s**
   - tap **Save calibration**. Tip: calibrate one motor, tick "use for all 16",
     then fix only the stop pulse of the others.
5. Tap **STOP**, stand every arm straight up by hand, tap **Set zero**.
6. Set angles, save positions, play the loop.

## About 360 servos

A 360 (continuous rotation) servo has no angle sensor: it only spins or stops.
The ESP32 spins each motor for *degrees ÷ measured speed* and keeps an estimate
of the angle. After calibration it works, but positions drift slowly and a stopped
360 servo does not hold its position under load. For exact angles, add an AS5600
magnetic encoder per joint, or use standard 180° servos.

## Customising

At the top of the sketch, under **MY SETTINGS**: Bluetooth name (keep it starting with
`RobotArm`), angle limits, loop hold time, channel mapping, and `INVERT_` for motors
that turn the wrong way. Website colours are in the `:root` block at the top of `index.html`.

## Bluetooth protocol

Nordic UART service (`6e400001-b5a3-f393-e0a9-e50e24dcca9e`), text lines ending in `\n`.
The full command list is in the comment at the top of the sketch.
