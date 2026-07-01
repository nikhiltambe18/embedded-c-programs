# 01 — Basic C Programming

## 📌 Objective
Build a strong foundation in C programming covering essential concepts used in embedded software development. These programs form the backbone of every Embedded C interview.

---

## 📚 Concepts Covered

| Concept | Programs |
|---------|----------|
| Variables & Data Types | hello_world.c, data_types.c |
| Operators | calculator.c |
| Conditional Statements | prime_number.c, armstrong.c |
| Loops | fibonacci.c, factorial.c |
| Functions | lcm_gcd.c |
| Recursion | factorial.c, fibonacci.c |
| Arrays | sorting.c, searching.c, matrix.c |
| Strings | palindrome.c, reverse_string.c |

---

## 🔌 Embedded Applications

- **Hello World** → UART print in embedded startup
- **Calculator** → Sensor data arithmetic processing
- **Prime Check** → Cryptographic operations in secure ECUs
- **Palindrome** → CAN frame ID validation
- **Armstrong** → Checksum verification algorithms
- **Factorial/Fibonacci** → Look-up table generation
- **LCM/GCD** → Timer prescaler calculations
- **Sorting** → Priority queue in RTOS scheduler
- **Searching** → Fault code lookup in DTC tables
- **Matrix** → Sensor fusion, Kalman filter in ADAS

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — These are the **most commonly asked** programs in written tests and coding rounds at Bosch, Aptiv, Continental, NXP, and TI.

Interviewers use these to assess:
- Logic building ability
- Code quality and readability
- Understanding of C data types and overflow behavior
- Edge case handling

---

## ❓ Common Interview Questions

1. What is the difference between `int` and `unsigned int` in embedded systems?
2. Why do we prefer `uint8_t`, `uint16_t` over `int` in embedded C?
3. What happens when you overflow an `unsigned char`?
4. Write a program to check if a number is a power of 2 without loops.
5. What is the difference between `++i` and `i++` in terms of generated assembly?
6. Explain the significance of `size_t` in embedded systems.
7. How do you reverse a string in-place without extra memory?
8. What sorting algorithm is best for embedded systems with limited RAM?
9. Explain binary search and its time complexity.
10. What is matrix transposition used for in embedded systems?

---

## ⚙️ Compilation Commands

```bash
# Compile individual program
gcc -Wall -Wextra -std=c99 -o hello hello_world.c && ./hello

# Compile calculator
gcc -Wall -std=c99 -o calc calculator.c && ./calc

# Compile sorting
gcc -Wall -std=c99 -o sort sorting.c && ./sort
```

---

## 📊 Expected Outputs

```
Hello World       → "Hello, Embedded World!"
Calculator        → Arithmetic results for +, -, *, /
Prime Number      → "17 is a Prime Number"
Palindrome        → "madam is a Palindrome"
Armstrong         → "153 is an Armstrong Number"
Factorial         → "Factorial of 5 = 120"
Fibonacci         → "0 1 1 2 3 5 8 13 21 34"
LCM/GCD           → "GCD(12,18) = 6, LCM(12,18) = 36"
Reverse Number    → "Reverse of 1234 = 4321"
Reverse String    → "Reverse of 'hello' = 'olleh'"
Sorting           → Sorted array in ascending order
Searching         → Index of element found/not found
Matrix            → Matrix addition and multiplication results
```
