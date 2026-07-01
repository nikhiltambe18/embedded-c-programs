# 12 — PWM Programming

## 📌 Objective
Master Pulse Width Modulation (PWM) generation at the register level. Understand timer clock configurations, auto-reload registers (ARR), capture/compare registers (CCR), duty cycle calculation, frequency settings, and practical usage for dimming LEDs, controlling servo motors, and driving DC motors via H-bridges.

---

## 📚 Concepts Covered

| Concept | Description |
|---------|-------------|
| **PWM Mode 1 vs 2** | Timer output behavior comparing counter CNT with register CCR |
| **Baud/Frequency Calculation** | Configuring prescaler PSC and auto-reload ARR for target PWM frequency |
| **Duty Cycle Control** | Modulating pulse width dynamically in software |
| **Servo Control** | Generating 50Hz PWM with precise 1ms–2ms high-pulses for angular position |
| **DC Motor Speed Control** | 20kHz high-frequency PWM for smooth, noise-free H-bridge motor driving |

---

## 🔌 Embedded Applications

- **Motor Control** → Varying DC motor speed via H-bridges (e.g., L298N, DRV8833) in robotics and automotive cooling fans.
- **Lighting/Display** → Dimming LEDs or adjusting display backlight brightness using fast, flicker-free PWM.
- **Actuators** → Positioning standard hobby servo motors (0°–180°).
- **Power Supplies** → Driving MOSFET gates in switch-mode power supplies (SMPS) or DC-DC converters.

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — PWM is essential in automotive body control units and motor control systems. Interviewers often check:
- Ability to calculate timer parameters (PSC, ARR, CCR) given a clock frequency and target PWM specs.
- Understanding of edge-aligned vs center-aligned PWM modes.
- Motor driver basics (H-bridge operation, dead-time insertion to prevent shoot-through).

---

## ❓ Common Interview Questions

1. What is PWM? How does its frequency affect motor driving compared to LED dimming?
2. Given a timer clock of 84MHz, calculate the PSC and ARR values for a 20kHz PWM frequency.
3. How is duty cycle calculated? Write a function to configure duty cycle dynamically.
4. Explain the difference between PWM Mode 1 and PWM Mode 2.
5. Why do we run DC motor PWM at 20kHz or higher? (Hint: Audible frequency range of human hearing).
6. What is the duty cycle range for standard hobby servo motors? How do you map a 0°–180° angle to a pulse width?
7. What is "dead-time" in complementary PWM? Why is it crucial in bridge drivers?
8. Explain the differences between edge-aligned and center-aligned PWM. Which is preferred for motor control and why?

---

## ⚙️ Compilation Commands

```bash
# Compile and run PWM programming demonstration
gcc -Wall -Wextra -std=c99 -o pwm_prog pwm_programming.c && ./pwm_prog
```

---

## 📊 Expected Outputs

```
=== PWM PROGRAMMING DEMONSTRATION ===

--- PWM Initialization ---
PWM initialized:
  Clock    : 72000000 Hz
  Frequency: 1000 Hz
  ARR      : 71999
  Resolution: 0.00%

--- LED Dimming duty levels ---
PWM CH1: duty=  0% → CCR=0/72000
PWM CH1: duty= 10% → CCR=7200/72000
PWM CH1: duty= 25% → CCR=18000/72000
PWM CH1: duty= 50% → CCR=36000/72000
PWM CH1: duty= 75% → CCR=54000/72000
PWM CH1: duty= 90% → CCR=64800/72000
PWM CH1: duty=100% → CCR=72000/72000

--- Servo Motor Control (50Hz PWM) ---
Servo: angle=  0° → pulse=1000µs (CCR=1000)
Servo: angle= 30° → pulse=1166µs (CCR=1166)
Servo: angle= 60° → pulse=1333µs (CCR=1333)
Servo: angle= 90° → pulse=1500µs (CCR=1500)
Servo: angle=120° → pulse=1666µs (CCR=1666)
Servo: angle=150° → pulse=1833µs (CCR=1833)
Servo: angle=180° → pulse=2000µs (CCR=2000)

--- DC Motor Speed Control ---
Speed: STOP     → PWM CH1: duty=  0% → CCR=0/3600
Speed: SLOW     → PWM CH1: duty= 25% → CCR=900/3600
Speed: MEDIUM   → PWM CH1: duty= 50% → CCR=1800/3600
Speed: FAST     → PWM CH1: duty= 75% → CCR=2700/3600
Speed: FULL     → PWM CH1: duty=100% → CCR=3600/3600
```
