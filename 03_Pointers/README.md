# 03 — Pointers in C

## 📌 Objective
Master pointer concepts — the most powerful and most dangerous feature of C. Pointers are the foundation of embedded systems programming, enabling direct memory access, hardware register control, and efficient data manipulation.

---

## 📚 Concepts Covered

| Program | Pointer Type | Embedded Use Case |
|---------|-------------|-------------------|
| pointer_basics.c | Basic pointer, dereferencing | Register access |
| pointer_arithmetic.c | Pointer math, arrays | Buffer traversal |
| array_pointer.c | Array-pointer equivalence | DMA buffers |
| pointer_to_pointer.c | Double pointer | Config structures |
| pointer_to_struct.c | Struct pointer | Peripheral handles |
| function_pointer.c | Function pointer | Callback/ISR tables |
| void_pointer.c | Generic pointer | Memory copy, memset |
| const_pointer.c | const variants | ROM data access |
| dynamic_memory.c | malloc/free (careful in embedded!) | Heap usage |
| dangling_pointer.c | Dangling pointer hazards | Bug prevention |

---

## 🚗 Embedded Applications

| Pointer Type | Application |
|-------------|-------------|
| Memory-mapped register | `volatile uint32_t *reg = (volatile uint32_t *)0x40000000` |
| Function pointer | ISR vector table, callback registration |
| Void pointer | `memcpy()`, `memset()`, generic buffer API |
| Const pointer | Accessing Flash (ROM) string tables |
| Array pointer | DMA buffer, UART ring buffer |
| Double pointer | Linked list for RTOS task queue |

---

## ❓ Common Interview Questions

1. What is the difference between `const int *p`, `int * const p`, and `const int * const p`?
2. What is a NULL pointer? What happens when you dereference it on ARM Cortex-M?
3. What is a dangling pointer? Give an embedded example.
4. What is a wild pointer? How do you avoid it?
5. How do you pass an array to a function?
6. What is the difference between a pointer and a reference? (C vs C++)
7. How do function pointers work? Write a callback registration example.
8. What is a void pointer? Can you dereference it directly?
9. What is pointer arithmetic? What is `ptr + 1` for a `uint32_t *`?
10. Why should you use `volatile` keyword with hardware register pointers?
11. What is the memory layout of a structure (padding, alignment)?
12. How would you implement `memcpy()` using pointers?
13. What is the difference between stack and heap memory in embedded?
14. Should you use `malloc()` in embedded firmware? Why/why not?

---

## ⚙️ Compilation Command

```bash
gcc -Wall -Wextra -std=c99 -o pointers pointers.c && ./pointers
```

---

## 🎯 Interview Importance

⭐⭐⭐⭐⭐ — Pointers are tested in **EVERY** embedded interview. Function pointers, const correctness, and volatile pointers are especially important.
