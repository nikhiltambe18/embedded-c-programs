# 05 — Embedded C Basics

## 📌 Objective
Master the Embedded C keywords and constructs that distinguish embedded firmware from general-purpose C. These are tested in every Bosch, Continental, NXP, and STMicroelectronics technical interview.

---

## 📚 Concepts Covered

| Keyword/Concept | File | Critical Use |
|----------------|------|-------------|
| `volatile` | volatile_keyword.c | Hardware register access, ISR shared vars |
| `const` | const_keyword.c | ROM data, read-only config |
| `static` | static_keyword.c | Persistent local vars, file-scope limitation |
| `extern` | extern_keyword.c | Cross-file variable sharing |
| `register` | register_keyword.c | Compiler hint (mostly historical) |
| `inline` | inline_functions.c | Zero-overhead function calls |
| Macros | macros.c | Constants, function-like macros |
| Conditional compilation | conditional_compilation.c | Platform-specific code, debug builds |
| Memory-mapped registers | memory_mapped.c | Peripheral register access |
| Infinite Loop | infinite_loop.c | Embedded superloop architecture |
| Delay Functions | delay_functions.c | Software timing |

---

## 🔑 The MOST Critical Keywords

### `volatile`
```c
/* WITHOUT volatile — compiler may optimize away the read! */
uint32_t *reg = (uint32_t *)0x40020014;
while (*reg == 0) { } /* Compiler might remove this loop! */

/* WITH volatile — compiler MUST read register every time */
volatile uint32_t *reg = (volatile uint32_t *)0x40020014;
while (*reg == 0) { } /* Always reads from hardware */
```

### `static` in Embedded
```c
/* Static local: value persists between function calls */
void count_interrupts(void) {
    static uint32_t count = 0;  /* Lives in BSS/data section, not stack */
    count++;
    printf("Interrupt count: %u\n", count);
}

/* Static global: file scope only — prevent linker symbol clash */
static uint32_t module_state = 0;  /* Only visible in this .c file */
```

---

## ❓ Common Interview Questions

1. What is the `volatile` keyword? Why is it essential in embedded C?
2. What happens if you don't use `volatile` for an ISR-shared variable?
3. What is the difference between `#define` and `const` for constants?
4. What is the difference between `static` local and `static` global?
5. What is the purpose of `extern`?
6. What is an `inline` function? When is it preferred over a macro?
7. What is the difference between a macro and a function?
8. What are the dangers of macros? Give an example of a side effect.
9. What is `#ifdef` used for in embedded systems?
10. Explain the C memory layout: stack, heap, BSS, data, text sections.
11. What is memory-mapped I/O?
12. Why is `int main(void)` preferred over `int main()` in embedded C?
13. What is a superloop (bare-metal architecture)?
14. How do you implement a software delay without using library functions?

---

## 🧠 Memory Layout of an Embedded Program

```
HIGH ADDRESS
┌──────────────────┐
│     STACK        │ ← local variables, function call frames
│  (grows DOWN)    │
├──────────────────┤
│       │          │
│       ▼          │
│       ▲          │
│       │          │
├──────────────────┤
│     HEAP         │ ← malloc/free (AVOID in embedded)
├──────────────────┤
│     BSS          │ ← uninitialized global/static variables (zeroed)
├──────────────────┤
│     DATA         │ ← initialized global/static variables
├──────────────────┤
│     TEXT         │ ← program code (Flash/ROM)
└──────────────────┘
LOW ADDRESS
```

---

## ⚙️ Compilation Commands

```bash
# Basic compilation
gcc -Wall -Wextra -std=c99 -o embedded_basics embedded_c_basics.c && ./embedded_basics

# With size optimization (typical for MCU)
gcc -Wall -Os -std=c99 -o embedded_basics embedded_c_basics.c

# Define target platform
gcc -DSTM32F4 -Wall -std=c99 -o embedded_basics embedded_c_basics.c
```

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — `volatile`, `static`, macros, and memory layout are **guaranteed** to be asked in every embedded interview.
