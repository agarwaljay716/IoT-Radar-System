# 📡 IoT Radar System

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif" />
  <img src="https://img.shields.io/badge/IDE-Arduino-00979D?style=for-the-badge&logo=arduino" />
  <img src="https://img.shields.io/badge/Language-C%2B%2B-orange?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/License-MIT-green?style=for-the-badge" />
</p>

<p align="center">
  An ESP32-based ultrasonic radar system that detects nearby objects and displays their positions through a real-time OLED radar interface.
</p>

---

## 🌟 Overview

The **IoT Radar System** is an embedded systems project built using an ESP32, HC-SR04 ultrasonic sensor, servo motor, and SSD1306 OLED display.

The servo rotates the ultrasonic sensor across a 180° field of view. The sensor measures the distance of nearby objects, while the ESP32 processes the readings and displays detected positions on the OLED screen.

This project demonstrates embedded programming, ultrasonic sensing, servo control, and real-time visualization.

## 🖼️ Project Preview

<p align="center">
  <img src="imgs/DIY%20Ultrasonic%20Radar%20Workbench.png" alt="DIY Ultrasonic Radar Workbench" width="650"/>
</p>

## 🎥 Project Demo

📹 **[Watch the IoT Radar System Demo](imgs/radar%20video.mp4)**

## ✨ Features

- 🔄 Automatic 180° servo-based scanning
- 📡 Ultrasonic object detection
- 📏 Detection range: 2.5 cm – 15 cm
- 🖥️ Real-time OLED radar visualization
- 🎯 Angle-based object detection
- ⚡ ESP32-based processing
- 🔁 Continuous back-and-forth scanning
- 💻 Live distance readings through Serial Monitor
- 🔌 Compact and low-cost hardware setup

## 🧰 Components Required

| Component | Quantity |
|---|---:|
| ESP32 Development Board | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| Servo Motor (180°) | 1 |
| SSD1306 OLED Display (128×64) | 1 |
| Resistors for Voltage Divider | 2 |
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

⚠️ **Important:** The HC-SR04 ECHO pin outputs 5V. Use a voltage divider to reduce the signal to approximately 3.3V before connecting it to the ESP32.

⚡ Power the servo using a suitable external 5V supply. Connect the external supply's GND to ESP32 GND to establish a common ground.

## 📚 Required Libraries

Install these libraries through Arduino IDE Library Manager:

1. `ESP32Servo`
2. `Adafruit GFX Library`
3. `Adafruit SSD1306`

The `Wire` library is included with the ESP32 Arduino core.

## 🚀 Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/agarwalajay716/IoT-Radar-System.git
```

### 2. Open the Project

Navigate to the project directory and open the Arduino source file inside the `src/` folder.

```text
src/
```

### 3. Install Required Libraries

Install all the libraries listed in the Required Libraries section using Arduino IDE Library Manager.

### 4. Connect the Hardware

Connect the ESP32, HC-SR04 sensor, servo motor, and OLED display according to the circuit connections above.

### 5. Configure Arduino IDE

- Board: ESP32 Dev Module
- Select the correct COM port.
- Choose the appropriate upload settings.

### 6. Upload the Code

Click **Upload** in Arduino IDE and wait for compilation and upload to complete.

### 7. Start Scanning

Open the Serial Monitor to view angle and distance readings.

The OLED display will show the radar visualization as the sensor scans its surroundings.

## ⚙️ Project Configuration

| Parameter | Value |
|---|---|
| Microcontroller | ESP32 |
| Scanning Angle | 0°–180° |
| Minimum Detection Distance | 2.5 cm |
| Maximum Detection Distance | 15 cm |
| Scanning Step | 2° |
| Display | SSD1306 128×64 |
| Communication | I2C |
| Ultrasonic Sensor | HC-SR04 |
| Programming Language | C++ |

## 🧠 How It Works

1. The ESP32 initializes the sensor, servo motor, and OLED display.
2. The servo moves the ultrasonic sensor to the current scanning angle.
3. The HC-SR04 sends an ultrasonic pulse and receives its echo.
4. The ESP32 calculates the distance using the echo duration.
5. The distance is checked against the configured detection range.
6. The OLED displays the detected object at the corresponding angle.
7. The servo continues scanning and reverses direction at the endpoint.

### 🔄 System Architecture

```mermaid
flowchart TD
    A([Power ON]) --> B[ESP32 Initialization]
    B --> C[Initialize OLED]
    C --> D[Initialize Servo]
    D --> E[Initialize HC-SR04]
    E --> F[Start Radar Scanning]

    F --> G[Move Servo]
    G --> H[Send Ultrasonic Pulse]
    H --> I[Measure Echo Duration]
    I --> J[Calculate Distance]

    J --> K{Object Within Range?}
    K -->|Yes| L[Store Angle and Distance]
    K -->|No| M[No Detection]

    L --> N[Update OLED]
    M --> N
    N --> O{Reached Endpoint?}

    O -->|No| G
    O -->|Yes| P[Reverse Direction]
    P --> G
```

### 📡 Radar Scanning Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Set Initial Angle]
    B --> C[Move Servo to Current Angle]
    C --> D[Read Ultrasonic Sensor]
    D --> E[Calculate Distance]
    E --> F{Valid Detection?}

    F -->|Yes| G[Save Angle and Distance]
    F -->|No| H[Mark No Detection]

    G --> I[Update OLED]
    H --> I

    I --> J{Reached Endpoint?}
    J -->|No| K[Change Angle by 2°]
    K --> C

    J -->|Yes| L[Reverse Servo Direction]
    L --> C
```

### 🎯 Object Detection Logic

```mermaid
flowchart TD
    A([Ultrasonic Reading]) --> B[Calculate Distance]
    B --> C{Distance Between 2.5 and 15 cm?}

    C -->|Yes| D[Object Detected]
    C -->|No| E[No Object Detected]

    D --> F[Save Angle and Distance]
    E --> G[Mark No Detection]

    F --> H[Update OLED]
    G --> H
    H --> I([Continue Scanning])
```

### 🔌 Hardware Interaction

```mermaid
flowchart LR
    A[HC-SR04 Sensor] <-->|Distance Measurement| B[ESP32]
    B -->|Angle Control| C[Servo Motor]
    B -->|Radar Visualization| D[OLED Display]
    E[External 5V Supply] --> C
    F[USB Power] --> B
```

## 📂 Project Structure

```text
IoT-Radar-System/
│
├── docs/
│
├── imgs/
│   ├── DIY Ultrasonic Radar Workbench.png
│   └── radar video.mp4
│
├── src/
│   └── Arduino source code
│
├── .gitignore
├── LICENSE
└── README.md
```

### 📁 Folder Description

| File / Folder | Description |
|---|---|
| `docs/` | Project documentation |
| `imgs/` | Project images and demonstration video |
| `src/` | Arduino source code |
| `.gitignore` | Git ignored files |
| `LICENSE` | MIT License |
| `README.md` | Project documentation |

## 🔧 Troubleshooting

| Problem | Possible Solution |
|---|---|
| OLED not displaying | Check SDA, SCL, power, and I2C address. |
| Servo not moving | Check external power and common ground. |
| Incorrect distance | Check sensor connections and positioning. |
| ESP32 restarting | Check power supply stability. |
| Upload error | Verify board selection and COM port. |
| Unstable readings | Check wiring and sensor alignment. |

## 🔮 Future Improvements

- [ ] Add a web-based radar interface.
- [ ] Introduce Wi-Fi connectivity.
- [ ] Implement object tracking.
- [ ] Improve radar visualization.
- [ ] Increase detection range.
- [ ] Add data logging.
- [ ] Develop a mobile-friendly dashboard.

## 🤝 Contributing

Contributions and suggestions are welcome!

1. Fork this repository.
2. Create a new branch.
3. Make your changes.
4. Commit your changes.
5. Open a Pull Request.

## 📄 License

This project is licensed under the **MIT License**.

See the `LICENSE` file for more information.

## 👨‍💻 Authors

**Jay Agarwal**      
**Shivam**

---

<p align="center">
  ⭐ If you find this project interesting, consider giving it a star!
</p>

<p align="center">
  Built with ❤️ using ESP32 and Arduino.
</p>
