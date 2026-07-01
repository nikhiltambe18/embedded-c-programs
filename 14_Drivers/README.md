# 14 — Drivers (Device Driver Development)

## 📌 Objective
Demonstrate how to write production-grade, modular, and reusable peripheral device drivers from scratch (bare-metal) using C. This folder structures device driver code by separating interfaces (`.h`) from implementations (`.c`) and using register boundary mappings.

---

## 📂 Driver Structure

Good firmware architecture separates driver layers to achieve portability and maintainability.

```
14_Drivers/
│
├── README.md               # Folder overview & architectural explanations
├── gpio.h                  # GPIO Driver Header
├── gpio.c                  # GPIO Driver Implementation
├── uart.h                  # UART Driver Header
├── uart.c                  # UART Driver Implementation
├── spi.h                   # SPI Driver Header
├── spi.c                   # SPI Driver Implementation
└── main.c                  # Driver Test Application (integrates all drivers)
```

---

## 📚 Concepts Covered

| Driver | File(s) | Key Architectural Patterns |
|--------|---------|---------------------------|
| **GPIO Driver** | `gpio.h`, `gpio.c` | Pin mode configurations, atomic bit manipulation, state checks |
| **UART Driver** | `uart.h`, `uart.c` | Baud rate math, status checking, buffer management, flag polling |
| **SPI Driver** | `spi.h`, `spi.c` | CPOL/CPHA mode matching, hardware CS pin control, duplex transfer loops |

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — This is the ultimate test of an Embedded Systems Engineer. In advanced interviews (especially at semiconductor firms like Qualcomm, NXP, STMicro, or TI), you will be asked to:
- Write header files with register layout structures (`typedef struct`) matching a datasheet register map.
- Implement an initialization function using pointers and bitwise masks.
- Write standard APIs like `GPIO_WritePin`, `UART_ReceiveByte`, or `SPI_Transfer`.

---

## ⚙️ Compilation Commands

```bash
# Compile the driver test application
gcc -Wall -Wextra -std=c99 -o driver_app main.c gpio.c uart.c spi.c && ./driver_app
```

---

## ❓ Common Interview Questions

1. Why do we model register maps using structures (`typedef struct`)? What compiler guarantee does this rely on? (Hint: Order of structure members, padding).
2. Why is the `volatile` keyword applied to register structure members?
3. What is the difference between a HAL (Hardware Abstraction Layer) driver and a bare-metal register-level driver?
4. How do you prevent structural padding from misaligning your structure compared to the actual register map layout? (Hint: `__attribute__((packed))` or alignment directives).
5. Why are hardware register addresses cast to volatile struct pointers (e.g. `#define GPIOA ((GPIO_Regs_t *)0x48000000)`)?
6. Write a complete header file mapping for a simulated peripheral register set.
