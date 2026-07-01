# 10 — SPI Programming

## 📌 Objective
Master the register-level programming of the Serial Peripheral Interface (SPI) bus. Understand high-speed full-duplex transfers, SPI mode configurations (CPOL/CPHA), chip-select timing, and commands required to interface with memory devices like SPI NOR Flash.

---

## 📚 Concepts Covered

| Concept | Description |
|---------|-------------|
| **SPI Modes (0-3)** | Configured based on clock polarity (CPOL) and clock phase (CPHA) |
| **Full-Duplex Transfer** | Simultaneously transmitting on MOSI and receiving on MISO |
| **NOR Flash Interface** | W25Qxx SPI commands: Write Enable, Page Program, Sector Erase, Read ID |
| **DMA vs Polling** | Conceptual overview of polling registers vs DMA buffer loading |

---

## 🔌 Embedded Applications

- **External Flash/SRAM** → Storing graphic assets, logs, calibration tables, or firmware files (W25Qxx, Winbond series).
- **Display Controllers** → Driving high-frame-rate TFT LCDs (e.g., ILI9341).
- **Communication Modules** → Interfacing with SD cards (SPI mode), LoRa modules (SX1276), or Ethernet chips (ENC28J60).
- **Automotive Sensors** → Interfacing with high-precision ADCs, DACs, and Inertial Measurement Units (IMUs).

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — SPI is standard in modern MCUs due to its high-speed capabilities (50MHz+). Common questions check:
- How SPI modes differ and how to select the right mode for a datasheet.
- Signal integrity at high clock frequencies (reflection, trace length matching).
- Daisy-chain configuration vs individual CS lines.

---

## ❓ Common Interview Questions

1. Explain the four SPI clock modes. Draw the SCK and MOSI waveforms for Mode 0 vs Mode 3.
2. Why does SPI not require slave addressing? How does it manage multiple slaves?
3. What is full-duplex communication? Write a simple C function to transmit and receive a byte simultaneously.
4. Why is a dummy byte (like 0xFF) transmitted during an SPI read transaction?
5. What is a "Mode Fault" (MODF) in SPI?
6. Compare the data rate and overhead of I2C and SPI.
7. Explain how to daisy-chain SPI devices. What are the advantages and drawbacks?
8. Explain the function of the Write Enable Latch (WEL) in SPI Flash chips. Why is it reset automatically after a program/erase?

---

## ⚙️ Compilation Commands

```bash
# Compile and run SPI programming demonstration
gcc -Wall -Wextra -std=c99 -o spi_prog spi_programming.c && ./spi_prog
```

---

## 📊 Expected Outputs

```
=== SPI PROGRAMMING DEMONSTRATION ===

--- SPI Initialization ---
SPI initialized:
  Mode     : 0 (CPOL=0, CPHA=0)
  Baud Div : fPCLK/8
  Bit Order: MSB first
  Data Size: 8-bit
  CR1      : 0x00000314

--- Single Byte Transfer ---
TX: 0xAA → RX: 0x55
TX: 0x55 → RX: 0xAA
TX: 0x12 → RX: 0xED
TX: 0x34 → RX: 0xCB

--- SPI Flash (W25Q32) Operations ---
  Flash JEDEC ID: 0xEF4016 (Manufacturer=0xEF, Type=0x40, Size=0x16)

Writing firmware chunk to address 0x000000:
  Flash: WRITE ENABLE sent
  Flash Write: addr=0x000000, 8 bytes written

Reading back from address 0x000000:
  Flash Read: addr=0x000000, len=8, data=[0xDE 0xAD 0xBE 0xEF 0x01 0x02 0x03 0x04 ]

Verification:
  [0] Written=0xDE, Read=0xDE → OK
  [1] Written=0xAD, Read=0xAD → OK
  [2] Written=0xBE, Read=0xBE → OK
  [3] Written=0xEF, Read=0xEF → OK
  [4] Written=0x01, Read=0x01 → OK
  [5] Written=0x02, Read=0x02 → OK
  [6] Written=0x03, Read=0x03 → OK
  [7] Written=0x04, Read=0x04 → OK
Overall: PASS
```
