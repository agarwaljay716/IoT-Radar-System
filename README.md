
# 📡 IoT Radar System

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif" />
  <img src="https://img.shields.io/badge/IDE-Arduino-00979D?style=for-the-badge&logo=arduino" />
  <img src="https://img.shields.io/badge/Language-C%2B%2B-orange?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/License-MIT-green?style=for-the-badge" />
</p>

<p align="center">
  A compact ultrasonic radar system built using ESP32, servo motor, HC-SR04 ultrasonic sensor, and OLED display.
</p>

---

## 🌟 Overview

The **IoT Radar System** is an embedded systems project that detects nearby objects using ultrasonic waves and represents their positions on an OLED display.

A servo motor rotates the ultrasonic sensor across a 180° field of view, continuously measuring distances and displaying detected objects in a radar-style interface.

Designed as a beginner-friendly IoT and embedded systems prototype.

## ✨ Features

- 🔄 180° servo-based scanning
- 📡 Ultrasonic object detection
- 📏 Detection range: 2.5 cm – 15 cm
- 🖥️ Real-time OLED radar visualization
- 🎯 Angle-based object detection
- ⚡ ESP32-based processing
- 🔁 Continuous automatic scanning
- 💻 Serial Monitor distance readings
- 🔌 Compact and low-cost hardware

## 🧰 Components Required

| Component | Quantity |
|---|---:|
| ESP32 Development Board | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| Servo Motor (180°) | 1 |
| SSD1306 OLED Display (128×64) | 1 |
| Resistors for voltage divider | 2 |
| Breadboard | 1 |
| Jumper Wires | As required |
| External 5V Servo Supply | 1 |

## 🔌 Circuit Connections

| Component | Pin | ESP32 GPIO |
|---|---|---|
| HC-SR04 | TRIG | GPIO 5 |
| HC-SR04 | ECHO | GPIO 19 (through voltage divider) |
| Servo | Signal | GPIO 13 |
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |
| OLED | VCC | 3.3V |
| OLED | GND | GND |

⚠️ **Important:** The HC-SR04 ECHO output is 5V. Use a voltage divider to reduce it to a safe 3.3V logic level before connecting it to the ESP32.

⚡ Power the servo using a suitable external 5V supply. Connect its ground to ESP32 GND.

## 📚 Required Libraries

Install these libraries using Arduino IDE Library Manager:

1. `ESP32Servo`
2. `Adafruit GFX Library`
3. `Adafruit SSD1306`

The `Wire` library is included with the ESP32 Arduino core.

## 🚀 Getting Started

### 1️⃣ Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/IoT-Radar-System.git
```

### 2️⃣ Open the Project

Open the project folder and locate:

```text
src/IoT_Radar_System.ino
```

Open it using Arduino IDE.

### 3️⃣ Install Libraries

Install all required libraries through Arduino IDE Library Manager.

### 4️⃣ Connect the Hardware

Follow the circuit connections listed above.

### 5️⃣ Select Your Board

In Arduino IDE:

- Board: ESP32 Dev Module
- Select the correct COM port.
- Choose the appropriate upload settings.

### 6️⃣ Upload the Code

Click **Upload** and wait for the compilation and upload process to finish.

### 7️⃣ Start Scanning

Open Serial Monitor to observe angle and distance readings.

Your OLED display will show the radar visualization.

## ⚙️ Project Configuration

| Parameter | Value |
|---|---|
| Controller | ESP32 |
| Scanning Angle | 0°–180° |
| Maximum Detection Distance | 15 cm |
| Minimum Detection Distance | 2.5 cm |
| Scanning Step | 2° |
| Display | SSD1306 128×64 |
| Communication | I2C |
| Sensor | HC-SR04 |

## 🧠 How It Works

```text
       ESP32 Starts
            |
            v
      Servo Rotates
            |
            v
   Ultrasonic Sensor Sends
       Sound Pulses
            |
            v
   Echo Measures Distance
            |
            v
     ESP32 Processes Data
            |
            v
    OLED Updates Radar
            |
            v
     Continue Scanning
```

1. The ESP32 controls the servo motor.
2. The servo rotates the ultrasonic sensor.
3. The HC-SR04 measures the distance to nearby objects.
4. The ESP32 processes the distance and angle.
5. The OLED displays detected positions.
6. The process repeats continuously.

## 📂 Project Structure

```text
IoT-Radar-System/
│
├── src/
│   └── IoT_Radar_System.ino
│
├── docs/
│   └── WIRING.md
│
├── README.md
├── LICENSE
└── .gitignore
```

## 🔧 Troubleshooting

| Problem | Possible Solution |
|---|---|
| OLED not displaying | Check SDA, SCL and I2C address |
| Servo not moving | Check external power and common ground |
| Incorrect distance | Check sensor connections and positioning |
| ESP32 restarting | Check power supply stability |
| Upload error | Verify board and COM port |
| Unstable readings | Check wiring and sensor alignment |

## 🔮 Future Improvements

- [ ] Add a web-based radar interface.
- [ ] Introduce Wi-Fi connectivity.
- [ ] Add object tracking.
- [ ] Improve radar visualization.
- [ ] Increase detection range.
- [ ] Add data logging.
- [ ] Develop a mobile-friendly dashboard.

## 🤝 Contributing

Contributions are welcome!

1. Fork this repository.
2. Create a new branch.
3. Make your changes.
4. Commit your changes.
5. Open a Pull Request.

## 📄 License

This project is licensed under the **MIT License**.

See the `LICENSE` file for more information.

## 👨‍💻 Author

**Your Name**

GitHub: [@YOUR_USERNAME](https://github.com/YOUR_USERNAME)

---

<p align="center">
  ⭐ If you find this project interesting, consider giving it a star!
</p>

<p align="center">
  Made with ❤️ using ESP32 and Arduino
</p>
