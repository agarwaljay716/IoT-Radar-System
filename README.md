# IoT Radar System

A simple 180-degree ultrasonic radar using an ESP32, HC-SR04 ultrasonic sensor, servo motor, and 128x64 SSD1306 OLED display.

## Features
- Servo scans from 0° to 180° and back.
- HC-SR04 measures distance.
- OLED displays a semicircular radar view and detected points.
- Detection range is configured from 2.5 cm to 15 cm.
- Serial Monitor prints angle and distance.
- No Wi-Fi or web server is used.

## Hardware
- ESP32 development board
- HC-SR04 ultrasonic sensor
- Servo motor with suitable 180° travel
- SSD1306 128x64 I2C OLED (address `0x3C`)
- External regulated 5V supply for the servo
- Resistors for the HC-SR04 ECHO voltage divider
- Jumper wires and breadboard

## Arduino libraries
Install these using Arduino IDE > Library Manager:
1. Adafruit GFX Library
2. Adafruit SSD1306
3. ESP32Servo

`Wire` is included with the ESP32 Arduino core.

## Setup
1. Open `src/IoT_Radar_System.ino` in Arduino IDE.
2. Select your ESP32 board and its COM port.
3. Install the libraries listed above.
4. Check the wiring in `docs/WIRING.md`.
5. Upload the sketch.
6. Open Serial Monitor at **115200 baud**.

## Project structure

```text
IoT_Radar_System/
├── src/
│   └── IoT_Radar_System.ino
├── docs/
│   └── WIRING.md
├── README.md
├── LICENSE
└── .gitignore
```

## Configuration
The main settings are near the top of the sketch:
- `MAX_ANGLE`: maximum scan angle (180°)
- `ANGLE_STEP`: angular step between measurements (2°)
- `MIN_DISTANCE`: minimum accepted distance (2.5 cm)
- `MAX_DISTANCE`: maximum accepted distance (15 cm)

## Notes
- The HC-SR04 is not highly reliable at its closest range. Readings near 2.5 cm can fluctuate.
- Ultrasonic sensors have a relatively wide beam, so the display shows approximate direction/range samples, not precise object shapes.
- Servo pulse limits vary by model. If the servo strains at either endpoint, disconnect power and use safer pulse limits suitable for your servo rather than forcing it.
- Use a separate regulated 5V supply for the servo and connect its GND to ESP32 GND.
- Never connect the HC-SR04's 5V ECHO output directly to an ESP32 GPIO. Use a voltage divider.
