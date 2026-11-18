# Self-Balancing Robot

An ESP32-based two-wheel robot project focused on embedded firmware, sensor calibration, orientation estimation, and feedback control.

The project is under development. Current work focuses on measuring and validating the MPU6050 before implementing balance control.

## Current Status

- ESP32 firmware upload and serial communication verified.
- MPU6050 communication and identification verified over I2C.
- Accelerometer and gyroscope readings acquired through direct register access.
- Six-orientation accelerometer calibration completed.
- Accelerometer offset and scale corrections implemented.
- Fresh captures in six orientations passed an initial acceleration-magnitude check.
- Gyroscope bias correction, tilt estimation, and motor control remain to be implemented.

## Hardware

| Component | Role | Status |
|---|---|---|
| ESP32 development board | Firmware and control | In use |
| MPU6050 module | Acceleration and angular velocity sensing | In use |
| TB6612FNG motor driver | Motor drive | Not integrated yet |
| Two DC geared motors and wheels | Robot movement | Not integrated yet |

Current sensor testing uses USB power with the motors and motor battery disconnected.

## Development Environment

- Visual Studio Code
- PlatformIO
- Arduino framework
- C++
- Git and GitHub
- Serial monitor at 115200 baud

## MPU6050 Wiring

| MPU6050 pin | ESP32 connection |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |
| AD0 | GND |
| XDA, XCL, INT | Unconnected |

The sensor uses I2C address `0x68`. Its `WHO_AM_I` register returns `0x68`.

Disconnect power before changing wiring.

## Build and Run

1. Open the project folder in VS Code with PlatformIO installed.
2. Connect the ESP32 using a USB data cable.
3. Build and upload the firmware using PlatformIO.
4. Open the serial monitor at 115200 baud.
5. Allow the sensor to warm up for about one minute.
6. Support the sensor securely in the desired orientation.
7. Send `c` to start a capture.
8. Leave the sensor untouched during the three-second countdown and capture.

The current Windows configuration uses COM4. Change the port if Windows assigns a different one.

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
upload_port = COM4
monitor_port = COM4
monitor_speed = 115200
```

## Firmware

The firmware initializes the MPU6050 and reads acceleration and angular velocity using a 14-byte I2C burst read.

Current configuration:

- Accelerometer range: ±2 g
- Gyroscope range: ±250 degrees per second
- Accelerometer conversion: 16384 LSB/g
- Gyroscope conversion: 131 LSB/(degree per second)
- I2C clock: 100 kHz
- Sensor sample rate configured to 100 Hz
- Capture loop includes a 20 ms delay between reads
- 250 samples per capture

Each capture reports the mean and sample standard deviation of all six axes. Statistics are calculated incrementally using Welford's method.

Accelerometer corrections are applied before calculating statistics. Gyroscope readings remain uncorrected.

A failed sensor read causes the capture to be discarded.

## Accelerometer Calibration

Separate stationary captures were collected with each axis pointing upward and downward.

The selected-axis measurements before correction were:

| Orientation | Selected-axis mean (g) | Standard deviation (g) |
|---|---:|---:|
| X up | 1.024742 | 0.001404 |
| X down | -0.974322 | 0.001373 |
| Y up | 0.991470 | 0.001453 |
| Y down | -0.996864 | 0.001320 |
| Z up | 1.198845 | 0.001828 |
| Z down | -0.837765 | 0.001988 |

For each axis, the offset and scale divisor were calculated using the expected +1 g and -1 g readings:

```text
offset = (up_mean + down_mean) / 2
scale = (up_mean - down_mean) / 2

corrected_acceleration = (measured_acceleration - offset) / scale
```

The firmware uses these parameters:

| Axis | Offset (g) | Scale divisor |
|---|---:|---:|
| X | 0.025210 | 0.999532 |
| Y | -0.002697 | 0.994167 |
| Z | 0.180540 | 1.018305 |

These parameters apply to the sensor measured in this project.

Calibration capture summaries are stored in `results/calibration/`.

## Accelerometer Validation

After applying the corrections, fresh captures were collected in all six orientations.

The initial project acceptance target was a magnitude of mean acceleration between **0.98 g and 1.02 g** while stationary.

| Orientation | Mean X (g) | Mean Y (g) | Mean Z (g) | Magnitude (g) | Result |
|---|---:|---:|---:|---:|---|
| X up | 0.999331 | 0.007850 | -0.006546 | 0.999384 | Pass |
| X down | -1.006889 | -0.007105 | -0.037624 | 1.007617 | Pass |
| Y up | -0.017107 | 1.002021 | -0.023237 | 1.002436 | Pass |
| Y down | 0.009532 | -0.999676 | -0.022333 | 0.999971 | Pass |
| Z up | -0.059078 | -0.003522 | 1.000027 | 1.001777 | Pass |
| Z down | 0.054704 | 0.001784 | -0.998970 | 1.000468 | Pass |

Magnitude is calculated from the three axis means:

```text
magnitude = sqrt(mean_x² + mean_y² + mean_z²)
```

All six captures met the initial target. The largest magnitude deviation from 1 g was approximately 0.76%.

The first Y-down validation capture showed elevated gyroscope variation and was repeated. The table uses the steadier repeat.

Validation summaries are stored in `results/validation/`.

### Limitations

- The magnitude target is a project check, not a manufacturer accuracy specification.
- Passing this check does not establish tilt-angle accuracy or dynamic performance.
- Calibration assumes each selected axis was aligned vertically during its capture.
- The correction model handles per-axis offset and scale, but not cross-axis coupling.
- Residual readings on other axes may include positioning error and remaining sensor error.
- Gyroscope bias has not yet been corrected.

## Repository Contents

| Path | Contents |
|---|---|
| `src/main.cpp` | Sensor initialization, corrected readings, and capture statistics |
| `platformio.ini` | Build, upload, and serial configuration |
| `results/calibration/` | Six uncorrected calibration capture summaries |
| `results/validation/` | Six corrected validation capture summaries |
| `.gitignore` | Generated and local files excluded from version control |
| `README.md` | Project status, setup, methods, and results |

## Roadmap

- [x] Verify ESP32 programming and serial output
- [x] Verify MPU6050 identification and communication
- [x] Read acceleration and angular velocity
- [x] Collect six-orientation calibration data
- [x] Implement accelerometer offset and scale corrections
- [x] Check corrected acceleration magnitude in six orientations
- [ ] Estimate and correct stationary gyroscope bias
- [ ] Implement and validate tilt estimation
- [ ] Integrate and test motor control
- [ ] Implement a timed balance-control loop
- [ ] Tune balance control and document robot performance

## Next Step

Measure stationary gyroscope bias, apply the correction, and verify the remaining angular-rate error before implementing tilt estimation.