# Self-Balancing Robot

A two-wheel self-balancing robot project focused on embedded C++, sensor communication, feedback control, and experimental validation.

**Current status:** The ESP32 communicates with the MPU6050 over I²C and reads acceleration and angular velocity. Stationary measurements and a Z-axis flip test have been performed. Sensor calibration, tilt estimation, and balancing control are still in progress or planned.

## Project Goals

- Develop firmware for sensor acquisition and motor control.
- Estimate tilt using accelerometer and gyroscope measurements.
- Implement a fixed-rate balancing controller.
- Evaluate performance through repeatable tests and recorded data.
- Document hardware connections, design decisions, and results.

## Hardware

| Component | Part / Specification | Status |
| --- | --- | --- |
| Microcontroller | ESP32 development board with USB-C and CH340 USB-to-serial interface | Firmware upload and serial communication verified |
| Motion sensor | MPU6050 | Identification and motion-data reads working; calibration pending |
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

Disconnect power before changing wiring.

| MPU6050 Pin | ESP32 Pin | Function |
| --- | --- | --- |
| VCC | 3V3 | Sensor module power |
| GND | GND | Shared ground |
| SDA | GPIO21 | I²C data |
| SCL | GPIO22 | I²C clock |
| AD0 | GND | Selects I²C address `0x68` |

XDA, XCL, and INT are disconnected for the current test. The ESP32 is powered through USB, with the motor circuitry and batteries disconnected.

## Current Firmware

The firmware:

1. Initializes I²C communication.
2. Resets and wakes the MPU6050.
3. Configures the accelerometer for ±2 g.
4. Configures the gyroscope for ±250°/s.
5. Enables the sensor's internal low-pass filtering.
6. Sets the internal sample rate to 100 Hz.
7. Reads acceleration and gyroscope data in a single 14-byte burst, skipping the temperature value.
8. Converts signed measurements into g and degrees per second.
9. Prints comma-separated values approximately five times per second.

The conversion factors are:

- Accelerometer: 16,384 counts per g.
- Gyroscope: 131 counts per degree per second.

The internal sample rate and serial reporting rate are different. This program reads the latest measurements for inspection; it does not log every internal sample or implement a balancing control loop.

No calibration corrections are currently applied.

## Build and Run

1. Open the PlatformIO project folder in VS Code.
2. With power disconnected, wire the MPU6050 as shown above.
3. Connect the ESP32 using a USB data cable.
4. Find its serial port in **Device Manager → Ports (COM & LPT)**.
5. Set `upload_port` and `monitor_port` in `platformio.ini` to the assigned port.
6. Close any running serial monitor.
7. Select **PlatformIO → Project Tasks → esp32dev → General → Upload**.
8. After uploading succeeds, open **Monitor** at 115200 baud.

Uploading replaces the application stored on the ESP32.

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

`COM4` is the port assigned on the development computer. Other computers may assign a different port.

### Serial Output

```text
ax_g,ay_g,az_g,gx_dps,gy_dps,gz_dps
```

| Columns | Meaning | Units |
| --- | --- | --- |
| `ax_g`, `ay_g`, `az_g` | Acceleration along X, Y, and Z | g |
| `gx_dps`, `gy_dps`, `gz_dps` | Angular velocity around X, Y, and Z | Degrees per second |

## Tests and Observations

### ESP32 Execution and Serial Communication

**Result:** Passed.

Custom uptime firmware was uploaded successfully and produced serial messages approximately once per second at 115200 baud.

### MPU6050 Identification

**Result:** Passed.

The ESP32 read `0x68` from the `WHO_AM_I` register at `0x75`, matching the expected MPU6050 identification value.

The identification-test firmware is preserved in Git history. The current firmware reads motion measurements.

### Stationary Motion Measurements

**Result:** Data acquisition working; calibration pending.

After the sensor was supported and left untouched, readings became substantially more stable. Both acceleration offsets and nonzero stationary gyroscope readings were observed.

One stationary capture showed approximately:

| Measurement | Observed Value |
| --- | --- |
| X acceleration | −0.032 g |
| Y acceleration | −0.060 g |
| Z acceleration | +1.190 g |
| X angular velocity | −1.66°/s |
| Y angular velocity | −1.02°/s |
| Z angular velocity | −0.64°/s |

These are approximate observations from serial output, not calibration constants.

### Z-Axis Flip Test

**Result:** Expected sign reversal observed; acceleration offset requires calibration.

| Orientation | Approximate Z Acceleration |
| --- | --- |
| Z axis pointing upward | +1.190 g |
| Z axis pointing downward | −0.842 g |

Assuming the Z axis was close to vertical in both positions, the pair suggests:

- Z-axis offset: approximately +0.174 g.
- Z-axis scale factor: approximately 1.016.

These estimates are preliminary. They were derived from short serial captures rather than controlled averages and have not been applied to the firmware.

Gyroscope readings also differed between captures, so a longer stationary measurement is needed before selecting bias corrections.

## Progress

- [x] Configure the ESP32 PlatformIO project.
- [x] Upload custom firmware and verify USB serial output.
- [x] Connect the MPU6050 over I²C.
- [x] Verify the sensor identification register.
- [x] Read acceleration and angular velocity in physical units.
- [x] Observe stationary measurements and Z-axis sign reversal.
- [ ] Collect averaged calibration measurements in six orientations.
- [ ] Estimate and validate accelerometer offsets and scales.
- [ ] Estimate and validate stationary gyroscope bias.
- [ ] Verify all sensor axes and sign conventions.
- [ ] Implement tilt estimation with a complementary filter.
- [ ] Verify motor wiring and implement motor control.
- [ ] Implement a fixed-rate balancing controller.
- [ ] Add motor shutdown when the robot falls.
- [ ] Measure balancing performance.

## Repository Files

| File | Purpose |
| --- | --- |
| `src/main.cpp` | Current MPU6050 motion-reading firmware |
| `platformio.ini` | Board, framework, upload, and serial configuration |
| `.gitignore` | Excludes generated files such as `.pio/` |
| `README.md` | Project overview, wiring, setup, and test results |

## Next Milestone

Implement a calibration-data collection mode that reports the mean and variation of stationary measurements.

Collect accelerometer data with each axis pointing upward and downward, then estimate offsets and scale factors. Measure stationary gyroscope bias separately.

Validate corrections using fresh measurements before using the sensor for tilt estimation.

## Planned Robot Performance Tests

- Comparison of raw and filtered tilt estimates.
- Motor response and deadband measurements.
- Balance duration and tilt error.
- Control-loop timing and consistency.
- Recovery from repeatable disturbances.

Results will be added with test conditions and limitations as each subsystem is completed.