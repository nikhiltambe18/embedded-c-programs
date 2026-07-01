# 13 — Interrupts Programming

## 📌 Objective
Master Interrupt Handling, ISR (Interrupt Service Routine) design patterns, NVIC (Nested Vectored Interrupt Controller) configurations, external interrupts (EXTI), and critical sections to prevent data corruption/race conditions in multi-threaded or bare-metal embedded C programming.

---

## 📚 Concepts Covered

| Concept | Description |
|---------|-------------|
| **ISR Design Rules** | Guidelines for keeping ISRs short, avoiding blocking calls, and using `volatile` |
| **SysTick Handler** | Periodic clock ticks for scheduling, task tick, and time tracking |
| **Debounced EXTI** | Hardware external signal interrupt with software timing filters (button press) |
| **UART RX ISR** | High-speed data intake and buffering with circular ring buffers |
| **NVIC Priority** | Configuring preemption priorities and sub-priorities |
| **Critical Section** | Disabling interrupts to protect shared memory registers |

---

## 🔌 Embedded Applications

- **Real-Time Responsiveness** → Handling sudden asynchronous events (e.g., E-Stop crash detection, CAN bus packet arrival) instantly.
- **Power Management** → Waking up microcontrollers from low-power sleep modes via external pins (EXTI).
- **Communication Buffering** → Receiving serial streaming bytes in the background without blocking execution.
- **RTOS Schedulers** → Driving system ticks (SysTick) for time slicing, thread yields, and context switching.

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — Crucial for safety-critical embedded systems (automotive/medical). Common topics include:
- Drawing/describing the interrupt latency sequence.
- Explaining the `volatile` keyword in the context of shared ISR memory.
- Writing code to disable/enable interrupts safely (reentrancy).
- Comparing Polling vs Interrupt-driven design.

---

## ❓ Common Interview Questions

1. Why should you keep ISRs short and fast? What happens if an ISR takes too long?
2. Can we use `printf()`, `malloc()`, or `delay()` inside an ISR? Explain your answer.
3. What is the Nested Vectored Interrupt Controller (NVIC)? How does it handle nested interrupts?
4. What is the difference between Preemption Priority and Sub-priority in ARM Cortex-M?
5. What is interrupt latency? What factors contribute to it, and how can it be minimized?
6. How do you share variables between an ISR and the main loop safely? Explain race conditions and how to protect them using critical sections.
7. Explain what happens during context saving and restoring when an interrupt triggers.
8. What is reentrant code? How do interrupts affect function reentrancy?

---

## ⚙️ Compilation Commands

```bash
# Compile and run Interrupt programming demonstration
gcc -Wall -Wextra -std=c99 -o interrupts_prog interrupts_programming.c && ./interrupts_prog
```

---

## 📊 Expected Outputs

```
=== INTERRUPT PROGRAMMING DEMONSTRATION ===

=== NVIC PRIORITY CONFIGURATION ===
NVIC Priority Configuration:
IRQ Name              IRQ#        Preempt   Sub       
--------              ----        -------   ---       
SysTick               -1          0         0         
TIM2                  28          1         0         
USART1                37          2         0         
EXTI_Button           40          3         0         
DMA1_Ch1              11          0         1         

=== TIMER INTERRUPT (SysTick) ===
Simulating 10 SysTick interrupts (10ms):
  Tick 0 — g_tick_count = 1 ms
  Tick 1 — g_tick_count = 2 ms
  Tick 2 — g_tick_count = 3 ms
  Tick 3 — g_tick_count = 4 ms
  Tick 4 — g_tick_count = 5 ms
  Tick 5 — g_tick_count = 6 ms
  Tick 6 — g_tick_count = 7 ms
  Tick 7 — g_tick_count = 8 ms
  Tick 8 — g_tick_count = 9 ms
  Tick 9 — g_tick_count = 10 ms

--- HAL_Delay Example ---
[Delayed 50 ms, current tick=60]
After HAL_Delay(50): tick = 60

=== EXTERNAL INTERRUPT (Button) ===
Simulating button presses:
After press 1: button_count = 1
After bounce:  button_count = 1 (same — bounced ignored)
After press 2: button_count = 2
Main loop: processing button event (press #2)

=== UART RX INTERRUPT ===
Simulating UART receive: 'HELLO'
Ring buffer count: 5
Reading from buffer: HELLO

=== CRITICAL SECTION ===
Incrementing shared counter safely:
Shared counter = 5

ISR Vector Table:
IRQ    Name             Handler Address       Priority
---    ----             ---------------       --------
0      SysTick          0x55d7f1d41c90        0       
1      USART1           0x55d7f1d41c9a        3       
2      EXTI15_10        0x55d7f1d41ca4        5       
3      TIM2             0x55d7f1d41cae        2       

=== ISR DESIGN RULES ===
1. KEEP ISRs SHORT — only set flags, read data, clear hardware flags
2. USE volatile for ALL ISR-shared variables
3. NEVER use printf(), malloc(), or blocking calls in ISR
4. PROTECT shared resources with critical sections
5. CLEAR interrupt pending flags before processing
6. SET correct NVIC priority — higher priority ISR can preempt lower
7. USE ring buffers for ISR-to-main data transfer
8. AVOID long computations in ISR — use DMA instead
```
