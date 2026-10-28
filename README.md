# Self-Balancing Robot

A two-wheel self-balancing robot project focused on embedded C++, sensor communication, feedback control, and experimental validation.

**Current status:** Custom firmware runs on the ESP32, and I²C communication with the MPU6050 has been verified by reading its identification register. Motion measurements and balancing control are not yet implemented.

## Project Goals

- Develop firmware for sensor acquisition and motor control.
- Estimate tilt using accelerometer and gyroscope measurements.
- Implement a fixed-rate balancing controller.
- Evaluate performance through repeatable tests and recorded data.
- Document hardware connections, design decisions, and results.

## Hardware

| Component | Part / Specification | Status |
| --- | --- | --- |
| Microcontroller | ESP32 development board with USB-C and CH340 USB-to-serial interface | Firmware upload and serial output verified |
| Motion sensor | MPU6050 | Identification register read successfully over I²C |
| Motor driver | TB6612FNG | Not yet tested |
| Motors | Two 25GA370 geared DC motors, specified as 6 V / 280 RPM | Wiring and encoder availability to be confirmed |
| Battery holder | Two-cell 18650 holder | Power connections not yet verified |
| Distance sensor | HC-SR04 | Optional future feature |

## Development Environment

- **Operating system:** Windows
- **Editor:** Visual Studio Code
- **Development tools:** PlatformIO IDE
- **Board configuration:** `esp32dev`
- **Framework:** Arduino
- **Language:** C++
- **Serial baud rate:** 115200
- **I²C clock frequency:** 100 kHz

## MPU6050 Wiring

Disconnect USB and batteries before changing wiring.

| MPU6050 Pin | ESP32 Pin | Function |
| --- | --- | --- |
| VCC | 3V3 | Sensor module power |
| GND | GND | Shared ground |
| SDA | GPIO21 | I²C data |
| SCL | GPIO22 | I²C clock |
| AD0 | GND | Selects I²C address `0x68` |

XDA, XCL, and INT are left disconnected for the current test. The ESP32 is powered through USB, with the motor circuitry and batteries disconnected.

## Build and Run

The current firmware repeatedly reads the MPU6050 identification register and reports the result over serial. It does not yet acquire motion measurements or control motors.

1. Open the PlatformIO project folder in VS Code.
2. With power disconnected, wire the MPU6050 as shown above.
3. Connect the ESP32 to the computer using a USB data cable.
4. Find its serial port in **Device Manager → Ports (COM & LPT)**.
5. Set `upload_port` and `monitor_port` in `platformio.ini` to the assigned port.
6. Select **PlatformIO → Project Tasks → esp32dev → General → Upload**.
7. After uploading succeeds, open **Monitor** at 115200 baud.

Close an existing serial monitor before uploading. Uploading replaces the application stored on the ESP32.

### PlatformIO Configuration

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino

upload_port = COM4
monitor_port = COM4
monitor_speed = 115200
```

`COM4` is the port assigned on the development computer. Change it if your computer assigns a different port.

### Expected Output

```text
MPU6050 identification test
WHO_AM_I = 0x68
PASS: ID matches MPU6050.
WHO_AM_I = 0x68
PASS: ID matches MPU6050.
```

The test reads register `0x75`, named `WHO_AM_I`, and checks for the expected value `0x68`. The result is printed approximately every two seconds.

The I²C device address and the identification value both happen to be `0x68`; they serve different purposes.

## Verified Results

| Test | Result | What It Verifies |
| --- | --- | --- |
| ESP32 serial uptime test | Passed | Custom firmware executes and sends serial output at 115200 baud |
| MPU6050 identification test | Passed | The ESP32 reads `0x68` from the sensor's `WHO_AM_I` register over I²C |

These tests establish basic firmware execution and sensor communication. They do not yet validate acceleration measurements, gyroscope measurements, calibration, or balancing performance.

## Progress

- [x] Identify the ESP32 development board.
- [x] Establish USB serial communication on Windows.
- [x] Configure the PlatformIO project.
- [x] Upload and run custom serial-test firmware.
- [x] Connect the MPU6050 and verify its identification register.
- [ ] Read and validate accelerometer and gyroscope measurements.
- [ ] Verify sensor axes and sign conventions.
- [ ] Calibrate gyroscope bias.
- [ ] Implement tilt estimation with a complementary filter.
- [ ] Verify motor wiring and implement motor control.
- [ ] Implement a fixed-rate balancing controller.
- [ ] Add motor shutdown when the robot falls.
- [ ] Measure performance and document tuning results.

## Repository Files

| File | Purpose |
| --- | --- |
| `src/main.cpp` | Current MPU6050 identification-test firmware |
| `platformio.ini` | Board, framework, upload, and serial configuration |
| `.gitignore` | Excludes generated files such as `.pio/` |
| `README.md` | Project overview, wiring, setup, and progress |

## Next Milestone

Read raw accelerometer and gyroscope measurements and convert them into physical units.

Initial checks will include:

- Approximately 1 g of total acceleration while stationary.
- Angular velocity near zero while stationary, allowing for sensor bias.
- Consistent changes in the measured axes when the sensor is tilted or rotated.

## Planned Performance Testing

Once the relevant subsystems are implemented, testing will include:

- Sensor bias and stationary noise measurements.
- Comparison of raw and filtered tilt estimates.
- Motor response and deadband measurements.
- Balance duration and tilt error.
- Control-loop timing and consistency.
- Recovery from repeatable disturbances.

Measured results, test conditions, and limitations will be added as the project develops.