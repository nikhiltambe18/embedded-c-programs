/*
 * ===========================================================================
 * File        : pointers_complete.c
 * Description : Complete Pointer reference for Embedded C interviews.
 *               Covers: Basics, Arithmetic, Array Pointers, Double Pointers,
 *               Struct Pointers, Function Pointers, Void Pointers,
 *               Const Pointers, and Pointer Pitfalls.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Concepts    : Direct memory access, pointer arithmetic, callback pattern,
 *               ISR dispatch table, const correctness, volatile keyword
 *
 * Critical Embedded Rule:
 *   ALWAYS initialize pointers. An uninitialized pointer pointing to random
 *   memory and being dereferenced causes undefined behavior — on MCUs this
 *   means HardFault, data corruption, or silent bugs.
 *
 * Time  Complexity: O(1) per pointer operation, O(n) for buffer traversal
 * Space Complexity: O(1) — pointers are just addresses (4 bytes on 32-bit MCU)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>  /* malloc, free — use cautiously in embedded */
#include <stdbool.h>

/* =========================================================================
 * SECTION 1: POINTER BASICS & DEREFERENCING
 * A pointer stores the MEMORY ADDRESS of a variable.
 * The & operator gives the address. The * operator dereferences (reads/writes).
 * ========================================================================= */

void section_pointer_basics(void)
{
    printf("=== SECTION 1: POINTER BASICS ===\n\n");

    int32_t  value   = 42;
    int32_t *ptr     = &value;  /* ptr holds the address of value */

    printf("value     = %d\n",   value);
    printf("&value    = %p\n",   (void *)&value);  /* Address of value */
    printf("ptr       = %p\n",   (void *)ptr);      /* Same address */
    printf("*ptr      = %d\n",   *ptr);             /* Dereference: read value */

    /* Modify value through pointer */
    *ptr = 100;
    printf("After *ptr=100: value = %d\n", value); /* value is now 100 */

    /* Size of a pointer — always 4 bytes on 32-bit MCU regardless of type */
    printf("\nPointer sizes on this platform:\n");
    printf("sizeof(char *)    = %zu bytes\n", sizeof(char *));
    printf("sizeof(int *)     = %zu bytes\n", sizeof(int *));
    printf("sizeof(uint32_t*) = %zu bytes\n", sizeof(uint32_t *));
    printf("sizeof(void *)    = %zu bytes\n", sizeof(void *));

    /* -----------------------------------------------------------------------
     * Embedded Register Access Pattern:
     * Hardware registers are accessed through pointers to specific addresses.
     * The 'volatile' keyword prevents compiler from optimizing away reads/writes.
     *
     * Example (NOT executed, for illustration):
     * #define GPIOA_ODR_ADDR  0x48000014U
     * volatile uint32_t *GPIOA_ODR = (volatile uint32_t *)GPIOA_ODR_ADDR;
     * *GPIOA_ODR |= (1U << 5);  // Set pin 5 HIGH
     * ----------------------------------------------------------------------- */
    printf("\nEmbedded register pointer pattern:\n");
    uint32_t fake_reg = 0x00000000U;
    volatile uint32_t *reg_ptr = &fake_reg;
    *reg_ptr |= (1U << 5);  /* Set bit 5 */
    printf("Register after setting bit 5: 0x%08X\n", fake_reg);
}

/* =========================================================================
 * SECTION 2: POINTER ARITHMETIC
 * Pointer + 1 moves by sizeof(pointed_type) bytes, NOT 1 byte.
 * uint8_t*  ptr++  → moves 1 byte
 * uint16_t* ptr++  → moves 2 bytes
 * uint32_t* ptr++  → moves 4 bytes
 * ========================================================================= */

void section_pointer_arithmetic(void)
{
    printf("\n=== SECTION 2: POINTER ARITHMETIC ===\n\n");

    uint8_t  byte_arr[]  = {0x11, 0x22, 0x33, 0x44};
    uint32_t word_arr[]  = {0x11111111U, 0x22222222U, 0x33333333U};

    uint8_t  *bp = byte_arr;
    uint32_t *wp = word_arr;

    printf("uint8_t  array base: %p\n", (void *)bp);
    printf("uint8_t  ptr+1:      %p (moved %ld bytes)\n",
           (void *)(bp+1), (long)((uint8_t *)(bp+1) - (uint8_t *)bp));

    printf("uint32_t array base: %p\n", (void *)wp);
    printf("uint32_t ptr+1:      %p (moved %ld bytes)\n",
           (void *)(wp+1), (long)((uint8_t *)(wp+1) - (uint8_t *)wp));

    /* Traversing an array using pointer arithmetic */
    printf("\nTraversing byte array with pointer:\n");
    for (uint8_t *p = byte_arr; p < (byte_arr + 4); p++)
    {
        printf("  *%p = 0x%02X\n", (void *)p, *p);
    }

    /* -----------------------------------------------------------------------
     * Embedded Use: Traversing a receive buffer byte by byte
     * In UART or SPI, you often receive a byte array and process each byte.
     * ----------------------------------------------------------------------- */
    printf("\nEmbedded: Processing SPI receive buffer:\n");
    uint8_t spi_rx_buf[] = {0xA5, 0x01, 0xFF, 0x3C, 0x00};
    uint8_t buf_len      = sizeof(spi_rx_buf);

    uint8_t *buf_ptr = spi_rx_buf;
    for (uint8_t i = 0U; i < buf_len; i++, buf_ptr++)
    {
        printf("  Byte[%u] @ %p = 0x%02X\n", i, (void *)buf_ptr, *buf_ptr);
    }
}

/* =========================================================================
 * SECTION 3: ARRAY AND POINTER RELATIONSHIP
 * Array name decays to pointer to first element: arr == &arr[0]
 * arr[i] is equivalent to *(arr + i)
 * ========================================================================= */

void section_array_pointer(void)
{
    printf("\n=== SECTION 3: ARRAY-POINTER EQUIVALENCE ===\n\n");

    int32_t arr[] = {10, 20, 30, 40, 50};

    printf("arr       = %p\n", (void *)arr);
    printf("&arr[0]   = %p\n", (void *)&arr[0]);
    printf("Are equal : %s\n", (arr == &arr[0]) ? "YES" : "NO");

    printf("\narr[2]    = %d\n", arr[2]);
    printf("*(arr+2)  = %d\n", *(arr + 2));  /* Equivalent to arr[2] */
    printf("2[arr]    = %d\n", 2[arr]);       /* Valid in C! a[b] = *(a+b) = *(b+a) = b[a] */

    /* -----------------------------------------------------------------------
     * Function parameter: array decays to pointer
     * void process_buffer(uint8_t *buf, uint16_t len) — buf is a pointer!
     * sizeof(buf) inside the function gives sizeof(pointer), NOT array size!
     * ALWAYS pass the length separately — critical embedded coding pattern.
     * ----------------------------------------------------------------------- */
    printf("\n--- Passing array to function (decays to pointer) ---\n");
    printf("sizeof(arr) in main       = %zu\n", sizeof(arr));
    /* In a function: sizeof(buf) would return 4 or 8 (pointer size), not 20 */
}

/* =========================================================================
 * SECTION 4: POINTER TO POINTER (Double Pointer)
 * A pointer-to-pointer stores the address of another pointer.
 * Used in: dynamic 2D arrays, linked lists, modifying pointer inside function
 * ========================================================================= */

/* Function that modifies a pointer through double pointer */
void allocate_buffer(uint8_t **buf_ptr, uint16_t size)
{
    *buf_ptr = (uint8_t *)malloc(size);
    if (*buf_ptr != NULL)
    {
        printf("Buffer allocated at %p, size=%u bytes\n", (void *)*buf_ptr, size);
    }
}

void section_pointer_to_pointer(void)
{
    printf("\n=== SECTION 4: POINTER TO POINTER ===\n\n");

    int32_t  val    = 42;
    int32_t *ptr    = &val;
    int32_t **pptr  = &ptr;  /* Pointer to pointer */

    printf("val   = %d\n",   val);
    printf("ptr   = %p\n",   (void *)ptr);
    printf("pptr  = %p\n",   (void *)pptr);
    printf("*ptr  = %d\n",   *ptr);
    printf("*pptr = %p\n",   (void *)*pptr);  /* Same as ptr */
    printf("**pptr= %d\n",   **pptr);          /* Same as val */

    /* Modify original value through double pointer */
    **pptr = 999;
    printf("After **pptr=999: val = %d\n", val);

    /* Embedded use: Allocating DMA buffer through double pointer */
    uint8_t *dma_buffer = NULL;
    allocate_buffer(&dma_buffer, 256U);

    if (dma_buffer != NULL)
    {
        dma_buffer[0] = 0xA5;
        dma_buffer[1] = 0x5A;
        printf("DMA buffer[0] = 0x%02X\n", dma_buffer[0]);
        free(dma_buffer); /* Always free in host test — in embedded, avoid heap */
        dma_buffer = NULL; /* Prevent dangling pointer */
    }
}

/* =========================================================================
 * SECTION 5: POINTER TO STRUCTURE
 * In embedded, peripheral handles are struct pointers:
 * typedef struct GPIO_t GPIO_TypeDef;
 * GPIO_TypeDef *GPIOA = (GPIO_TypeDef *)0x48000000;
 * ========================================================================= */

typedef struct {
    uint8_t  id;
    char     name[20];
    uint32_t base_address;
    uint8_t  is_enabled;
} Peripheral_t;

void print_peripheral(const Peripheral_t *periph)
{
    printf("Peripheral ID      : %u\n",   periph->id);
    printf("Peripheral Name    : %s\n",   periph->name);
    printf("Base Address       : 0x%08X\n", periph->base_address);
    printf("Status             : %s\n",   periph->is_enabled ? "ENABLED" : "DISABLED");
}

void enable_peripheral(Peripheral_t *periph)
{
    periph->is_enabled = 1U;  /* Arrow operator on pointer to struct */
    /* Equivalent: (*periph).is_enabled = 1U; */
}

void section_pointer_to_struct(void)
{
    printf("\n=== SECTION 5: POINTER TO STRUCTURE ===\n\n");

    Peripheral_t uart1 = {
        .id           = 1U,
        .name         = "USART1",
        .base_address = 0x40011000U,
        .is_enabled   = 0U
    };

    Peripheral_t *p = &uart1;

    printf("Before enabling:\n");
    print_peripheral(p);

    enable_peripheral(p);

    printf("\nAfter enabling:\n");
    print_peripheral(p);

    /* Array of peripheral pointers — common in embedded driver frameworks */
    Peripheral_t spi1  = {2U, "SPI1",  0x40013000U, 0U};
    Peripheral_t i2c1  = {3U, "I2C1",  0x40005400U, 0U};

    Peripheral_t *peripherals[] = {&uart1, &spi1, &i2c1};
    printf("\nAll peripherals:\n");
    for (uint8_t i = 0U; i < 3U; i++)
    {
        enable_peripheral(peripherals[i]);
        printf("  %s @ 0x%08X — %s\n",
               peripherals[i]->name,
               peripherals[i]->base_address,
               peripherals[i]->is_enabled ? "ON" : "OFF");
    }
}

/* =========================================================================
 * SECTION 6: FUNCTION POINTERS
 * Function pointer stores the address of a function.
 * Critical for: ISR dispatch tables, callback registrations, state machines.
 * ========================================================================= */

/* Define function pointer types for clarity */
typedef void (*callback_fn_t)(uint8_t event_id);
typedef uint8_t (*compare_fn_t)(int32_t a, int32_t b);

/* Sample callback functions */
void uart_rx_callback(uint8_t event_id)
{
    printf("UART RX Event #%u — data received!\n", event_id);
}

void gpio_irq_callback(uint8_t event_id)
{
    printf("GPIO IRQ Event #%u — button pressed!\n", event_id);
}

void timer_overflow_callback(uint8_t event_id)
{
    printf("Timer OVF Event #%u — tick occurred!\n", event_id);
}

/* Comparator functions for sorting */
uint8_t ascending(int32_t a, int32_t b)  { return (a < b); }
uint8_t descending(int32_t a, int32_t b) { return (a > b); }

/* Sort using function pointer — strategy pattern */
void sort_with_comparator(int32_t *arr, uint8_t size, compare_fn_t cmp)
{
    for (uint8_t i = 0U; i < size - 1U; i++)
    {
        for (uint8_t j = 0U; j < size - i - 1U; j++)
        {
            if (!cmp(arr[j], arr[j+1]))
            {
                int32_t tmp = arr[j]; arr[j] = arr[j+1]; arr[j+1] = tmp;
            }
        }
    }
}

void section_function_pointers(void)
{
    printf("\n=== SECTION 6: FUNCTION POINTERS ===\n\n");

    /* Basic function pointer */
    callback_fn_t callback = uart_rx_callback;
    callback(1U);  /* Call through function pointer */

    /* ISR Dispatch Table — used in real RTOS/HAL layers */
    callback_fn_t isr_table[3] = {
        uart_rx_callback,
        gpio_irq_callback,
        timer_overflow_callback
    };

    printf("\nISR Dispatch Table:\n");
    for (uint8_t i = 0U; i < 3U; i++)
    {
        isr_table[i]((uint8_t)(i + 1U));  /* Dispatch each ISR */
    }

    /* Function pointer for sorting strategy */
    printf("\nSort with function pointers:\n");
    int32_t arr[] = {5, 2, 8, 1, 9, 3};
    uint8_t size  = 6U;

    sort_with_comparator(arr, size, ascending);
    printf("Ascending : ");
    for (uint8_t i = 0U; i < size; i++) printf("%d ", arr[i]);

    sort_with_comparator(arr, size, descending);
    printf("\nDescending: ");
    for (uint8_t i = 0U; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
}

/* =========================================================================
 * SECTION 7: VOID POINTER
 * void* is a generic pointer — can point to any type.
 * Cannot be dereferenced directly. Must be cast first.
 * Used in: memcpy(), memset(), generic buffer APIs.
 * ========================================================================= */

/* Custom memcpy using void* — used in embedded bootloaders */
void *my_memcpy(void *dst, const void *src, uint16_t len)
{
    uint8_t       *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;

    while (len--)
    {
        *d++ = *s++;
    }
    return dst;
}

/* Custom memset using void* */
void *my_memset(void *dst, uint8_t val, uint16_t len)
{
    uint8_t *d = (uint8_t *)dst;
    while (len--) { *d++ = val; }
    return dst;
}

void section_void_pointer(void)
{
    printf("\n=== SECTION 7: VOID POINTER ===\n\n");

    uint8_t  src[]  = {1, 2, 3, 4, 5};
    uint8_t  dst[5] = {0};

    void *vsrc = src;
    void *vdst = dst;

    my_memcpy(vdst, vsrc, 5U);
    printf("After my_memcpy: dst = [");
    for (uint8_t i = 0U; i < 5U; i++) printf("%d ", dst[i]);
    printf("]\n");

    my_memset(vdst, 0xFFU, 5U);
    printf("After my_memset: dst = [");
    for (uint8_t i = 0U; i < 5U; i++) printf("0x%02X ", dst[i]);
    printf("]\n");
}

/* =========================================================================
 * SECTION 8: CONST POINTER VARIANTS
 *
 * const int *p      → pointer to const int (can change ptr, not value)
 * int * const p     → const pointer to int (can change value, not ptr)
 * const int * const → const pointer to const int (neither changeable)
 *
 * Embedded use: const for ROM data, const* for read-only register fields
 * ========================================================================= */
void section_const_pointer(void)
{
    printf("\n=== SECTION 8: CONST POINTER VARIANTS ===\n\n");

    int32_t  a = 10, b = 20;

    /* 1. Pointer to const: can move pointer, cannot modify pointed value */
    const int32_t *ptr1 = &a;
    printf("ptr1 = %d (const data, mutable pointer)\n", *ptr1);
    ptr1 = &b;  /* OK — pointer can be moved */
    printf("ptr1 = %d (now points to b)\n", *ptr1);
    /* *ptr1 = 99; */ /* ERROR: cannot modify through const pointer */

    /* 2. Const pointer: cannot move pointer, can modify pointed value */
    int32_t * const ptr2 = &a;
    *ptr2 = 99;  /* OK — value can be modified */
    printf("After *ptr2=99: a = %d\n", a);
    /* ptr2 = &b; */ /* ERROR: cannot reassign const pointer */

    /* 3. Const pointer to const: neither can change */
    const int32_t * const ptr3 = &b;
    printf("ptr3 = %d (fully immutable)\n", *ptr3);

    /* Embedded Example: ROM string tables */
    printf("\n--- Embedded: const for Flash string tables ---\n");
    static const char *const error_messages[] = {
        "OK",
        "UART_TIMEOUT",
        "SPI_BUS_ERROR",
        "I2C_NAK",
        "ADC_OVERFLOW"
    };

    for (uint8_t i = 0U; i < 5U; i++)
    {
        printf("Error[%u]: %s\n", i, error_messages[i]);
    }
}

/* =========================================================================
 * SECTION 9: DANGLING POINTER (HAZARD DEMONSTRATION)
 * A dangling pointer points to memory that has been freed or is out of scope.
 * This is a critical bug in embedded systems — causes unpredictable behavior.
 * ========================================================================= */
void section_dangling_pointer(void)
{
    printf("\n=== SECTION 9: DANGLING POINTER (HAZARDS) ===\n\n");

    /* BAD EXAMPLE 1: Returning pointer to local variable */
    printf("Type 1: Pointer to local variable after function returns\n");
    printf("        Local variables live on stack — invalid after return!\n");
    printf("        Solution: Return value by value OR use static/global\n\n");

    /* BAD EXAMPLE 2: Free and use */
    printf("Type 2: Use-after-free\n");
    uint8_t *buf = (uint8_t *)malloc(10U);
    if (buf != NULL)
    {
        buf[0] = 0xA5;
        printf("Before free: buf[0] = 0x%02X\n", buf[0]);
        free(buf);
        buf = NULL;  /* FIX: Set to NULL immediately after free! */
        /* buf[0] = 0xFF; */ /* Would be use-after-free bug */
        printf("After free : buf set to NULL — safe!\n");
    }

    /* GOOD PRACTICE: Always NULL-check before use */
    if (buf != NULL)
    {
        buf[0] = 0xFF;  /* This won't execute since buf = NULL */
    }
    else
    {
        printf("buf is NULL — access prevented (no crash)\n");
    }

    printf("\nEmbedded Anti-Dangling Rules:\n");
    printf("  1. Always NULL a pointer after free()\n");
    printf("  2. Never return address of local variable from function\n");
    printf("  3. Always NULL-initialize pointers: int *p = NULL;\n");
    printf("  4. Use static/global for persistent data\n");
    printf("  5. Prefer stack-allocated buffers in embedded (no dynamic alloc)\n");
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    section_pointer_basics();
    section_pointer_arithmetic();
    section_array_pointer();
    section_pointer_to_pointer();
    section_pointer_to_struct();
    section_function_pointers();
    section_void_pointer();
    section_const_pointer();
    section_dangling_pointer();

    printf("\n=== All pointer concepts demonstrated successfully ===\n");
    return 0;
}
