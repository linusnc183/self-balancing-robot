# Self-Balancing Robot

A two-wheel self-balancing robot project focused on embedded C++, sensor communication, feedback control, and experimental validation.

**Current status:** ESP32 firmware communicates with an MPU6050 over I²C. Six stationary orientation captures are complete, and preliminary accelerometer calibration parameters have been calculated. Corrections have not yet been applied or independently validated.

## Goals

- Develop sensor acquisition and motor-control firmware.
- Calibrate motion measurements and estimate tilt.
- Implement a fixed-rate balancing controller.
- Evaluate performance through repeatable tests.
- Document hardware, implementation decisions, and measured results.

## Hardware

| Component | Specification | Status |
| --- | --- | --- |
| Controller | ESP32 development board with CH340 USB-to-serial interface | Firmware upload and serial communication verified |
| Motion sensor | MPU6050 | Identification and motion-data acquisition verified |
| Motor driver | TB6612FNG | Not yet tested |
| Motors | Two 25GA370 geared DC motors, specified as 6 V / 280 RPM | Wiring and encoder availability to be confirmed |
| Battery holder | Two-cell 18650 holder | Power connections not yet verified |
| Distance sensor | HC-SR04 | Optional future feature |

## Development Environment

- Windows
- Visual Studio Code with PlatformIO IDE
- Arduino framework, C++
- PlatformIO board: `esp32dev`
- Serial communication: 115200 baud
- I²C clock: 100 kHz

## Sensor Wiring

Disconnect power before changing connections.

| MPU6050 | ESP32 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |
| AD0 | GND |

XDA, XCL, and INT are disconnected. The ESP32 is powered through USB; motors and batteries are disconnected during sensor testing.

## Build and Run

1. Open the project in VS Code.
2. Connect the ESP32 using a USB data cable.
3. Check the assigned serial port in Windows Device Manager.
4. Adjust `upload_port` and `monitor_port` in `platformio.ini` if needed.
5. Close any running serial monitor.
6. Select **PlatformIO → Project Tasks → esp32dev → General → Upload**.
7. After uploading succeeds, open **Monitor** at 115200 baud.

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

COM4 is specific to the development computer and may differ elsewhere.

## Current Firmware: Calibration Capture

The firmware configures:

- Accelerometer range: ±2 g.
- Gyroscope range: ±250°/s.
- Internal low-pass filter setting: `DLPF_CFG = 3`.
- Internal sensor sample rate: 100 Hz.

Typing `c` in the serial monitor starts a three-second countdown, followed by 250 reads spaced by a 20 ms delay plus processing time. Collection takes approximately five seconds.

For each axis, the program reports:

- Mean measurement.
- Sample standard deviation.

Acceleration is reported in g; angular velocity is reported in degrees per second. A failed I²C read aborts the capture.

The program collects summary statistics, not a saved time series of individual samples. No calibration corrections are currently applied.

## Completed Tests

| Test | Result |
| --- | --- |
| ESP32 uptime test | Custom firmware execution and serial output verified |
| MPU6050 identification | WHO_AM_I register at `0x75` returned `0x68` |
| Motion-data acquisition | Acceleration and angular velocity read successfully |
| Six-orientation collection | 250 samples collected for each orientation |

Earlier test firmware is preserved in Git history.

## Accelerometer Calibration Measurements

Each orientation places the named positive sensor axis upward or downward. The sensor was supported and left stationary during collection.

| Orientation | Selected-Axis Mean (g) | Standard Deviation (g) |
| --- | ---: | ---: |
| X up | 1.024742 | 0.001404 |
| X down | -0.974322 | 0.001373 |
| Y up | 0.991470 | 0.001453 |
| Y down | -0.996864 | 0.001320 |
| Z up | 1.198845 | 0.001828 |
| Z down | -0.837765 | 0.001988 |

Full six-axis summaries are stored in `results/calibration/`.

### Preliminary Correction Model

For each axis:

```text
offset = (up_mean + down_mean) / 2
scale = (up_mean - down_mean) / 2
corrected_acceleration = (measured_acceleration - offset) / scale
```

| Axis | Offset (g) | Scale Divisor |
| --- | ---: | ---: |
| X | 0.025210 | 0.999532 |
| Y | -0.002697 | 0.994167 |
| Z | 0.180540 | 1.018305 |

These estimates assume accurate alignment with gravity and use a separate offset and scale for each axis. They do not correct cross-axis effects.

Low variation within a capture indicates steadiness, but does not prove alignment accuracy. Other-axis readings suggest some alignment error, so fresh measurements are needed to validate the corrections.

### Gyroscope Observations

Stationary gyroscope measurements show nonzero bias. Some captures also show increased variation on the X gyro axis.

A separate stationary capture and validation will be used to estimate gyro bias. Gyroscope calibration is not yet complete.

## Progress

- [x] Set up PlatformIO and verify ESP32 execution.
- [x] Verify MPU6050 identification over I²C.
- [x] Acquire acceleration and angular velocity.
- [x] Implement capture means and standard deviations.
- [x] Collect all six stationary orientations.
- [x] Calculate preliminary accelerometer offsets and scales.
- [ ] Apply and independently validate accelerometer corrections.
- [ ] Estimate and validate gyroscope bias.
- [ ] Verify dynamic axis and sign behavior.
- [ ] Implement complementary-filter tilt estimation.
- [ ] Test motors and implement motor control.
- [ ] Implement balancing control and fall shutdown.
- [ ] Measure balancing performance.

## Repository Contents

| Path | Purpose |
| --- | --- |
| `src/main.cpp` | Sensor initialization and calibration-capture firmware |
| `platformio.ini` | Build, upload, and serial configuration |
| `.gitignore` | Excludes generated files such as `.pio/` |
| `results/calibration/` | Six orientation measurement summaries |
| `README.md` | Setup, progress, measurements, and limitations |

## Next Step

Apply the preliminary accelerometer corrections and test them using fresh stationary captures. Check acceleration magnitude across multiple orientations and investigate residual errors before using the measurements for tilt estimation.