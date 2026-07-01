# 08 — UART Programming

## 📌 Objective
Understand the design, implementation, and register-level programming of Universal Asynchronous Receiver-Transmitter (UART/USART). UART is the most common asynchronous serial protocol used for console debugging, PC-to-MCU logging, and low-speed inter-device data transfers.

---

## 📚 Concepts Covered

| Concept | Description |
|---------|-------------|
| **Baud Rate Calculation** | Deriving clock dividers for USART_BRR register |
| **Polling TX/RX** | Busy-wait register status checks for characters/strings |
| **Ring Buffer RX** | Interrupt-safe circular buffer implementation to prevent data loss |
| **Frame Protocol** | Custom packet framing with Start of Frame (SOF), length, payload, CRC, and End of Frame (EOF) |

---

## 🔌 Embedded Applications

- **UART Logging (`printf` retargeting)** → Serial terminal output for firmware debugging.
- **Bootloader Mode** → Uploading new firmware binary over UART (e.g., STM32 System Bootloader).
- **Communication Buses** → Interfacing with GPS modules (NMEA sentences), ESP8266 Wi-Fi modules (AT commands), and Bluetooth modules (HC-05).
- **LIN Bus** → Lower-speed automotive sensor and actuator networks (UART-derived).

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — Crucial for any embedded systems engineer interview. Candidates are frequently asked to:
- Write a ring buffer implementation for UART RX.
- Explain UART frame formats, baud rate generation, and synchronization without a clock line.
- Contrast UART with SPI and I2C.

---

## ❓ Common Interview Questions

1. Why is UART called "Asynchronous"? How do receiver and transmitter synchronize?
2. What are start and stop bits? Why are they necessary?
3. How is the Baud Rate Register (BRR) value calculated? Given a 16MHz clock, configure UART for 9600 baud.
4. What is an overrun error? How is it handled?
5. Why is a Ring Buffer (circular buffer) used for receiving UART data? What happens if you don't use it?
6. How do you implement `printf` retargeting to UART in C?
7. Explain the difference between UART and USART.
8. How do you handle parity errors in software?

---

## ⚙️ Compilation Commands

```bash
# Compile and run UART programming demonstration
gcc -Wall -Wextra -std=c99 -o uart_prog uart_programming.c && ./uart_prog
```

---

## 📊 Expected Outputs

```
=== UART PROGRAMMING DEMONSTRATION ===

--- UART Initialization ---
UART initialized:
  Baud Rate : 115200 bps
  Word Length: 8 bits
  Stop Bits  : 1
  Parity     : NONE
  BRR        : 729
  CR1        : 0x0000200C

--- Transmit Characters ---
TX byte: 0x48 = 'H'
TX byte: 0x65 = 'e'
TX byte: 0x6C = 'l'
TX byte: 0x6C = 'l'
TX byte: 0x6F = 'o'
TX byte: 0x0D = '.'
TX byte: 0x0A = '.'

--- Transmit String ---
Sending: "Embedded UART Demo
"Bytes sent: 20

--- Ring Buffer (Interrupt-driven RX) ---
Ring buffer count: 5
Reading from ring buffer: HELLO

--- UART Echo Logic ---
RX: 0x54 'T' → Echo TX: 0x54 'T'
RX: 0x65 'e' → Echo TX: 0x65 'e'
RX: 0x73 's' → Echo TX: 0x73 's'
RX: 0x74 't' → Echo TX: 0x74 't'
RX: 0x31 '1' → Echo TX: 0x31 '1'
RX: 0x32 '2' → Echo TX: 0x32 '2'
RX: 0x33 '3' → Echo TX: 0x33 '3'

--- Custom UART Protocol Frame ---
Frame built:
  SOF     : 0xAA
  Length  : 4 bytes
  Command : 0x10
  Payload : 0x01 0x02 0x03 0x04 
  CRC     : 0x16
  EOF     : 0x55
```
