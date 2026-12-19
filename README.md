<div align="center">🛰️ IoT RADAR SYSTEM
A mini 180° ultrasonic radar powered by ESP32
Scan • Detect • Visualize — bringing a simple radar-style experience to a compact embedded project.
<p>
  <img src="https://img.shields.io/badge/Platform-ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white" alt="ESP32">
  <img src="https://img.shields.io/badge/Framework-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Sensor-HC--SR04-orange?style=for-the-badge" alt="HC-SR04">
  <img src="https://img.shields.io/badge/Display-OLED%20128×64-6A5ACD?style=for-the-badge" alt="OLED display">
</p><p>
  <img src="https://img.shields.io/badge/Scan%20Range-0°%20to%20180°-brightgreen?style=flat-square" alt="Scan range">
  <img src="https://img.shields.io/badge/Detection%20Range-2.5%20to%2015%20cm-blue?style=flat-square" alt="Detection range">
  <img src="https://img.shields.io/badge/Connectivity-Offline-lightgrey?style=flat-square&logo=wifi&logoColor=grey" alt="No wireless connection required">
</p></div>📡 About the Project
The IoT Radar System is a compact, radar-inspired object-detection project built around an ESP32, an HC-SR04 ultrasonic sensor, a servo motor, and a 128×64 SSD1306 OLED display.

The servo moves the ultrasonic sensor across a 180-degree field. At each angle, the sensor measures the distance to nearby objects. The ESP32 then plots valid readings on the OLED as points on a semicircular radar screen and prints the angle and distance to the Serial Monitor.
The result: a live, easy-to-understand visualisation of nearby objects — without Wi-Fi, a web server, or a cloud connection.

✨ Features
	Feature	Description
🔄	180° sweep	The servo scans from 0° to 180° and returns for the next sweep.
📏	Ultrasonic ranging	The HC-SR04 measures the distance to nearby objects.
🖥️	OLED radar display	A semicircular radar view shows detected points.
🎯	Configurable detection window	Readings are displayed within the configured 2.5–15 cm range.
🧭	Angle + distance output	The Serial Monitor reports the current angle and measured distance.
🔌	Standalone operation	No Wi-Fi, internet connection, or web server is required.
🧰 Hardware Required
Component	Purpose	Important note
ESP32 development board	Main controller	Runs the scan, measurement, and display logic.
HC-SR04 ultrasonic sensor	Distance measurement	Its ECHO signal needs a voltage divider before connecting to an ESP32 GPIO.
180° servo motor	Rotates the sensor	Use a separate, regulated 5V supply suitable for the servo.
SSD1306 128×64 I²C OLED	Radar visualisation	Configured for I²C address 0x3C.
Resistors	ECHO voltage divider	Select values that reduce the ECHO signal to an ESP32-safe level.
Jumper wires + breadboard	Connections	Use a common ground between the ESP32 and servo supply.
Regulated 5V supply	Servo power	Do not power the servo from the ESP32 3.3V pin.
🧠 How It Works
The system repeatedly points the sensor at a new angle, takes a distance reading, and updates the radar display.
```mermaid
flowchart TD
    A([🔋 Power on]) --> B[Initialise ESP32, OLED and servo]
    B --> C[Set servo to current scan angle]
    C --> D[Trigger HC-SR04 measurement]
    D --> E[Calculate distance]
    E --> F{Within 2.5–15 cm?}
    F -- Yes --> G[Plot detection point on OLED]
    F -- No --> H[Do not plot an out-of-range point]
    G --> I[Print angle and distance to Serial Monitor]
    H --> I
    I --> J{Reached scan endpoint?}
    J -- No --> K[Move by the next 2° step]
    K --> C
    J -- Yes --> L[Reverse scan direction]
    L --> C
```
🔍 Radar display concept
- The semicircle represents the sensor's scan area.
- The angle indicates the direction in which the sensor is pointing.
- A plotted point represents a valid distance reading at that angle.
- The display is a set of approximate range samples, not a camera-like image or an exact outline of an object.
🔗 System Components
```mermaid
flowchart LR
    ESP32[🧠 ESP32] <-->|I²C| OLED[🖥️ SSD1306 OLED]
    ESP32 -->|Control signal| SERVO[🔄 Servo motor]
    SERVO -->|Rotates| SENSOR[📡 HC-SR04]
    SENSOR -->|ECHO through voltage divider| ESP32
    SERVOPOWER[🔋 Regulated 5V supply] -->|5V + GND| SERVO
    SERVOPOWER ---|Common GND| ESP32
```
⚙️ Software Requirements
Arduino IDE libraries
Install these libraries from Arduino IDE → Library Manager:
Library	Why it is used
Adafruit GFX Library	Graphics primitives for the OLED interface.
Adafruit SSD1306	Controls the SSD1306 OLED display.
ESP32Servo	Servo control on ESP32 boards.
Wire	I²C communication; included with the ESP32 Arduino core.
🚀 Getting Started
Follow these steps to run the project on your ESP32.
1. Get the project
Clone the repository or download it as a ZIP, then open the project folder.
git clone <YOUR_REPOSITORY_URL>
Replace <YOUR_REPOSITORY_URL> with the URL of your GitHub repository.

2. Open the Arduino sketch
Open this file in Arduino IDE:
src/IoT_Radar_System.ino
3. Install the libraries
Install Adafruit GFX, Adafruit SSD1306, and ESP32Servo through the Library Manager. Make sure the ESP32 board package is installed as well.
4. Check the wiring
Use the connection guide in [WIRING.md](docs/WIRING.md). Confirm the GPIO assignments in the wiring guide match the pin definitions in the sketch.
5. Select your board and port
In Arduino IDE, select the correct ESP32 board and the COM port assigned to your board.
6. Upload and run
Upload the sketch. Then open Tools → Serial Monitor and set the baud rate to:
115200 baud
The servo should begin its sweep, the OLED should show the radar view, and the Serial Monitor should display angle and distance readings.
🎛️ Configuration
The main configuration values are near the top of src/IoT_Radar_System.ino.
Setting	Default	What it controls
MAX_ANGLE	180	Maximum servo scan angle in degrees.
ANGLE_STEP	2	Angle increment between measurements, in degrees.
MIN_DISTANCE	2.5	Minimum accepted distance, in centimetres.
MAX_DISTANCE	15	Maximum accepted distance, in centimetres.
Tip: Change these values carefully and keep the scan limits within the safe mechanical travel of your servo. Servo pulse limits and actual travel vary by model.
🗂️ Project Structure
IoT_Radar_System/
│
├── 📁 src/
│   └── IoT_Radar_System.ino   # Main ESP32 Arduino sketch
│
├── 📁 docs/
│   └── WIRING.md              # Hardware connection guide
│
├── 📄 README.md               # Project documentation
├── 📄 LICENSE                 # Project license
└── 📄 .gitignore              # Git ignore rules
⚠️ Important Wiring & Safety Notes
Read these points before powering the circuit. Incorrect power or logic-level connections can damage components.

- HC-SR04 ECHO: The sensor's ECHO pin can output 5V. Never connect it directly to an ESP32 GPIO. Use a resistor voltage divider to bring the signal down to an ESP32-safe level.
- Servo power: Use a separate, regulated 5V supply with enough current for your servo. Do not power the servo from the ESP32 3.3V output.
- Common ground: Connect the external servo supply's GND to ESP32 GND so the control signal has a shared reference.
- Power off before rewiring: Disconnect power before changing connections.
- Servo travel: If the servo strains, buzzes excessively, or presses against a mechanical stop, disconnect power. Adjust the pulse limits for your specific servo instead of forcing it to an endpoint.
- Stable readings: Ultrasonic measurements can fluctuate, especially near the sensor's minimum range. Keep the sensor unobstructed and allow the servo to settle between positions if needed.
🛠️ Troubleshooting
Problem	Things to check
OLED stays blank	Check OLED power, SDA/SCL wiring, I²C address 0x3C, and the display library installation.
Servo does not move	Check the servo signal pin, external 5V supply, common ground, and ESP32Servo installation.
ESP32 resets when servo moves	The servo may be drawing more current than the supply can provide. Use a suitable separate 5V supply and verify the ground connection.
Distance readings are erratic	Check sensor wiring, ECHO voltage divider, sensor alignment, and nearby reflective surfaces.
Servo pushes against an endpoint	Reduce the allowed travel or adjust the servo pulse limits for that model. Do not force the mechanism.
Nothing appears in Serial Monitor	Select the correct COM port and set the baud rate to 115200.
📌 Project Notes & Limitations
- The HC-SR04 is less reliable at very close distances; readings around the configured 2.5 cm lower limit may fluctuate.
- Ultrasonic sensors have a relatively wide beam. A displayed point indicates an approximate direction and range sample, not a precise object boundary.
- Results depend on the target material, shape, angle, environment, and sensor positioning.
- Servo pulse limits differ between models. The configured 0°–180° sweep may need adjustment for the servo being used.
- The project runs locally on the ESP32. It does not use Wi-Fi, a web dashboard, or a remote server.
👨‍💻 Contributors
Built with curiosity, electronics, and code by:
<table>
  <tr>
    <td align="center" width="50%">
      <strong>Shivam</strong><br>
      <sub>Contributor</sub>
    </td>
    <td align="center" width="50%">
      <strong>Jay Aggarwal</strong><br>
      <sub>Contributor</sub>
    </td>
  </tr>
</table><div align="center">⚡ Scan the space. Detect the distance. Visualise the world.
Thanks for checking out the IoT Radar System!

⭐ Star the repository if you find the project interesting.
</div>
