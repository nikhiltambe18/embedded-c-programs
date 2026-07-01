# 04 — Structures and Unions

## 📌 Objective
Master structures, unions, enums, and typedefs — the building blocks of embedded driver frameworks. These are used to model hardware register maps, communication protocol frames, and sensor data.

---

## 📚 Concepts Covered

| Concept | Program | Embedded Use |
|---------|---------|-------------|
| `struct` | student_record.c | Sensor data packet |
| `struct` | employee_record.c | Device config table |
| Nested struct | nested_structures.c | CAN frame with payload |
| Array of struct | array_of_structs.c | Multi-channel ADC buffer |
| `union` | union_example.c | Register bit field access, endian conversion |
| `enum` | enum_example.c | State machine states, error codes |
| `typedef` | typedef_example.c | Clean type definitions in HAL |
| Bit fields | bit_fields.c | Hardware register overlays |

---

## 🚗 Embedded Applications

### Unions for Register Overlay
```c
typedef union {
    uint32_t raw;          /* Access all 32 bits at once */
    struct {
        uint32_t PE   : 1;  /* Parity error */
        uint32_t FE   : 1;  /* Framing error */
        uint32_t NF   : 1;  /* Noise flag */
        uint32_t ORE  : 1;  /* Overrun error */
        uint32_t IDLE : 1;  /* Idle line */
        uint32_t RXNE : 1;  /* RX Not Empty */
        uint32_t TC   : 1;  /* Transmission Complete */
        uint32_t TXE  : 1;  /* TX Empty */
        uint32_t      : 24; /* Reserved */
    } bits;
} UART_SR_t;
```

### Enum for State Machine
```c
typedef enum {
    STATE_IDLE       = 0,
    STATE_INIT       = 1,
    STATE_RUNNING    = 2,
    STATE_ERROR      = 3,
    STATE_SHUTDOWN   = 4
} ECU_State_t;
```

---

## ❓ Common Interview Questions

1. What is the difference between `struct` and `union`?
2. What is structure padding/alignment? How do you control it?
3. What is `__attribute__((packed))`? When to use it in embedded?
4. What is a bit field? Write a bit field for UART status register.
5. What is the sizeof a union?
6. Why is `union` useful for endian conversion?
7. What is the difference between `typedef struct` and just `struct`?
8. How do you use `enum` for a state machine?
9. What is the size of an empty struct?
10. How do you pass a structure to a function by value vs by pointer?

---

## ⚙️ Compilation Commands

```bash
gcc -Wall -std=c99 -o structs structures_unions.c && ./structs
```

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — Bit fields and union-for-register-access are **frequently tested** at NXP, STM, Renesas, and Bosch.
