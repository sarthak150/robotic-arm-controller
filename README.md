# Robotic Arm Controller (ESP32 · Bluetooth / USB / Wi‑Fi)

A website that controls 8 two-motor robotic arms (16 MG996R servos, normal 180° or 360° continuous) through an ESP32
and a PCA9685 16-channel servo board. Connect by **Bluetooth**, **USB cable** or **Wi‑Fi**. All arms can move together,
or you can pick one arm.

**Website:** https://sarthak150.github.io/robotic-arm-controller/

## What you can do

- Set Motor 1 (base) and Motor 2 (top) for all 8 arms at once, or for a single arm
- See a live drawing of every arm
- Save 4 positions (P1–P4) and play them in a loop (the loop runs on the ESP32)
- STOP ALL MOTORS button
- Motor check: at power-on every motor moves a little, one after another; all motors wiggle when the website connects; **Test one by one** / **Wiggle all** buttons
- Calibrate each 360 motor from the page (stop pulse, spin power, speed), saved in the ESP32
- Set zero / Nudge to fix drift

## Three ways to connect

| Way | Works on | How |
|---|---|---|
| **Bluetooth** | Chrome on Android, Windows, Mac, Linux (iPhone: **Bluefy** app) | Open the website, tap **Bluetooth**, pick **ESP32_Antenna**. On Android turn on Location and allow Chrome "Nearby devices". |
| **USB cable** | Chrome or Edge on a computer | Plug the ESP32 into the computer, close the Arduino Serial Monitor, open the website, tap **USB cable**, pick the ESP32's port. |
| **Wi‑Fi** | Any browser, any phone | The ESP32 serves the same page. Put your Wi‑Fi name/password in the sketch, then open **http://robotarm.local** or the IP shown in the Serial Monitor. No router? Join Wi‑Fi **ESP32_Control** (password `Antenna123`) and open **http://192.168.4.1**. On the website, **Wi‑Fi** lets you type the address and opens it. |

## Hardware

| Part | Notes |
|---|---|
| ESP32 Dev Module | Runs the Bluetooth (BLE) server |
| PCA9685 16-channel servo board | SDA → GPIO21, SCL → GPIO22, VCC → 3.3 V, GND → GND |
| 16 × MG996R servos (180° or 360°) | Arm 1 = CH0 (base) + CH1 (top), Arm 2 = CH2 + CH3, … Arm 8 = CH14 + CH15 |
| 5–6 V power supply, 10 A or more | To the PCA9685 V+ terminal. Join its GND to the ESP32 GND. Never power servos from the ESP32. |

## Setup

### Easiest: install from the website (no Arduino IDE)

1. Plug the ESP32 into a computer by USB.
2. Open the website in **Chrome** or **Edge** on that computer.
3. Scroll to **Install or update the ESP32 code**, tap **Install ESP32 code**, pick the ESP32's port.
   Tick "Erase" only on the first install. If it is not found, hold the ESP32's **BOOT** button while installing.
4. Tap **USB cable** (or Bluetooth) to connect, then tap **Wi‑Fi** and enter your Wi‑Fi name and password
   to put the ESP32 on your Wi‑Fi. Its address is shown there.

The installer file is built automatically by GitHub Actions from `firmware/arm_controller/` on every push.

### Or with Arduino IDE

1. Install the **ESP32 board package** (Espressif) **version 3.3.4** (version 4 changed the Bluetooth library)
   and the **Adafruit PWM Servo Driver Library**.
2. Download the folder `firmware/arm_controller/` (both `arm_controller.ino` and `page.h`)
   and open `arm_controller.ino`.
3. Select **ESP32 Dev Module** and **Tools → Partition Scheme → Huge APP (3MB No OTA)**. Upload.

### Then

1. Connect by Bluetooth, USB cable or Wi‑Fi.
2. Open **Calibrate motors** and, for each motor:
   - tap **− 5 / + 5** until the motor is completely still (stop pulse)
   - tap **Spin forward 1 s**, type how many degrees it turned; same for **Spin back 1 s**
   - tap **Save calibration**. Tip: calibrate one motor, tick "use for all 16",
     then fix only the stop pulse of the others.
3. Tap **STOP**, stand every arm straight up by hand, tap **Set zero**.
4. Set angles, save positions, play the loop.

## Motor type

Choose it on the website under **Motors → Motor type** (remembered by the ESP32):

- **180° (normal MG996R)**: each motor goes to the exact angle and holds it. No calibration. Default.
- **360° (continuous MG996R)**: angles are estimated from spin time; calibrate and set zero first.

## About 360 servos

A 360 (continuous rotation) servo has no angle sensor: it only spins or stops.
The ESP32 spins each motor for *degrees ÷ measured speed* and keeps an estimate
of the angle. After calibration it works, but positions drift slowly and a stopped
360 servo does not hold its position under load. For exact angles, add an AS5600
magnetic encoder per joint, or use standard 180° servos.

## Customising

At the top of the sketch, under **MY SETTINGS**: Bluetooth name (keep it starting with
`ESP32_Antenna`), Wi‑Fi hotspot name and password, default motor type, 180° pulse range, angle limits, loop hold time, channel mapping, and `INVERT_` for motors
that turn the wrong way. Website colours are in the `:root` block at the top of `index.html`.

## Protocol

The same text lines (ending in `\n`) on all three connections: Bluetooth (Nordic UART service
`6e400001-b5a3-f393-e0a9-e50e24dcca9e`), USB serial at 115200, and Wi‑Fi (`GET /cmd?c=<line>`).
The full command list is at the top of the sketch.

If you change `index.html`, run `python3 tools/make_page_h.py` to update the copy the ESP32 serves.
