# 🔧 Embedded C Programs
### A Complete Interview Preparation Repository for Electronics Engineering Students

[![Language](https://img.shields.io/badge/Language-C%20(Embedded)-blue.svg)](https://en.wikipedia.org/wiki/Embedded_C)
[![Standard](https://img.shields.io/badge/Standard-ANSI%20C99-green.svg)](https://en.wikipedia.org/wiki/C99)
[![Compiler](https://img.shields.io/badge/Compiler-GCC-orange.svg)](https://gcc.gnu.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Target](https://img.shields.io/badge/Target-Embedded%20Systems-red.svg)](#)

---

## 📌 Repository Overview

This repository is a **comprehensive, interview-ready collection of Embedded C programs** designed for Electronics Engineering students targeting roles at leading Automotive and Semiconductor companies such as:

| Company | Domain |
|---------|--------|
| **Bosch** | Automotive Electronics |
| **Continental** | ADAS, Body Electronics |
| **Aptiv** | Electrical Architecture |
| **Valeo** | Powertrain, Lighting |
| **Visteon** | Cockpit Electronics |
| **Harman** | Infotainment |
| **NXP Semiconductors** | MCUs, Automotive ICs |
| **STMicroelectronics** | STM32, Sensors |
| **Texas Instruments** | MCUs, DSPs |
| **Qualcomm** | Embedded Systems |
| **Renesas** | Automotive MCUs |
| **Cummins** | Engine ECUs |
| **Lumax** | Automotive Lighting |
| **UCAL** | Fuel Systems |

---

## 📁 Repository Structure

```
embedded-c-programs/
│
├── 01_Basic_C/                  ← Variables, Loops, Functions, Sorting, Searching
├── 02_Bit_Manipulation/         ← Set/Clear/Toggle Bits, Masking, Rotation
├── 03_Pointers/                 ← Pointer Arithmetic, Function Pointers, Void Pointers
├── 04_Structures_Unions/        ← Structs, Unions, Bit Fields, Enums, Typedef
├── 05_Embedded_C_Basics/        ← volatile, static, extern, Macros, Memory Mapping
├── 06_GPIO_Programming/         ← LED, Button, Traffic Light, 7-Segment
├── 07_Timer_Programming/        ← Software Delay, Timer Overflow, Stopwatch
├── 08_UART_Programming/         ← Init, TX/RX, String Transfer, Echo
├── 09_I2C_Programming/          ← Master TX/RX, EEPROM, Sensor Interface
├── 10_SPI_Programming/          ← Master/Slave, Flash Memory Interface
├── 11_ADC_Programming/          ← Analog Read, Temp Sensor, Potentiometer
├── 12_PWM_Programming/          ← LED Dimming, Servo, DC Motor
├── 13_Interrupts/               ← External, Timer, Button ISR
├── 14_Drivers/                  ← GPIO, UART, SPI, I2C, ADC Driver Modules
└── 15_Mini_Projects/            ← Thermometer, Door Lock, Smart Parking, etc.
```

---

## 🎯 Skills Covered

### Core C Skills
- ANSI C / Embedded C programming
- Bit manipulation and register-level operations
- Pointers, arrays, and memory management
- Structures, unions, enums, and typedefs
- Recursion, sorting, and searching algorithms

### Embedded Systems Skills
- GPIO, UART, SPI, I2C, ADC, PWM, Timer configuration
- Interrupt Service Routines (ISR) and NVIC
- Memory-mapped register access
- Peripheral driver development
- Real-time constraints and delay mechanisms

### Industry Keywords (ATS-Optimized)
`Embedded C` `RTOS` `GPIO` `UART` `SPI` `I2C` `ADC` `PWM` `CAN` `LIN`  
`Interrupt` `ISR` `DMA` `MCU` `ARM Cortex-M` `AUTOSAR` `MISRA-C`  
`Bit Manipulation` `Volatile` `Memory Mapped` `Bare Metal` `Driver Development`

---

## 📚 Interview Preparation Guide

### Phase 1: Master the Fundamentals (Week 1–2)
- [ ] Complete `01_Basic_C` — Variables, Loops, Functions, Recursion
- [ ] Complete `02_Bit_Manipulation` — All 14 programs
- [ ] Complete `03_Pointers` — All pointer types and use cases

### Phase 2: Embedded C Concepts (Week 3–4)
- [ ] Study `04_Structures_Unions` — Bit fields, unions for registers
- [ ] Study `05_Embedded_C_Basics` — volatile, static, extern, macros
- [ ] Understand memory-mapped I/O and register access

### Phase 3: Peripheral Programming (Week 5–6)
- [ ] Implement `06_GPIO_Programming` → `12_PWM_Programming`
- [ ] Understand initialization sequences for each peripheral
- [ ] Write initialization code from scratch without references

### Phase 4: Interrupt & Driver Development (Week 7)
- [ ] Study `13_Interrupts` — ISR design patterns
- [ ] Complete `14_Drivers` — Full driver architecture

### Phase 5: Integration & Projects (Week 8)
- [ ] Build `15_Mini_Projects` — Apply all knowledge
- [ ] Review each mini project's system architecture
- [ ] Practice explaining each project to an interviewer

---

## 🧭 Learning Roadmap

```
C Fundamentals → Bit Manipulation → Pointers
       ↓
Structures & Unions → Embedded C Keywords
       ↓
GPIO → UART → SPI → I2C → ADC → PWM
       ↓
Timers → Interrupts
       ↓
Driver Development → Mini Projects
       ↓
Interview Ready ✅
```

---

## 🛠️ Compilation

All programs compile with GCC. Use the following standard command:

```bash
gcc -Wall -Wextra -std=c99 -o output program.c
./output
```

For embedded simulation (host-based):
```bash
gcc -Wall -std=c99 -DSIMULATION -o output program.c
```

---

## 📋 Frequently Asked Interview Topics

| Topic | Importance | Covered In |
|-------|-----------|------------|
| Volatile keyword | ⭐⭐⭐⭐⭐ | 05_Embedded_C_Basics |
| Bit manipulation | ⭐⭐⭐⭐⭐ | 02_Bit_Manipulation |
| Interrupt handling | ⭐⭐⭐⭐⭐ | 13_Interrupts |
| UART protocol | ⭐⭐⭐⭐⭐ | 08_UART_Programming |
| I2C vs SPI | ⭐⭐⭐⭐⭐ | 09, 10 |
| Memory layout | ⭐⭐⭐⭐ | 05_Embedded_C_Basics |
| Pointers & arrays | ⭐⭐⭐⭐ | 03_Pointers |
| Function pointers | ⭐⭐⭐⭐ | 03_Pointers |
| ADC operation | ⭐⭐⭐⭐ | 11_ADC_Programming |
| PWM generation | ⭐⭐⭐⭐ | 12_PWM_Programming |
| Driver architecture | ⭐⭐⭐⭐⭐ | 14_Drivers |

---

## 👨‍💻 Author

Built for **Electronics Engineering students** targeting **Embedded Software Engineer roles** in the Automotive and Semiconductor industry.

> "The difference between a good embedded engineer and a great one is understanding *why* every bit is set."

---

## 📄 License

MIT License — Free to use for learning and interview preparation.
