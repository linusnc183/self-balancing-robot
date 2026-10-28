# Self-Balancing Robot

A two-wheel self-balancing robot built using components from a commercial kit and independently developed firmware. This project develops practical skills in embedded C++, sensor communication, feedback control, hardware debugging, and experimental validation.

**Current status:** The ESP32 successfully runs custom firmware that prints uptime over USB serial. Sensor integration and balancing control are not yet implemented.

## Project Approach

The kit provides the hardware. I am developing the application firmware and control logic using the Arduino framework on the ESP32 through PlatformIO.

As the project progresses, this repository will document hardware connections, design decisions, code, and measured performance.

## Hardware

| Component | Part / Specification | Status |
| --- | --- | --- |
| Microcontroller | ESP32 development board with USB-C and CH340 USB-to-serial interface | Firmware upload and serial output verified |
| Motion sensor | MPU6050 or MPU6500 module | Exact model to be confirmed; kit manual has conflicting labels |
| Motor driver | TB6612FNG | Listed in kit manual; not yet tested |
| Motors | Two 25GA370 geared DC motors, listed as 6 V / 280 RPM | Wiring and encoder availability to be confirmed |
| Battery holder | Two-cell 18650 holder | Power connections not yet verified |
| Distance sensor | HC-SR04 | Optional future feature |

Components are sourced from the [MIOYOOW self-balancing robot kit](https://www.amazon.com/dp/B0DMNWJCFC). Unverified specifications above are based on the supplied manual.

## Development Environment

- **Operating system:** Windows
- **Editor:** Visual Studio Code
- **Development tools:** PlatformIO IDE
- **Board configuration:** `esp32dev`
- **Framework:** Arduino
- **Language:** C++
- **Serial baud rate:** 115200

## Build and Run

The current firmware prints the ESP32's uptime approximately once per second. It does not read sensors or control motors.

1. Open the PlatformIO project folder in VS Code.
2. Connect the ESP32 to the computer using a USB data cable. Keep it disconnected from the robot circuitry and batteries for this test.
3. Find its serial port in **Device Manager → Ports (COM & LPT)**.
4. Update `upload_port` and `monitor_port` in `platformio.ini` to match your computer's assigned port.
5. Select **PlatformIO → Project Tasks → esp32dev → General → Upload**.
6. After the upload succeeds, open **Monitor**.

Uploading replaces the application currently stored on the board.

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

`COM4` is the port assigned on the development computer. Other computers may use a different port.

### Example Output

```text
Robot firmware running. Uptime (ms): 30
Robot firmware running. Uptime (ms): 1030
Robot firmware running. Uptime (ms): 2030
Robot firmware running. Uptime (ms): 3030
```

The initial value may vary. This test verifies firmware execution and serial communication; it does not establish timing accuracy for the future balance controller.

## Progress

- [x] Identify the ESP32 development board.
- [x] Establish USB serial communication on Windows.
- [x] Configure the PlatformIO project.
- [x] Upload and run custom serial-test firmware.
- [ ] Verify the motion sensor model and pinout.
- [ ] Read and validate accelerometer and gyroscope measurements.
- [ ] Calibrate gyroscope bias.
- [ ] Implement tilt estimation with a complementary filter.
- [ ] Verify motor wiring and implement motor control.
- [ ] Implement a fixed-rate balancing controller.
- [ ] Add motor shutdown when the robot falls.
- [ ] Measure performance and document tuning results.

## Repository Files

| File | Purpose |
| --- | --- |
| `src/main.cpp` | Firmware source code |
| `platformio.ini` | Board, framework, upload, and serial configuration |
| `.gitignore` | Excludes generated files such as `.pio/` |
| `README.md` | Project overview, setup instructions, and progress |

## Planned Testing

As each subsystem is implemented, testing will include:

- Sensor calibration and stationary noise measurements.
- Comparison of raw and filtered tilt estimates.
- Motor response and deadband measurements.
- Balance duration and tilt error.
- Control-loop timing and consistency.
- Recovery from repeatable disturbances.

Measured results, test conditions, and limitations will be added as the project develops.