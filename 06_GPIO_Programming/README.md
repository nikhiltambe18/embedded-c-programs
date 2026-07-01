# 06 — GPIO Programming

## 📌 Objective
Understand General Purpose Input/Output (GPIO) programming — the most fundamental peripheral in any microcontroller. GPIO controls LEDs, reads buttons, drives relay coils, and interfaces with seven-segment displays.

---

## 📚 Concepts Covered

| Program | Description |
|---------|-------------|
| led_blink.c | LED toggle using software delay |
| multiple_leds.c | Multiple LED patterns, shift register |
| push_button.c | Debounce logic, edge detection |
| traffic_light.c | Traffic light state machine |
| seven_segment.c | BCD to 7-segment decoder |
| relay_control.c | Relay driver with protection delay |

---

## 🔌 GPIO Pin Modes

| Mode | Description | Embedded Use |
|------|-------------|-------------|
| Input (floating) | Pin reads external signal | Button (with external pull) |
| Input (pull-up) | Internal pull-up resistor | Button (active LOW) |
| Input (pull-down) | Internal pull-down resistor | Button (active HIGH) |
| Output (push-pull) | Drives HIGH and LOW | LED, relay, logic signals |
| Output (open-drain) | Only pulls LOW | I2C SDA/SCL, wired-OR |
| Alternate Function | Peripheral controls pin | UART TX/RX, SPI, I2C |
| Analog | No digital buffer | ADC input, DAC output |

---

## 🔧 GPIO Register Configuration (Generic ARM Cortex-M)

```c
/* Step 1: Enable GPIO peripheral clock (required before using GPIO) */
RCC->AHB1ENR |= (1U << GPIOA_CLOCK_BIT);

/* Step 2: Set pin mode (2 bits per pin in MODER register) */
/* Clear the 2-bit field first, then set to Output (01) */
GPIOA->MODER &= ~(0x3U << (pin * 2U));
GPIOA->MODER |=  (0x1U << (pin * 2U));

/* Step 3: Set output type (Push-Pull = 0, Open-Drain = 1) */
GPIOA->OTYPER &= ~(1U << pin);  /* Push-Pull */

/* Step 4: Set output speed */
GPIOA->OSPEEDR |= (0x2U << (pin * 2U));  /* High speed */

/* Step 5: Set/Clear pin using BSRR (atomic operation!) */
GPIOA->BSRR = (1U << pin);          /* Set HIGH (bits 0-15) */
GPIOA->BSRR = (1U << (pin + 16U));  /* Set LOW  (bits 16-31) */
```

---

## ❓ Common Interview Questions

1. What is the difference between push-pull and open-drain output?
2. Why do we use pull-up/pull-down resistors with buttons?
3. What is switch debouncing? How do you implement it in software?
4. Why should you use BSRR instead of ODR for atomic GPIO writes?
5. What is the purpose of enabling the clock for a GPIO peripheral?
6. How do you configure a pin as Alternate Function?
7. What is the difference between IDR and ODR in STM32?
8. How do you read a digital input pin?
9. What is a tristate buffer? When is it used?
10. What is GPIO interrupt (EXTI)? How does it work?

---

## ⚙️ Compilation Commands

```bash
gcc -Wall -Wextra -std=c99 -DSIMULATION -o gpio gpio_programming.c && ./gpio
```

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — GPIO is the first peripheral covered in every embedded interview. State machines (traffic light) and debounce logic are classic coding tasks.
