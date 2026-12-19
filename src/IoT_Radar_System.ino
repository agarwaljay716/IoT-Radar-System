/*
 * Project: IoT Radar System
 * Description:
 *   A 180-degree ultrasonic radar built with an ESP32, HC-SR04,
 *   servo motor, and 128x64 SSD1306 I2C OLED display.
 *
 * Features:
 *   - Sweeps from 0 to 180 degrees and back.
 *   - Measures objects between 2.5 cm and 15 cm.
 *   - Displays measured points on an OLED radar screen.
 *   - Prints angle and distance readings to Serial Monitor.
 *
 * Board: ESP32
 * IDE: Arduino IDE
 *
 * Required libraries:
 *   - ESP32Servo
 *   - Adafruit GFX Library
 *   - Adafruit SSD1306
 *
 * IMPORTANT HARDWARE NOTES:
 *   1. HC-SR04 ECHO outputs 5V. Use a voltage divider before ESP32 GPIO19.
 *   2. Power the servo from a suitable regulated external 5V supply.
 *   3. Connect the external servo supply GND to ESP32 GND.
 *   4. Check your servo's supported pulse range before changing the
 *      SERVO_MIN_US and SERVO_MAX_US values.
 */

#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <ESP32Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// -----------------------------------------------------------------------------
// OLED configuration
// -----------------------------------------------------------------------------

constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;
constexpr int OLED_RESET = -1;
constexpr uint8_t OLED_ADDRESS = 0x3C;

constexpr int OLED_SDA_PIN = 21;
constexpr int OLED_SCL_PIN = 22;

// -----------------------------------------------------------------------------
// Sensor and servo pins
// -----------------------------------------------------------------------------

constexpr int TRIG_PIN = 5;
constexpr int ECHO_PIN = 19;
constexpr int SERVO_PIN = 13;

// -----------------------------------------------------------------------------
// Radar configuration
// -----------------------------------------------------------------------------

constexpr int MIN_ANGLE = 0;
constexpr int MAX_ANGLE = 180;
constexpr int ANGLE_STEP = 2;

constexpr float MIN_DISTANCE_CM = 2.5f;
constexpr float MAX_DISTANCE_CM = 15.0f;

constexpr unsigned long ECHO_TIMEOUT_US = 3000UL;
constexpr unsigned long SERVO_SETTLE_MS = 25UL;
constexpr unsigned long SCAN_DELAY_MS = 40UL;

// These pulse limits are configurable and may need adjustment for your servo.
// Do not force the servo against its mechanical end stops.
constexpr int SERVO_MIN_US = 500;
constexpr int SERVO_MAX_US = 2400;

// -----------------------------------------------------------------------------
// Radar display layout
// -----------------------------------------------------------------------------

constexpr int RADAR_CENTER_X = 64;
constexpr int RADAR_CENTER_Y = 63;
constexpr int RADAR_RADIUS = 44;

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    OLED_RESET
);

Servo radarServo;

// One distance value is stored for each whole-number angle.
// Only angles matching ANGLE_STEP are updated during a scan.
float distanceAtAngle[MAX_ANGLE + 1];

int currentAngle = MIN_ANGLE;
int scanDirection = 1;
float currentDistanceCm = -1.0f;

// -----------------------------------------------------------------------------
// Function declarations
// -----------------------------------------------------------------------------

float readDistanceCm();
void drawRadar();
void drawRadarGrid();
void drawDetectionPoints();
void drawSweepLine();
void printReadingToSerial();
void updateScanPosition();

// -----------------------------------------------------------------------------
// Setup
// -----------------------------------------------------------------------------

void setup() {
    Serial.begin(115200);

    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    digitalWrite(TRIG_PIN, LOW);

    Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
        Serial.println(F("ERROR: OLED initialization failed."));
        Serial.println(F("Check OLED wiring and I2C address."));
        while (true) {
            delay(100);
        }
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 20);
    display.println(F("ESP32 OLED RADAR"));
    display.println(F("Initializing..."));
    display.display();

    for (int angle = MIN_ANGLE; angle <= MAX_ANGLE; angle++) {
        distanceAtAngle[angle] = -1.0f;
    }

    radarServo.setPeriodHertz(50);
    radarServo.attach(SERVO_PIN, SERVO_MIN_US, SERVO_MAX_US);
    radarServo.write(MIN_ANGLE);

    delay(500);

    Serial.println();
    Serial.println(F("IoT Radar System started."));
    Serial.println(F("Serial Monitor baud rate: 115200"));
}

// -----------------------------------------------------------------------------
// Main loop
// -----------------------------------------------------------------------------

void loop() {
    radarServo.write(currentAngle);
    delay(SERVO_SETTLE_MS);

    currentDistanceCm = readDistanceCm();
    distanceAtAngle[currentAngle] = currentDistanceCm;

    printReadingToSerial();
    drawRadar();
    updateScanPosition();

    delay(SCAN_DELAY_MS);
}

// -----------------------------------------------------------------------------
// Read the HC-SR04 ultrasonic sensor
// Returns a valid distance in cm, or -1 when no valid object is detected.
// -----------------------------------------------------------------------------

float readDistanceCm() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(3);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    const unsigned long duration =
        pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

    if (duration == 0) {
        return -1.0f;
    }

    const float distanceCm = (duration * 0.0343f) / 2.0f;

    if (distanceCm < MIN_DISTANCE_CM ||
        distanceCm > MAX_DISTANCE_CM) {
        return -1.0f;
    }

    return distanceCm;
}

// -----------------------------------------------------------------------------
// Draw the complete OLED radar screen
// -----------------------------------------------------------------------------

void drawRadar() {
    display.clearDisplay();

    // Header
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.print(F("IoT RADAR SYSTEM"));

    display.setCursor(88, 0);
    display.print(currentAngle);
    display.print(F(" deg"));

    display.setCursor(0, 9);
    display.print(F("Range 2.5-15cm"));

    drawRadarGrid();
    drawDetectionPoints();
    drawSweepLine();

    // Current distance reading
    display.fillRect(0, 18, SCREEN_WIDTH, 8, SSD1306_BLACK);
    display.setCursor(0, 18);
    display.print(F("Distance: "));

    if (currentDistanceCm >= MIN_DISTANCE_CM) {
        display.print(currentDistanceCm, 1);
        display.print(F(" cm"));
    } else {
        display.print(F("No detection"));
    }

    display.display();
}

// -----------------------------------------------------------------------------
// Draw radar rings and angle guide lines
// -----------------------------------------------------------------------------

void drawRadarGrid() {
    // Six semicircular distance rings.
    for (int ring = 1; ring <= 6; ring++) {
        const int radius = (RADAR_RADIUS * ring) / 6;
        display.drawCircle(
            RADAR_CENTER_X,
            RADAR_CENTER_Y,
            radius,
            SSD1306_WHITE
        );
    }

    // Angle guide lines: 0, 30, 60, 90, 120, 150 and 180 degrees.
    for (int angle = MIN_ANGLE; angle <= MAX_ANGLE; angle += 30) {
        const float angleRad = radians(static_cast<float>(angle));

        const int endX = RADAR_CENTER_X +
            static_cast<int>(RADAR_RADIUS * cos(angleRad));

        const int endY = RADAR_CENTER_Y -
            static_cast<int>(RADAR_RADIUS * sin(angleRad));

        display.drawLine(
            RADAR_CENTER_X,
            RADAR_CENTER_Y,
            endX,
            endY,
            SSD1306_WHITE
        );
    }
}

// -----------------------------------------------------------------------------
// Draw stored object detections
// -----------------------------------------------------------------------------

void drawDetectionPoints() {
    for (int angle = MIN_ANGLE; angle <= MAX_ANGLE; angle += ANGLE_STEP) {
        const float distanceCm = distanceAtAngle[angle];

        if (distanceCm < MIN_DISTANCE_CM ||
            distanceCm > MAX_DISTANCE_CM) {
            continue;
        }

        const float angleRad = radians(static_cast<float>(angle));
        const int radius = static_cast<int>(
            (distanceCm / MAX_DISTANCE_CM) * RADAR_RADIUS
        );

        const int pointX = RADAR_CENTER_X +
            static_cast<int>(radius * cos(angleRad));

        const int pointY = RADAR_CENTER_Y -
            static_cast<int>(radius * sin(angleRad));

        display.fillCircle(pointX, pointY, 2, SSD1306_WHITE);
    }
}

// -----------------------------------------------------------------------------
// Draw the current servo sweep line
// -----------------------------------------------------------------------------

void drawSweepLine() {
    const float angleRad = radians(static_cast<float>(currentAngle));

    const int endX = RADAR_CENTER_X +
        static_cast<int>(RADAR_RADIUS * cos(angleRad));

    const int endY = RADAR_CENTER_Y -
        static_cast<int>(RADAR_RADIUS * sin(angleRad));

    display.drawLine(
        RADAR_CENTER_X,
        RADAR_CENTER_Y,
        endX,
        endY,
        SSD1306_WHITE
    );
}

// -----------------------------------------------------------------------------
// Print current sensor reading to Serial Monitor
// -----------------------------------------------------------------------------

void printReadingToSerial() {
    Serial.print(F("Angle: "));
    Serial.print(currentAngle);
    Serial.print(F(" deg | Distance: "));

    if (currentDistanceCm >= MIN_DISTANCE_CM) {
        Serial.print(currentDistanceCm, 1);
        Serial.println(F(" cm"));
    } else {
        Serial.println(F("No detection"));
    }
}

// -----------------------------------------------------------------------------
// Move the scan angle and reverse direction at both ends
// -----------------------------------------------------------------------------

void updateScanPosition() {
    currentAngle += scanDirection * ANGLE_STEP;

    if (currentAngle >= MAX_ANGLE) {
        currentAngle = MAX_ANGLE;
        scanDirection = -1;
    } else if (currentAngle <= MIN_ANGLE) {
        currentAngle = MIN_ANGLE;
        scanDirection = 1;
    }
}
