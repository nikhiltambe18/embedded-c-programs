# 15 — Mini Projects

## 📌 Objective
Consolidate all fundamental Embedded C concepts (bit manipulation, structures, pointers, state machines, and peripherals) into production-quality mini-projects. These demonstrate system-level architectural thinking, resource management, and clean modular code formatting.

---

## 📂 Projects list

| Project | File | Key Concepts Demonstrated |
|---------|------|---------------------------|
| **Temperature Monitor & Alarm System** | `temp_monitor.c` | Non-blocking scheduler, ADC sampling, NTC thermistor linearization, state-based alarm alerts |
| **Automotive ECU State Machine** | `ecu_state_machine.c` | Enum-based state transition maps, event handler queues, system-level safety checks |

---

## 🌡️ Temperature Monitor & Alarm System (`temp_monitor.c`)
- **Features**:
  - Non-blocking execution loop (cooperative task scheduler).
  - Multi-channel ADC reads (sensor + battery voltage divider).
  - Software filtering (Moving Average Filter) for noise rejection.
  - Hysteresis-based high-temperature warning (prevents alarm oscillation).
  - Battery under-voltage warning.

---

## 🚗 Automotive ECU State Machine (`ecu_state_machine.c`)
- **Features**:
  - System states: `ECU_STATE_INIT`, `ECU_STATE_STANDBY`, `ECU_STATE_RUN`, `ECU_STATE_CRITICAL`, `ECU_STATE_SHUTDOWN`.
  - State machine transition table driven by event inputs (Ignition, Crash, Under-Voltage, High-Temp).
  - Safety shut-down sequences and error logging.

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — Crucial for senior or specialized embedded roles. Showcasing complete, well-architected mini-projects demonstrates that you can write code that actually runs on target hardware, manages resource constraints, handles sensor noise, and ensures system safety.

---

## ⚙️ Compilation Commands

```bash
# Compile and run the Temperature Monitor project
gcc -Wall -Wextra -std=c99 -o temp_monitor temp_monitor.c -lm && ./temp_monitor

# Compile and run the ECU State Machine project
gcc -Wall -Wextra -std=c99 -o ecu_state ecu_state_machine.c && ./ecu_state
```

---

## 📊 Expected Outputs (Temperature Monitor)

```
=== TEMPERATURE MONITOR & ALARM SYSTEM ===
System Initialized. Normal operation.

[Tick     0 ms] Battery: 12.0V (OK) | Temperature: 24.8°C | Status: NORMAL
[Tick  1000 ms] Battery: 12.0V (OK) | Temperature: 25.2°C | Status: NORMAL

--- Event: Temperature Spike ---
[Tick  2000 ms] Battery: 12.0V (OK) | Temperature: 51.5°C | Status: ALARM! High Temperature Warning!

--- Event: Battery Drop ---
[Tick  3000 ms] Battery:  9.5V (LOW) | Temperature: 50.8°C | Status: ALARM! High Temperature Warning! | WARNING: Battery Low!
```
