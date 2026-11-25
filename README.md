# Autonomous Car using ESP32-CAM (On-Device Color Detection)

A small differential-drive car that reacts to red, yellow and green traffic-light colors using on-board image processing on an ESP32 camera module, with no PC in the loop.

<!-- TODO: add demo GIF/photo -->

## Overview

The ESP32 captures QQVGA (160x120) RGB565 frames, samples every 5th pixel in both axes, converts each sample to HSV and counts red, yellow and green pixels. The dominant color above a threshold decides the motion command, and an SSD1306 OLED shows the current state.

Developed at R2C (Robotics Research Center), Universitas Kristen Satya Wacana.

## Features

- Fully on-device vision (no Wi-Fi or PC required)
- RGB565 to RGB888 to HSV conversion written from scratch
- Subsampled pixel loop for real-time performance on the ESP32
- Saturation/value gating (S > 0.20, V > 0.40) to reject gray and dark pixels
- OLED feedback: "GREEN" / "RED" screens, R2C logo otherwise
- `HSV_callibration()` helper that prints the HSV of the center pixel for tuning thresholds

## Decision logic

| Dominant color | Hue range | Action |
| --- | --- | --- |
| Green | 80 to 120 | Drive forward at full PWM, LED on |
| Yellow | 30 to 60 | Stop |
| Red | 0 to 15, 340 to 360 | Stop, LED off |
| None (< 10 samples) | | Stop |

## Hardware

| Part | Details |
| --- | --- |
| Camera board | ESP32 with PSRAM, pin map `CAMERA_MODEL_WROVER_KIT` |
| Motor driver | Dual H-bridge, left motor GPIO 27/26, right motor GPIO 12/14 |
| Status LED | GPIO 2 |
| OLED | SSD1306 128x64 I2C (0x3C) on SDA 32, SCL 33 |

Note: in the WROVER_KIT pin map GPIO 26/27 are also the camera SCCB (I2C) lines. Sensor registers are only written during `setup()`, before the motors are driven.

## Build

1. Install the ESP32 board package and the `Adafruit GFX` and `Adafruit SSD1306` libraries in the Arduino IDE.
2. Select an ESP32 board with PSRAM enabled. The Arduino ESP32 core uses `partitions.csv` from the sketch folder automatically.
3. Open `AutonomusCar-using-ESP32CAM.ino` and upload.
4. Watch the color counts and decisions on the serial monitor at 115200 baud.

To tune the hue thresholds, replace `run()` with `HSV_callibration()` in `loop()`, point the camera at the target color and read the HSV values.

## Files

```
AutonomusCar-using-ESP32CAM.ino   Camera setup, color counting, decision logic
Global.h                          Pins, OLED screens, rgb2hsv(), Motion()
camera_pins.h                     Camera pin maps (Espressif example)
app_httpd.cpp, camera_index.h     Web server from the CameraWebServer example (not started by this sketch)
partitions.csv                    Flash partition table
```
