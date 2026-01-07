# ESP32 BLE Air Mouse (MPU6050)

An **air mouse** allows cursor control through **hand movement in free space**, eliminating the need for a physical surface.  
This project uses gyroscope data to translate natural wrist motion into real-time mouse movement.

This project implements a **Bluetooth Low Energy (BLE) Air Mouse** using an **ESP32** and an **MPU6050 gyroscope sensor**.  
Hand motion controls the mouse cursor, while physical buttons handle mouse clicks and mode switching.

---

## 📌 Features

- BLE HID mouse (works with Windows, Linux, Android)
- Gyroscope-based cursor movement
- Physical **Left Click** and **Right Click** buttons
- **Mode toggle button** to enable / disable motion control
- RGB LED status indication
- Stable BLE-first initialization (prevents ESP32 crashes)

---

## 🧠 How It Works

- The ESP32 acts as a **BLE Mouse device**
- MPU6050 provides **gyroscope rotation data**
- Gyro values are mapped to mouse X/Y movement
- Buttons send standard mouse click events
- RGB LED indicates system state

---

## 🔌 Hardware Required

- ESP32 (DevKit / Dev Module)
- MPU6050 (I²C)
- 3 × Push buttons
- RGB LED
- Resistors (for LED and buttons if required)
- Power supply (USB or regulated 3.3 V)

---

## 📍 Pin Mapping

### MPU6050 (I²C)
| Signal | ESP32 GPIO |
|------|------------|
| SDA | GPIO 23 |
| SCL | GPIO 22 |

### Buttons (Active LOW)
| Function | GPIO |
|--------|------|
| Left Click | GPIO 21 |
| Right Click | GPIO 19 |
| Mode Toggle | GPIO 18 |

### RGB LED
| Color | GPIO |
|------|------|
| Red | GPIO 14 |
| Green | GPIO 12 |
| Blue | GPIO 13 |

---

## 💡 RGB LED Status

| Color | Meaning |
|-----|--------|
| 🔵 Blue | Waiting for BLE connection |
| 🟢 Green | BLE connected |
| 🔴 Red | MPU6050 connection error |

---

## 🖱️ Controls

- **Left Button** → Mouse Left Click  
- **Right Button** → Mouse Right Click  
- **Mode Button** → Toggle motion control ON / OFF  
- **Hand Tilt** → Move cursor (when motion enabled)

---

## ▶️ How to Upload

1. Open `airmouse.ino` in **Arduino IDE**
2. Install required libraries via **Library Manager**
3. Select the correct **ESP32 board**
4. Select the correct **COM port**
5. Upload the sketch
6. Pair the device via Bluetooth as a mouse

---

## ⚙️ Software & Libraries

Required Arduino libraries:
- `Wire`
- `MPU6050`
- `BleMouse`

Install via **Arduino Library Manager** before compiling.

---

## ⚠️ Notes

- BLE must be initialized **before** I²C to avoid ESP32 crashes
- MPU6050 gyroscope may have slight drift without calibration
- Cursor sensitivity can be adjusted by changing:
  ```cpp
  int moveX = gy / 150;
  int moveY = gx / 150;
