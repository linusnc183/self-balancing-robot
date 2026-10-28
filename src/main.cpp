#include <Arduino.h>
#include <Wire.h>

constexpr int SDA_PIN = 21;
constexpr int SCL_PIN = 22;

constexpr uint8_t MPU_ADDRESS = 0x68;
constexpr uint8_t WHO_AM_I_REGISTER = 0x75;

void setup() {
    Serial.begin(115200);
    delay(1000);

    // Start I2C using our wiring, at a 100 kHz clock rate.
    if (!Wire.begin(SDA_PIN, SCL_PIN, 100000)) {
        Serial.println("Failed to initialize I2C.");
        while (true) {
            delay(1000);
        }
    }

    Serial.println("MPU6050 identification test");
}

void loop() {
    // Tell the sensor which register we want to read.
    Wire.beginTransmission(MPU_ADDRESS);
    Wire.write(WHO_AM_I_REGISTER);

    uint8_t error = Wire.endTransmission(false);

    if (error != 0) {
        Serial.print("I2C communication failed. Error code: ");
        Serial.println(error);
        delay(2000);
        return;
    }

    // Request one byte from that register.
    size_t received = Wire.requestFrom(MPU_ADDRESS, uint8_t(1));

    if (received != 1) {
        Serial.println("Failed to receive the identification byte.");
        delay(2000);
        return;
    }

    uint8_t deviceId = Wire.read();

    Serial.print("WHO_AM_I = 0x");
    Serial.println(deviceId, HEX);

    if (deviceId == 0x68) {
        Serial.println("PASS: ID matches MPU6050.");
    } else {
        Serial.println("Unexpected ID. Check the sensor model.");
    }

    delay(2000);
}