/*
 * ===========================================================================
 * File        : bit_manipulation.c
 * Description : Complete Bit Manipulation reference for Embedded C interviews.
 *               Covers Set, Clear, Toggle, Check, Count, Rotate, Mask, Parity,
 *               and XOR tricks — all fundamental to register-level embedded programming.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Concepts    : Bitwise operators (&, |, ^, ~, <<, >>), masks, shifts,
 *               Brian Kernighan's algorithm, XOR properties
 *
 * Critical Embedded Rule:
 *   NEVER use plain read-modify-write without masking!
 *   Wrong : REG = value;           (destroys all other bits)
 *   Correct: REG |= (1U << bit);   (only sets the target bit)
 *
 * Time  Complexity: O(1) for single-bit ops, O(n) for count/parity
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* =========================================================================
 * BIT MANIPULATION MACROS
 * These are the exact macros used in production embedded firmware.
 * Copy these into your MCU header files!
 * ========================================================================= */

/** Set bit n in register x: x |= (1 << n) */
#define BIT_SET(x, n)         ((x) |=  (1U << (n)))

/** Clear bit n in register x: x &= ~(1 << n) */
#define BIT_CLEAR(x, n)       ((x) &= ~(1U << (n)))

/** Toggle bit n in register x: x ^= (1 << n) */
#define BIT_TOGGLE(x, n)      ((x) ^=  (1U << (n)))

/** Check if bit n is set in x: returns non-zero if set */
#define BIT_IS_SET(x, n)      ((x) &   (1U << (n)))

/** Check if bit n is cleared in x: returns non-zero if cleared */
#define BIT_IS_CLEAR(x, n)    (!((x) & (1U << (n))))

/** Read bit n value (returns 0 or 1) */
#define BIT_READ(x, n)        (((x) >> (n)) & 1U)

/** Create a bitmask for bits [high:low] */
#define BIT_MASK(high, low)   (((1U << ((high) - (low) + 1U)) - 1U) << (low))

/** Extract bits [high:low] from value */
#define EXTRACT_BITS(x, high, low) (((x) >> (low)) & ((1U << ((high)-(low)+1U)) - 1U))

/* =========================================================================
 * UTILITY: Print binary representation of an integer
 * ========================================================================= */
void print_binary(uint32_t value, uint8_t bits)
{
    printf("0b");
    for (int8_t i = (int8_t)(bits - 1); i >= 0; i--)
    {
        printf("%u", (value >> i) & 1U);
        if ((i > 0) && (i % 4 == 0)) printf("_"); /* Group by nibble */
    }
    printf(" (0x%0*X)", bits / 4, value);
}

/* =========================================================================
 * SECTION 1: SET / CLEAR / TOGGLE / CHECK BIT
 * ========================================================================= */

void demo_set_clear_toggle_check(void)
{
    printf("=== SET / CLEAR / TOGGLE / CHECK BIT ===\n\n");

    uint8_t reg = 0x00U; /* Simulated MCU register — all bits cleared */

    printf("Initial register value:\n  ");
    print_binary(reg, 8);
    printf("\n\n");

    /* SET BIT */
    BIT_SET(reg, 3);  /* Set bit 3 → 0b00001000 */
    printf("After SET  bit 3:  "); print_binary(reg, 8); printf("\n");

    BIT_SET(reg, 7);  /* Set bit 7 → 0b10001000 */
    printf("After SET  bit 7:  "); print_binary(reg, 8); printf("\n");

    /* CLEAR BIT */
    BIT_CLEAR(reg, 3); /* Clear bit 3 → 0b10000000 */
    printf("After CLR  bit 3:  "); print_binary(reg, 8); printf("\n");

    /* TOGGLE BIT */
    BIT_TOGGLE(reg, 0); /* Toggle bit 0 → 0b10000001 */
    printf("After TGL  bit 0:  "); print_binary(reg, 8); printf("\n");
    BIT_TOGGLE(reg, 0); /* Toggle bit 0 again → 0b10000000 */
    printf("After TGL  bit 0:  "); print_binary(reg, 8); printf("\n");

    /* CHECK BIT */
    printf("\nBit 7 status: %s\n", BIT_IS_SET(reg, 7) ? "SET" : "CLEARED");
    printf("Bit 0 status: %s\n", BIT_IS_SET(reg, 0) ? "SET" : "CLEARED");
    printf("Bit 7 value : %u\n", BIT_READ(reg, 7));

    /* Embedded example: Configure GPIO Port */
    printf("\n--- Embedded Example: GPIO Register Configuration ---\n");
    uint32_t GPIO_DDR = 0x00000000U; /* Data Direction Register */

    /* Configure pins 0, 3, 5 as OUTPUT (set bits) */
    BIT_SET(GPIO_DDR, 0);
    BIT_SET(GPIO_DDR, 3);
    BIT_SET(GPIO_DDR, 5);
    printf("GPIO DDR (pins 0,3,5 as OUTPUT): "); print_binary(GPIO_DDR, 8); printf("\n");

    /* Toggle LED on pin 5 */
    uint32_t GPIO_ODR = 0x00000000U;
    BIT_TOGGLE(GPIO_ODR, 5);
    printf("GPIO ODR after LED toggle: "); print_binary(GPIO_ODR, 8); printf("\n");
}

/* =========================================================================
 * SECTION 2: COUNT SET BITS (Hamming Weight / Popcount)
 * ========================================================================= */

/* Method 1: Simple loop — O(n) where n = total bits */
uint8_t count_set_bits_simple(uint32_t n)
{
    uint8_t count = 0U;
    while (n != 0U)
    {
        count += (uint8_t)(n & 1U);  /* Check LSB */
        n >>= 1;                      /* Shift right */
    }
    return count;
}

/* Method 2: Brian Kernighan's Algorithm — O(k) where k = set bits
 * Key insight: n & (n-1) always clears the LOWEST set bit of n.
 * Example: n=12=0b1100, n-1=11=0b1011, n&(n-1)=0b1000 (cleared bit 2)
 * This is FASTER than method 1 — only iterates as many times as set bits.
 */
uint8_t count_set_bits_kernighan(uint32_t n)
{
    uint8_t count = 0U;
    while (n != 0U)
    {
        n = n & (n - 1U);  /* Clear lowest set bit */
        count++;
    }
    return count;
}

/* Method 3: Using GCC built-in (fastest — compiles to single POPCOUNT instruction)
 * Use this in production embedded code for performance-critical paths.
 * uint8_t count_set_bits_builtin(uint32_t n) { return (uint8_t)__builtin_popcount(n); }
 */

void demo_count_set_bits(void)
{
    printf("\n=== COUNT SET BITS ===\n\n");

    uint32_t values[] = {0U, 1U, 0xFFU, 0xFFFFFFFFU, 0xA5U, 0b10110110U};

    printf("%-12s  %-8s  %-8s  %-8s\n", "Value", "Binary8", "Simple", "Kernighan");
    for (uint8_t i = 0; i < 6; i++)
    {
        printf("0x%-10X  ", values[i]);
        print_binary(values[i] & 0xFF, 8);
        printf("  %-8u  %-8u\n",
               count_set_bits_simple(values[i]),
               count_set_bits_kernighan(values[i]));
    }

    /* Embedded Application: Check register status bits */
    printf("\n--- Embedded Example: Count errors in status register ---\n");
    uint8_t uart_status = 0b00101001U; /* Error flags in UART status register */
    printf("UART Status Register: "); print_binary(uart_status, 8); printf("\n");
    printf("Number of error flags set: %u\n", count_set_bits_kernighan(uart_status));
}

/* =========================================================================
 * SECTION 3: SWAP NIBBLES
 * A nibble = 4 bits. Byte = 2 nibbles: upper [7:4] and lower [3:0]
 * Swapping nibbles: 0xAB → 0xBA
 * ========================================================================= */

uint8_t swap_nibbles(uint8_t byte)
{
    return (uint8_t)(((byte & 0x0FU) << 4U) |  /* Move lower nibble to upper */
                     ((byte & 0xF0U) >> 4U));   /* Move upper nibble to lower */
}

/* =========================================================================
 * SECTION 4: EXTRACT BITS
 * ========================================================================= */

void demo_extract_bits(void)
{
    printf("\n=== EXTRACT BITS ===\n\n");

    uint32_t reg = 0x3A5CU; /* Sample register value */
    printf("Register value: "); print_binary(reg, 16); printf("\n");

    /* Extract bits [11:8] — common for ADC channel select, etc. */
    uint8_t bits_11_8 = (uint8_t)EXTRACT_BITS(reg, 11, 8);
    printf("Bits [11:8]: 0x%X\n", bits_11_8);

    /* Extract bits [7:4] — lower byte upper nibble */
    uint8_t bits_7_4  = (uint8_t)EXTRACT_BITS(reg, 7, 4);
    printf("Bits [7:4]:  0x%X\n", bits_7_4);

    /* Create mask for bits [11:8] */
    uint32_t mask = BIT_MASK(11, 8);
    printf("Mask [11:8]: "); print_binary(mask, 16); printf("\n");

    /* Embedded: Reading ADC result from register with multiple fields */
    printf("\n--- Embedded: UART Baud Rate Register Extraction ---\n");
    uint16_t brr = 0x0683U; /* STM32 USART_BRR for 9600 baud @ 16MHz */
    uint8_t  mantissa = (uint8_t)EXTRACT_BITS(brr, 15, 4);  /* DIV_Mantissa */
    uint8_t  fraction = (uint8_t)EXTRACT_BITS(brr, 3, 0);   /* DIV_Fraction */
    printf("BRR = 0x%04X | Mantissa = %u | Fraction = %u\n",
           brr, mantissa, fraction);
}

/* =========================================================================
 * SECTION 5: ROTATE BITS (Left and Right Circular Shift)
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Rotate Left: Bits shifted out from MSB wrap to LSB
 * Example: 0b10110001 rotated left 2 → 0b11000110
 * Used in: CRC calculation, encryption, hash algorithms in embedded
 * ------------------------------------------------------------------------- */
uint8_t rotate_left(uint8_t value, uint8_t n)
{
    n = n % 8U;  /* Clamp rotation to 0-7 */
    if (n == 0U) return value;
    return (uint8_t)((value << n) | (value >> (8U - n)));
}

/* -------------------------------------------------------------------------
 * Rotate Right: Bits shifted out from LSB wrap to MSB
 * ------------------------------------------------------------------------- */
uint8_t rotate_right(uint8_t value, uint8_t n)
{
    n = n % 8U;
    if (n == 0U) return value;
    return (uint8_t)((value >> n) | (value << (8U - n)));
}

/* =========================================================================
 * SECTION 6: POWER OF TWO CHECK
 * Trick: A power of 2 has exactly ONE bit set. n & (n-1) clears it.
 * If result is 0, then n is a power of 2.
 * Example: 8 = 0b1000, 7 = 0b0111, 8 & 7 = 0 → power of 2
 *          6 = 0b0110, 5 = 0b0101, 6 & 5 = 4 → not power of 2
 * ========================================================================= */
bool is_power_of_two(uint32_t n)
{
    if (n == 0U) return false; /* 0 is not a power of 2 */
    return ((n & (n - 1U)) == 0U);
}

/* =========================================================================
 * SECTION 7: ODD / EVEN USING BITWISE (no modulus)
 * If LSB (bit 0) is 1 → odd number
 * If LSB (bit 0) is 0 → even number
 * This is more efficient than using % 2 on many architectures.
 * ========================================================================= */
bool is_odd(int32_t n)
{
    return ((n & 1) == 1);
}

/* =========================================================================
 * SECTION 8: FIND MISSING NUMBER (XOR trick)
 * Given array [1..N] with one number missing, find it.
 * XOR property: a ^ a = 0, a ^ 0 = a
 * XOR all numbers 1..N with all array elements → missing number remains
 * ========================================================================= */
uint32_t find_missing_number(const uint32_t *arr, uint8_t size)
{
    uint32_t xor_full  = 0U;  /* XOR of 1..N */
    uint32_t xor_array = 0U;  /* XOR of array elements */

    uint8_t n = size + 1U;    /* Array should have n-1 elements from 1..n */

    for (uint8_t i = 1U; i <= n; i++)
    {
        xor_full ^= i;
    }
    for (uint8_t i = 0U; i < size; i++)
    {
        xor_array ^= arr[i];
    }

    return xor_full ^ xor_array;  /* Missing number */
}

/* =========================================================================
 * SECTION 9: PARITY CHECK
 * Parity is used in UART communication for single-bit error detection.
 * Even parity: total set bits (including parity bit) = even
 * Odd  parity: total set bits (including parity bit) = odd
 * ========================================================================= */
typedef enum { EVEN_PARITY = 0, ODD_PARITY = 1 } parity_t;

parity_t compute_parity(uint8_t data)
{
    uint8_t count = count_set_bits_kernighan(data);
    return ((count % 2U) == 0U) ? EVEN_PARITY : ODD_PARITY;
}

/* XOR method — faster parity calculation */
bool parity_xor(uint8_t data)
{
    data ^= data >> 4U;
    data ^= data >> 2U;
    data ^= data >> 1U;
    return (data & 1U);  /* Returns 1 for odd parity, 0 for even */
}

/* =========================================================================
 * MAIN — Demonstration of all bit manipulation techniques
 * ========================================================================= */
int main(void)
{
    /* 1. Set/Clear/Toggle/Check */
    demo_set_clear_toggle_check();

    /* 2. Count Set Bits */
    demo_count_set_bits();

    /* 3. Swap Nibbles */
    printf("\n=== SWAP NIBBLES ===\n\n");
    uint8_t nibble_tests[] = {0xABU, 0x12U, 0xF0U, 0x0FU};
    for (uint8_t i = 0U; i < 4U; i++)
    {
        printf("swap_nibbles(0x%02X) = 0x%02X\n",
               nibble_tests[i], swap_nibbles(nibble_tests[i]));
    }

    /* 4. Extract Bits */
    demo_extract_bits();

    /* 5. Rotate Bits */
    printf("\n=== ROTATE BITS ===\n\n");
    uint8_t val = 0b10110001U;
    printf("Original:     "); print_binary(val, 8); printf("\n");
    printf("Rotate Left 2:  "); print_binary(rotate_left(val, 2U), 8); printf("\n");
    printf("Rotate Right 3: "); print_binary(rotate_right(val, 3U), 8); printf("\n");

    /* 6. Power of Two */
    printf("\n=== POWER OF TWO CHECK ===\n\n");
    uint32_t pow2_tests[] = {0U, 1U, 2U, 3U, 8U, 16U, 17U, 64U, 100U, 1024U};
    for (uint8_t i = 0U; i < 10U; i++)
    {
        printf("%-5u is %s power of 2\n",
               pow2_tests[i], is_power_of_two(pow2_tests[i]) ? "a" : "NOT a");
    }

    /* 7. Odd/Even */
    printf("\n=== ODD / EVEN USING BITWISE ===\n\n");
    for (int32_t n = 0; n <= 7; n++)
    {
        printf("%d is %s\n", n, is_odd(n) ? "ODD" : "EVEN");
    }

    /* 8. Find Missing Number */
    printf("\n=== FIND MISSING NUMBER (XOR) ===\n\n");
    uint32_t arr1[] = {1U, 2U, 4U, 5U, 6U};   /* Missing: 3 */
    uint32_t arr2[] = {2U, 3U, 4U, 5U, 6U};   /* Missing: 1 */
    printf("Array [1,2,4,5,6] — Missing: %u\n",
           find_missing_number(arr1, 5U));
    printf("Array [2,3,4,5,6] — Missing: %u\n",
           find_missing_number(arr2, 5U));

    /* 9. Parity Check */
    printf("\n=== PARITY CHECK (UART Error Detection) ===\n\n");
    uint8_t uart_data = 0b10110001U;
    printf("Data byte: "); print_binary(uart_data, 8); printf("\n");
    printf("Parity     : %s\n", compute_parity(uart_data) == ODD_PARITY ? "ODD" : "EVEN");
    printf("XOR Parity : %u (1=odd, 0=even)\n", parity_xor(uart_data));

    /* Embedded example: Checking UART configuration */
    printf("\n--- UART Parity Example ---\n");
    printf("UART configured with ODD parity.\n");
    for (uint8_t data = 0x41U; data <= 0x45U; data++)  /* 'A' to 'E' */
    {
        bool parity_bit = !parity_xor(data);  /* Add 1 to make total ODD */
        printf("'%c'=0x%02X → parity_bit=%u → total bits=%u (odd check)\n",
               data, data, parity_bit,
               count_set_bits_kernighan(data) + parity_bit);
    }

    return 0;
}
