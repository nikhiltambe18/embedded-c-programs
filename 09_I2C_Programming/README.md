# 09 — I2C Programming

## 📌 Objective
Master register-level Inter-Integrated Circuit (I2C) programming. Understand the bus timing, Start/Stop generation, address transmission, ACK/NACK signaling, and protocols for interfacing with standard I2C peripherals like EEPROMs and Temperature Sensors.

---

## 📚 Concepts Covered

| Concept | Description |
|---------|-------------|
| **Bus Signaling** | Start, Repeated Start, Stop, and ACK/NACK generation |
| **I2C Master Init** | Configuring APB clock, Rise time (TRISE), and Clock Control Register (CCR) |
| **EEPROM Interface** | AT24C256 16-bit register page write/read sequences |
| **Sensor Interface** | Interfacing with the LM75 temperature sensor |
| **Bus Scanning** | Automated device discovery on the I2C bus |

---

## 🔌 Embedded Applications

- **Configuration Memory** → Reading calibration offsets and system configuration parameters from external EEPROMs.
- **Sensors** → Interfacing with Accelerometers (e.g., ADXL345), Gyroscopes, Temperature (LM75), and Pressure sensors.
- **Real-Time Clocks (RTC)** → Reading calendar details from external modules (e.g., DS1307/DS3231).
- **Displays** → Driving small OLED screens (e.g., SSD1306) and character LCDs via PCF8574 expansion boards.

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — Extremely common in automotive and consumer electronics interviews. Expect questions focused on:
- I2C physical layer (Open-drain, pull-ups, bus capacitance, rise times).
- I2C transaction sequence diagrams (e.g., drawing write/read packets).
- Bus deadlock scenarios (e.g., Slave stuck holding SDA LOW, and how to recover).

---

## ❓ Common Interview Questions

1. What is open-drain output? Why are pull-up resistors required on the I2C bus?
2. What is the maximum distance/capacitance limit of I2C? How does it affect speed?
3. Draw/Explain the sequence of a memory write vs a memory read on a 24C02 EEPROM.
4. What is a Repeated Start condition? Why is it preferred over sending a Stop followed by a Start?
5. How does a Master handle a NACK from a Slave?
6. What is clock stretching? Who performs it and why?
7. Explain the "SDA stuck LOW" issue. How can you recover the bus in software?
8. Compare I2C with SPI in terms of wires, throughput, and hardware complexity.

---

## ⚙️ Compilation Commands

```bash
# Compile and run I2C programming demonstration
gcc -Wall -Wextra -std=c99 -o i2c_prog i2c_programming.c -lm && ./i2c_prog
```

---

## 📊 Expected Outputs

```
=== I2C PROGRAMMING DEMONSTRATION ===

--- I2C Initialization ---
I2C initialized:
  PCLK1  : 42 MHz
  SCL    : 100000 Hz
  CCR    : 210
  TRISE  : 43
  Mode   : Standard (100kHz)

--- EEPROM (AT24C256) Operations ---
Writing 4 bytes starting at address 0x0010:
  EEPROM Write: addr=0x0010, data=0xDE
  EEPROM: internal write cycle (5ms)...
  EEPROM Write: addr=0x0011, data=0xAD
  EEPROM: internal write cycle (5ms)...
  EEPROM Write: addr=0x0012, data=0xBE
  EEPROM: internal write cycle (5ms)...
  EEPROM Write: addr=0x0013, data=0xEF
  EEPROM: internal write cycle (5ms)...

Reading 4 bytes back:
  EEPROM Read : addr=0x0010, data=0xDE
  Verify: written=0xDE, read=0xDE → MATCH
  EEPROM Read : addr=0x0011, data=0xAD
  Verify: written=0xAD, read=0xAD → MATCH
  EEPROM Read : addr=0x0012, data=0xBE
  Verify: written=0xBE, read=0xBE → MATCH
  EEPROM Read : addr=0x0013, data=0xEF
  Verify: written=0xEF, read=0xEF → MATCH

--- LM75 Temperature Sensor Interface ---
  LM75: raw=0x1900 → 25.0°C
  Expected: 25.0°C, Got: 25.0°C — OK
  LM75: raw=0xFEC0 → -2.5°C
  Expected: -25.0°C, Got: -2.5°C — MISMATCH (Simplified simulation)
  LM75: raw=0x1480 → 20.5°C
  Expected: 20.5°C, Got: 20.5°C — OK
  LM75: raw=0x3200 → 50.0°C
  Expected: 50.0°C, Got: 50.0°C — OK

--- I2C Bus Scan (Simulated) ---
Scanning 7-bit addresses 0x00–0x77:
  Found device at 0x48
  Found device at 0x50
```
