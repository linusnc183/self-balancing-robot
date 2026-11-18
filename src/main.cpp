#include <Arduino.h>
#include <Wire.h>
#include <math.h>

constexpr uint8_t MPU_ADDRESS = 0x68;
constexpr int SDA_PIN = 21;
constexpr int SCL_PIN = 22;

constexpr int SAMPLE_COUNT = 250;

// Preliminary accelerometer calibration.
// Order: X, Y, Z. Offsets are in g; scales are dimensionless.
constexpr double ACCEL_OFFSET[3] = {
    0.025210, -0.002697, 0.180540
};

constexpr double ACCEL_SCALE[3] = {
    0.999532, 0.994167, 1.018305
};

// Write one byte to a sensor register.
bool writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(MPU_ADDRESS);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

// Read consecutive bytes starting at a sensor register.
bool readRegisters(uint8_t reg, uint8_t* data, uint8_t count) {
    Wire.beginTransmission(MPU_ADDRESS);
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    if (Wire.requestFrom(MPU_ADDRESS, count) != count) {
        // Discard any incomplete response.
        while (Wire.available()) {
            Wire.read();
        }
        return false;
    }

    for (uint8_t i = 0; i < count; i++) {
        data[i] = Wire.read();
    }

    return true;
}

// Combine two bytes into a signed 16-bit measurement.
int16_t signedValue(const uint8_t* bytes) {
    uint16_t value = (uint16_t(bytes[0]) << 8) | bytes[1];

    // Explicitly decode the sensor's two's-complement format.
    int32_t signedResult = value;
    if (value >= 0x8000) {
        signedResult -= 65536;
    }

    return static_cast<int16_t>(signedResult);
}

// Stop execution if initialization fails.
void stopWithError(const char* message) {
    Serial.println(message);

    while (true) {
        delay(1000);
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    if (!Wire.begin(SDA_PIN, SCL_PIN, 100000)) {
        stopWithError("ERROR: I2C initialization failed.");
    }

    // Reset the sensor.
    if (!writeRegister(0x6B, 0x80)) {
        stopWithError("ERROR: Sensor reset failed.");
    }
    delay(100);

    // Wake the sensor and select the X-axis gyro clock reference.
    if (!writeRegister(0x6B, 0x01)) {
        stopWithError("ERROR: Sensor wake-up failed.");
    }
    delay(100);

    // Confirm sensor identification.
    uint8_t deviceId = 0;
    if (!readRegisters(0x75, &deviceId, 1)) {
        stopWithError("ERROR: Could not read sensor identification.");
    }

    if (deviceId != 0x68) {
        Serial.printf("Unexpected WHO_AM_I: 0x%02X\n", deviceId);
        stopWithError("ERROR: Expected MPU6050 identification 0x68.");
    }

    bool configured =
        writeRegister(0x6C, 0x00) && // Enable all sensor axes
        writeRegister(0x1B, 0x00) && // Gyroscope: +/-250 degrees/s
        writeRegister(0x1C, 0x00) && // Accelerometer: +/-2 g
        writeRegister(0x1A, 0x03) && // Internal low-pass filter
        writeRegister(0x19, 0x09);   // Internal sample rate: 100 Hz

    if (!configured) {
        stopWithError("ERROR: Sensor configuration failed.");
    }
    delay(100);

    Serial.println("MPU6050 calibration validation ready.");
    Serial.println("Accelerometer corrections enabled.");
    Serial.println("Gyroscope remains uncorrected.");
    Serial.println("Let the sensor warm up for about one minute.");
    Serial.println("Position it securely, then type c to begin.");
}

void loop() {
    if (!Serial.available()) {
        delay(10);
        return;
    }

    char command = Serial.read();
    if (command != 'c' && command != 'C') {
        return;
    }

    Serial.println("Starting in 3 seconds. Leave the sensor still.");
    delay(3000);

    // Order: ax, ay, az, gx, gy, gz.
    double mean[6] = {};
    double m2[6] = {};

    Serial.println("Collecting... Do not touch the sensor.");

    for (int n = 1; n <= SAMPLE_COUNT; n++) {
        uint8_t data[14];

        // Read acceleration, temperature, and gyroscope together.
        if (!readRegisters(0x3B, data, sizeof(data))) {
            Serial.println(
                "ERROR: Read failed. Capture discarded; type c to retry."
            );
            return;
        }

        // Convert measurements to g and degrees per second.
        // Bytes 6 and 7 contain temperature and are skipped.
        double values[6] = {
            signedValue(&data[0])  / 16384.0,
            signedValue(&data[2])  / 16384.0,
            signedValue(&data[4])  / 16384.0,
            signedValue(&data[8])  / 131.0,
            signedValue(&data[10]) / 131.0,
            signedValue(&data[12]) / 131.0
        };

        // Apply accelerometer corrections only.
        for (int axis = 0; axis < 3; axis++) {
            values[axis] =
                (values[axis] - ACCEL_OFFSET[axis]) / ACCEL_SCALE[axis];
        }

        // Welford's method: update running mean and variance.
        for (int axis = 0; axis < 6; axis++) {
            double difference = values[axis] - mean[axis];
            mean[axis] += difference / n;
            double updatedDifference = values[axis] - mean[axis];
            m2[axis] += difference * updatedDifference;
        }

        // Approximately 50 reads/s, including additional processing time.
        delay(20);
    }

    const char* names[6] = {
        "ax_g", "ay_g", "az_g",
        "gx_dps", "gy_dps", "gz_dps"
    };

    Serial.printf("Capture complete: %d samples\n", SAMPLE_COUNT);
    Serial.println("Accelerometer corrected; gyroscope uncorrected");
    Serial.println("axis,mean,stddev");

    for (int axis = 0; axis < 6; axis++) {
        double stddev = sqrt(m2[axis] / (SAMPLE_COUNT - 1));

        Serial.printf(
            "%s,%.6f,%.6f\n",
            names[axis],
            mean[axis],
            stddev
        );
    }

    double magnitudeOfMean = sqrt(
        mean[0] * mean[0] +
        mean[1] * mean[1] +
        mean[2] * mean[2]
    );

    Serial.printf(
        "Magnitude of mean acceleration: %.6f g\n",
        magnitudeOfMean
    );

    Serial.println("Type c to collect another measurement.");
}