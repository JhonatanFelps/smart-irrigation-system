/*
 * ======================================================
 * SMART IRRIGATION SYSTEM
 * ======================================================
 *
 * Author: Jhonatan Felipe de Oliveira Rosa
 * Institution: UTFPR (Original Academic Project)
 * Version: 2.0 - Refactored Edition
 * Platform: Arduino UNO R3
 * Language: C/C++
 *
 * Features:
 * - Automatic soil moisture monitoring
 * - Servo-controlled irrigation
 * - Non-blocking timing
 * - Configurable sensor calibration
 * - Sensor reading averaging
 * - Finite State Machine
 * - Irrigation timeout
 * - Moisture hysteresis
 * - Water absorption cooldown
 * - LCD status monitoring
 * - Serial diagnostics
 *
 * Status: Pending simulation and hardware validation.
 *
 * ======================================================
 */

#include <Servo.h>
#include <LiquidCrystal.h>

// ======================================================
// HARDWARE CONFIGURATION
// ======================================================

const uint8_t SENSOR_PIN = A0;
const uint8_t SERVO_PIN = 6;

const uint8_t SERVO_CLOSED = 0;
const uint8_t SERVO_OPEN = 90;

Servo irrigationServo;

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// ======================================================
// SENSOR CONFIGURATION
// ======================================================

// Initial calibration values.
// Adjust according to actual sensor measurements.

const int SENSOR_DRY = 0;
const int SENSOR_WET = 1023;

// Raw thresholds based on the original project.

const int DRY_THRESHOLD = 500;
const int STOP_THRESHOLD = 550;
const int SATURATED_THRESHOLD = 950;

const uint8_t SAMPLE_COUNT = 5;

// ======================================================
// TIMING CONFIGURATION
// ======================================================

const unsigned long SENSOR_INTERVAL = 1000UL;
const unsigned long DISPLAY_INTERVAL = 1000UL;

const unsigned long WARNING_DURATION = 10000UL;
const unsigned long MAX_IRRIGATION_DURATION = 20000UL;
const unsigned long COOLDOWN_DURATION = 60000UL;

// ======================================================
// SYSTEM STATES
// ======================================================

enum SystemState {

    MONITORING,
    WARNING,
    IRRIGATING,
    COOLDOWN,
    FAULT
};

SystemState currentState = MONITORING;

// ======================================================
// GLOBAL VARIABLES
// ======================================================

int rawMoisture = 0;
int soilMoisture = 0;

long sampleSum = 0;

uint8_t sampleIndex = 0;

bool measurementReady = false;

unsigned long lastSensorReading = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long stateStartTime = 0;

// ======================================================
// INITIALIZATION
// ======================================================

void setup() {

    pinMode(SENSOR_PIN, INPUT);

    Serial.begin(9600);

    // Set the initial closed position.
    irrigationServo.write(SERVO_CLOSED);
    irrigationServo.attach(SERVO_PIN);

    lcd.begin(16, 2);

    lcd.setCursor(0, 0);
    lcd.print("Smart Irrigation");

    lcd.setCursor(0, 1);
    lcd.print("Initializing...");

    Serial.println(F("================================"));
    Serial.println(F("SMART IRRIGATION SYSTEM V2.0"));
    Serial.println(F("System initialized."));
    Serial.println(F("================================"));
}

// ======================================================
// MAIN LOOP
// ======================================================

void loop() {

    unsigned long currentTime = millis();

    readSoilMoisture(currentTime);

    updateSystem(currentTime);

    updateDisplay(currentTime);
}

// ======================================================
// SENSOR READING
// ======================================================

void readSoilMoisture(unsigned long currentTime) {

    if (currentTime - lastSensorReading < SENSOR_INTERVAL) {

        return;
    }

    lastSensorReading = currentTime;

    sampleSum += analogRead(SENSOR_PIN);

    sampleIndex++;

    if (sampleIndex >= SAMPLE_COUNT) {

        rawMoisture = sampleSum / SAMPLE_COUNT;

        soilMoisture = map(
            rawMoisture,
            SENSOR_DRY,
            SENSOR_WET,
            0,
            100
        );

        soilMoisture = constrain(
            soilMoisture,
            0,
            100
        );

        measurementReady = true;

        sampleSum = 0;
        sampleIndex = 0;

        Serial.print(F("Raw value: "));
        Serial.print(rawMoisture);

        Serial.print(F(" | Moisture: "));
        Serial.print(soilMoisture);

        Serial.println(F("%"));
    }
}

// ======================================================
// SYSTEM STATE CONTROL
// ======================================================

void updateSystem(unsigned long currentTime) {

    switch (currentState) {

        case MONITORING:

            if (measurementReady &&
                rawMoisture <= DRY_THRESHOLD) {

                changeState(WARNING, currentTime);

                Serial.println(F("Warning: Dry soil detected."));
            }

            break;

        case WARNING:

            // Cancel irrigation if moisture recovers.

            if (rawMoisture > DRY_THRESHOLD) {

                changeState(MONITORING, currentTime);

                Serial.println(F("Irrigation cancelled."));

            } else if (
                currentTime - stateStartTime >=
                WARNING_DURATION
            ) {

                startIrrigation(currentTime);
            }

            break;

        case IRRIGATING:

            // Stop when moisture reaches the recovery threshold.

            if (rawMoisture >= STOP_THRESHOLD) {

                stopIrrigation(currentTime);

            } else if (
                currentTime - stateStartTime >=
                MAX_IRRIGATION_DURATION
            ) {

                // Stop irrigation and prevent repeated
                // automatic attempts after a timeout.

                irrigationServo.write(SERVO_CLOSED);

                changeState(FAULT, currentTime);

                Serial.println(F("FAULT: Irrigation timeout."));
                Serial.println(F("Inspect sensor and water supply."));
                Serial.println(F("Manual reset required."));
            }

            break;

        case COOLDOWN:

            if (
                currentTime - stateStartTime >=
                COOLDOWN_DURATION
            ) {

                // Require a fresh measurement.

                measurementReady = false;
                sampleSum = 0;
                sampleIndex = 0;

                changeState(MONITORING, currentTime);

                Serial.println(F("Cooldown completed."));
            }

            break;

        case FAULT:

            // Keep irrigation closed until manual reset.

            break;
    }
}

// ======================================================
// STATE TRANSITION
// ======================================================

void changeState(
    SystemState newState,
    unsigned long currentTime
) {

    currentState = newState;

    stateStartTime = currentTime;
}

// ======================================================
// START IRRIGATION
// ======================================================

void startIrrigation(unsigned long currentTime) {

    irrigationServo.write(SERVO_OPEN);

    changeState(IRRIGATING, currentTime);

    Serial.println(F("Irrigation started."));
}

// ======================================================
// STOP IRRIGATION
// ======================================================

void stopIrrigation(unsigned long currentTime) {

    irrigationServo.write(SERVO_CLOSED);

    changeState(COOLDOWN, currentTime);

    Serial.println(F("Irrigation completed."));
    Serial.println(F("Water absorption cooldown started."));
}

// ======================================================
// SOIL CLASSIFICATION
// ======================================================

const char* getSoilCondition() {

    if (rawMoisture <= DRY_THRESHOLD) {

        return "Dry soil";

    } else if (rawMoisture <= SATURATED_THRESHOLD) {

        return "Moist soil";

    } else {

        return "Saturated soil";
    }
}

// ======================================================
// LCD DISPLAY
// ======================================================

void updateDisplay(unsigned long currentTime) {

    if (
        currentTime - lastDisplayUpdate <
        DISPLAY_INTERVAL
    ) {

        return;
    }

    lastDisplayUpdate = currentTime;

    lcd.setCursor(0, 0);
    lcd.print("                ");
    lcd.setCursor(0, 0);

    if (measurementReady) {

        lcd.print("Moisture: ");
        lcd.print(soilMoisture);
        lcd.print("%");

    } else {

        lcd.print("Reading sensor");
    }

    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);

    switch (currentState) {

        case MONITORING:

            if (measurementReady) {

                lcd.print(getSoilCondition());

            } else {

                lcd.print("Monitoring");
            }

            break;

        case WARNING:

            lcd.print("Dry soil alert");

            break;

        case IRRIGATING:

            lcd.print("Irrigating...");

            break;

        case COOLDOWN:

            lcd.print("Cooldown...");

            break;

        case FAULT:

            lcd.print("FAULT: Reset");

            break;
    }
}
