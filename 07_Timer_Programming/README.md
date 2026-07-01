# 07 — Timer Programming

## 📌 Objective
Timers are the heartbeat of embedded systems. They allow the MCU to perform precise delays, measure input signals (input capture), generate output wave forms (output compare/PWM), and run periodic tasks (timer interrupts). This section covers fundamental timer programming concepts.

---

## 📚 Concepts Covered

| Program / Section | Concepts |
|------------------|----------|
| software_delay   | CPU blocking loop timing (imprecise) |
| timer_delay      | Hardware-based polling delay (precise) |
| stopwatch_logic  | Millisecond and microsecond elapsed time calculation |
| digital_clock    | Hour, minute, second counter with calendar roll-over |
| timer_overflow   | Register rollover handling, prescaler calculations |

---

## 🔌 Embedded Applications

- **Software Delay** → Debouncing buttons, power-on startup settling delays.
- **Timer Delay** → Precise communication timing (e.g., DHT11 1-wire protocol, bit-banging).
- **Stopwatch Logic** → Measuring execution time of functions for profiling, calculating vehicle speed from wheel encoder pulses.
- **Digital Clock** → Real-Time Clock (RTC) dashboard clocks in instrument clusters.
- **Timer Overflow** → Extends 16-bit timers to 32-bit or 64-bit software counters, scheduler ticks in RTOS.

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — Timers are a core MCU peripheral. Interviewers frequently ask candidates to write logic for a digital clock or a stopwatch, and to explain how to configure prescalers for a specific time period.

Key areas evaluated:
- Understanding of hardware counters, prescalers, auto-reload registers.
- Rollover/overflow handling (e.g., how to handle `millis()` rollover at 49.7 days).
- Clock tree configuration.

---

## ❓ Common Interview Questions

1. What is the difference between a software delay and a hardware timer delay?
2. What is a Timer Prescaler (PSC)? How does it affect resolution and range?
3. How do you calculate the Auto-Reload Value (ARR) for a 1-second interrupt on a 72MHz clock?
4. How do you handle timer overflow/rollover when calculating elapsed time?
5. Why are 32-bit timers preferred over 16-bit timers for long duration measurements?
6. Explain the input capture mode of a timer. What is it used for?
7. What is the watchdog timer, and how does it differ from a general-purpose timer?
8. Explain the difference between up-counting, down-counting, and center-aligned counting modes.

---

## ⚙️ Compilation Commands

```bash
# Compile timer programs
gcc -Wall -Wextra -std=c99 -o timer_prog timer_programming.c -lm && ./timer_prog
```

---

## 📊 Expected Outputs

```
--- Software Delay vs Hardware Timer Delay ---
Starting Software Delay (1000ms)... Done.
Starting Hardware Timer Delay (1000ms)... Done.

--- Stopwatch Logic Demo ---
Stopwatch Started.
Simulating events...
Event 1: 15.340 seconds elapsed.
Event 2: 45.712 seconds elapsed.
Stopwatch Reset.

--- Digital Clock Logic Demo ---
Time: 23:59:58
Time: 23:59:59
Time: 00:00:00 (New Day Rollover!)
Time: 00:00:01

--- Timer Overflow Demo ---
Counter value before overflow: 65530
Counter overflowed! Total overflow count: 1
Elapsed ticks since start: 70000
```
