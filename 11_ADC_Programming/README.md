# 11 — ADC Programming

## 📌 Objective
Master Analog-to-Digital Converter (ADC) peripheral programming. Understand successive approximation, sampling time, resolution, voltage reference calculation, and software-triggered polling mode for reading analog sensors (potentiometers, NTC thermistors, battery dividers).

---

## 📚 Concepts Covered

| Concept | Description |
|---------|-------------|
| **ADC Initialization** | Setting up resolution, sequence length, and sampling times |
| **Voltage Conversion** | Translating raw 12-bit ADC values (0-4095) to millivolts |
| **LM35 Temperature** | Linear temperature measurement from sensor voltage |
| **NTC Thermistor** | Steinhart-Hart/Beta equation calculations for non-linear resistance |
| **Battery Monitoring** | Scaling voltages using external voltage dividers |

---

## 🔌 Embedded Applications

- **Sensor Integration** → Reading analog sensors like potentiometers, light-dependent resistors (LDR), and gas sensors.
- **Power Electronics** → Monitoring battery state-of-charge, solar panel voltages, and supply rails.
- **Thermal Management** → Measuring system/ambient temperatures using NTC thermistors or internal MCU sensors to trigger cooling fans.
- **Audio Processing** → Sampling audio inputs from analog microphones for DSP processing.

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — Crucial for roles interfacing with hardware sensors. Standard questions focus on:
- ADC conversion speed vs resolution trade-offs.
- Steinhart-Hart equation or NTC temperature conversion math.
- ADC architectures (SAR vs Sigma-Delta vs Flash).
- Signal conditioning (why we use voltage dividers or operational amplifiers before an ADC input).

---

## ❓ Common Interview Questions

1. Explain Successive Approximation Register (SAR) ADC architecture. How does it work?
2. What is the Shannon-Nyquist theorem? Why is an anti-aliasing filter used?
3. Calculate the voltage resolution of a 10-bit ADC with Vref = 5V vs a 12-bit ADC with Vref = 3.3V.
4. Why is NTC resistance non-linear? How do you linearize or convert its output to temperature in resource-constrained MCUs (e.g., lookup table vs Beta equation)?
5. Explain sampling time and conversion time. Why do high-impedance analog sources require longer sampling times?
6. What is a voltage divider? Why can't we connect a 12V battery directly to an MCU input pin?
7. Explain Scan Mode, Continuous Conversion, and DMA integration in ADCs.
8. What is the purpose of a decoupling capacitor on the Vref pin?

---

## ⚙️ Compilation Commands

```bash
# Compile and run ADC programming demonstration
gcc -Wall -Wextra -std=c99 -o adc_prog adc_programming.c -lm && ./adc_prog
```

---

## 📊 Expected Outputs

```
=== ADC PROGRAMMING DEMONSTRATION ===

--- ADC Initialization ---
ADC initialized: channel=0, resolution=12-bit, right-aligned

--- Raw ADC to Voltage Conversion ---
ADC Raw   Voltage(mV)  Voltage(V)  
0         0            0.0000V     
512       412          0.4120V     
1024      825          0.8250V     
2048      1650         1.6500V     
3072      2475         2.4750V     
4095      3300         3.3000V     

--- LM35 Temperature Sensor ---
ADC       Temp(°C) Got  Temp(°C) Exp
61        4.9           15.0        
124       10.0          30.0        
248       20.0          60.0        
372       30.0          90.0        
620       50.0          150.0       

--- Battery Voltage (12V through 10:1 divider) ---
ADC=930 → Battery ≈ 8.3V (expected 7.5V)
ADC=1116 → Battery ≈ 9.9V (expected 9.0V)
ADC=1302 → Battery ≈ 11.6V (expected 10.5V)
```
