# 02 — Bit Manipulation

## 📌 Objective
Master bitwise operations — the most fundamental and frequently tested skill in Embedded C interviews. Every MCU register is manipulated at the bit level. You MUST know bit manipulation to configure GPIO, UART, SPI, I2C, ADC, and every peripheral register.

---

## 📚 Concepts Covered

| Program | Concepts |
|---------|----------|
| set_bit.c | Bit Set using OR operator |
| clear_bit.c | Bit Clear using AND + NOT |
| toggle_bit.c | Bit Toggle using XOR |
| check_bit.c | Bit Read using AND + shift |
| count_set_bits.c | Hamming Weight, Brian Kernighan's algorithm |
| swap_nibbles.c | Nibble manipulation, shift operations |
| extract_bits.c | Bit masking and extraction |
| bit_masking.c | Register configuration masking |
| rotate_bits.c | Circular shift left/right |
| power_of_two.c | Power-of-2 check using AND trick |
| parity_check.c | Even/Odd parity for error detection |
| find_missing.c | XOR trick for missing number |

---

## 🔧 Bitwise Operators in C

| Operator | Symbol | Example | Result |
|----------|--------|---------|--------|
| AND | `&` | `0b1010 & 0b1100` | `0b1000` |
| OR | `\|` | `0b1010 \| 0b0101` | `0b1111` |
| XOR | `^` | `0b1010 ^ 0b1100` | `0b0110` |
| NOT | `~` | `~0b1010` | `0b...10101` |
| Left Shift | `<<` | `0b0001 << 3` | `0b1000` |
| Right Shift | `>>` | `0b1000 >> 2` | `0b0010` |

---

## 🚗 Embedded Applications

Every peripheral register uses bit manipulation:

```c
/* GPIO: Set Pin 5 HIGH (OUTPUT) */
GPIOA_ODR |= (1U << 5);    /* Set bit 5 */

/* UART: Enable TX (bit 3) and RX (bit 2) in CR1 */
USART1_CR1 |= (1U << 3) | (1U << 2);

/* ADC: Clear conversion complete flag (bit 1) */
ADC1_SR &= ~(1U << 1);

/* SPI: Read data register bit (RXNE = bit 0) */
if (SPI1_SR & (1U << 0)) { /* data available */ }

/* Timer: Toggle LED using XOR */
GPIOB_ODR ^= (1U << 13);
```

---

## ❓ Common Interview Questions

1. How do you set bit N of a register without affecting other bits?
2. How do you clear bit N of a register without affecting other bits?
3. What is the difference between logical AND (`&&`) and bitwise AND (`&`)?
4. How do you check if a number is odd without using the modulus operator?
5. How do you count the number of set bits in an integer? (Count Set Bits)
6. How do you swap two variables without using a temp variable?
7. What does `~0U` evaluate to? What is its use?
8. How do you rotate bits left by N positions?
9. Write a macro to read, set, clear, and toggle a specific bit.
10. How do you find the missing number in an array from 1 to N using XOR?
11. What is the output of `(1 << 31)` on a 32-bit system? (Overflow/UB discussion)
12. How do you check if a number is a power of 2 using bitwise AND?
13. What is parity? How is it used in UART communication?
14. How do you extract bits [7:4] from a byte?

---

## 📊 Expected Outputs

```
Set   Bit 3 on 0b00000000 → 0b00001000 (0x08)
Clear Bit 3 on 0b11111111 → 0b11110111 (0xF7)
Toggle Bit 3 on 0xFF      → 0b11110111 (0xF7)
Check Bit 3 of 0x08       → Bit is SET
Count Set Bits(0xFF)      → 8
Count Set Bits(0x00)      → 0
Swap Nibbles(0xAB)        → 0xBA
Rotate Left(0x01, 4)      → 0x10
Is 16 Power of 2?         → YES
Is 18 Power of 2?         → NO
Parity of 0b10110001      → ODD parity (3 bits set)
Missing in [1..6]: 4      → 4
```

---

## ⚙️ Compilation Commands

```bash
gcc -Wall -Wextra -std=c99 -o bits bit_manipulation.c && ./bits
```

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — **Highest priority topic** in embedded interviews.

Every single peripheral driver uses bit manipulation. If you don't know how to set/clear/toggle bits using register masks, you **will not** pass the technical interview at Bosch, NXP, STMicroelectronics, or Continental.

This is the difference between an Electronics graduate and an **Embedded Software Engineer**.
