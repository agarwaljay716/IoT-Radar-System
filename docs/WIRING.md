# Wiring Guide

## Pin connections

| Component | Pin | ESP32 |
|---|---|---|
| HC-SR04 | TRIG | GPIO 5 |
| HC-SR04 | ECHO | GPIO 19 through voltage divider |
| Servo | Signal (orange/yellow) | GPIO 13 |
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |
| OLED | VCC | 3.3V (check your module specification) |
| OLED | GND | GND |

## Power and safety notes

- Power the servo from a separate regulated 5V supply with enough current for the servo.
- Connect the external supply GND to ESP32 GND so the signal has a common reference.
- Do not power the servo from the ESP32 3.3V pin.
- HC-SR04 VCC goes to 5V and GND to GND.
- HC-SR04 ECHO is a 5V signal. Reduce it before GPIO19. Example divider: ECHO -> 1 kΩ -> GPIO19, and GPIO19 -> 2 kΩ -> GND. This gives approximately 3.3V at the ESP32 input.
- Check your OLED breakout's voltage requirements before connecting VCC.

## Simple connection overview

```text
HC-SR04                 ESP32
VCC ------------------- 5V
GND ------------------- GND
TRIG ------------------ GPIO 5
ECHO -- 1kΩ --+-------- GPIO 19
              |
             2kΩ
              |
             GND

Servo                   External 5V supply / ESP32
Signal ---------------- GPIO 13
V+ -------------------- regulated 5V +
GND ------------------- supply GND
                         |
                         +---- ESP32 GND

SSD1306 OLED            ESP32
VCC ------------------- 3.3V (verify module)
GND ------------------- GND
SDA ------------------- GPIO 21
SCL ------------------- GPIO 22
```
