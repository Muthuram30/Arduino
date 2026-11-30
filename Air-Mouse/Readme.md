# ESP32 BLE Air Mouse

An ESP32 presents itself as a Bluetooth Low Energy mouse. The MPU6050 gyroscope turns wrist rotation into relative cursor movement. Two buttons handle left and right mouse presses and releases, and a third toggles motion control while leaving the buttons enabled.

## Wiring

| Part | Signal | ESP32 GPIO |
| --- | --- | --- |
| MPU6050 | SDA | 23 |
| MPU6050 | SCL | 22 |
| Left button | Active low | 21 |
| Right button | Active low | 19 |
| Motion toggle | Active low | 18 |
| Common-cathode RGB LED | Red, green, blue | 14, 12, 13 |

Connect each button between its GPIO and ground. The sketch enables the ESP32's internal pull-ups. Connect the LED through current-limiting resistors. Power a 3.3 V-compatible MPU6050 breakout from 3.3 V, share the ESP32 ground, and configure the sensor for I²C address `0x68` (AD0 low). On classic ESP32 boards where GPIO 12 selects the flash voltage, keep it low at reset.

## Build and pair

1. Install ESP32 Arduino board support. The sketch targets a classic ESP32 Dev Module with Arduino-ESP32 2.x.
2. Install [ESP32 BLE Mouse 0.3.1](https://github.com/T-vK/ESP32-BLE-Mouse/releases/tag/0.3.1) and **Adafruit MPU6050** with its Library Manager dependencies.
3. Save [airmouse.ino](airmouse.ino) in a local folder named `airmouse`. Open it in Arduino IDE, select the board and serial port, and upload.
4. Keep the sensor still for the first two seconds after reset while the gyro calibrates. Pair **ESP32 Air Mouse** in the host's Bluetooth settings.

| LED | Meaning |
| --- | --- |
| Blue | Waiting for a BLE connection |
| Green | BLE connected |
| Red | MPU6050 initialization or calibration failed. The mouse buttons remain enabled. |

Adjust `pixelsPerRadian` for sensitivity. If the IMU is mounted differently, swap or invert the axes in `loop()`. Compilation, pairing and cursor behavior remain unverified.
