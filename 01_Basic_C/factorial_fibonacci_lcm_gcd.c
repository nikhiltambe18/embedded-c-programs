/*
 * ===========================================================================
 * File        : factorial_fibonacci.c
 * Description : Factorial and Fibonacci — two foundational algorithms taught
 *               in every CS/ECE curriculum and frequently asked in embedded
 *               software interviews. Both iterative AND recursive versions shown.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Concepts    : Recursion, iteration, stack overflow risk, look-up tables,
 *               memoization for embedded optimization
 *
 * Embedded Note:
 *   Recursion in embedded systems is RISKY — each recursive call consumes
 *   stack space. On MCUs with 2–8 KB of stack, deep recursion causes
 *   stack overflow (HardFault on ARM). Always prefer iterative solutions.
 *   For frequently used values, use look-up tables (ROM-stored arrays).
 *
 * Algorithm   :
 *   Factorial Iterative: f(n) = 1*2*3*...*n → O(n)
 *   Factorial Recursive: f(n) = n * f(n-1), f(0) = 1 → O(n) stack depth
 *   Fibonacci Iterative: F(n) = F(n-1) + F(n-2) → O(n) time, O(1) space
 *   Fibonacci Recursive: Exponential O(2^n) — AVOID in embedded!
 *
 * Time  Complexity: Iterative O(n), Recursive O(n) factorial / O(2^n) fib
 * Space Complexity: Iterative O(1), Recursive O(n) call stack
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* =========================================================================
 * SECTION 1: FACTORIAL
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: factorial_iterative
 * Description: Computes n! using a loop — PREFERRED in embedded systems.
 *              Uses uint64_t to handle up to 20! without overflow.
 * Parameters : n - non-negative integer
 * Returns    : n! as uint64_t
 *
 * Overflow Boundary:
 *   uint32_t max: 12! = 479001600 (fits), 13! = 6227020800 (OVERFLOW!)
 *   uint64_t max: 20! = 2432902008176640000 (fits), 21! overflows
 * ------------------------------------------------------------------------- */
uint64_t factorial_iterative(uint8_t n)
{
    if (n == 0U || n == 1U)
    {
        return 1ULL;
    }

    uint64_t result = 1ULL;
    for (uint8_t i = 2U; i <= n; i++)
    {
        result *= (uint64_t)i;
    }
    return result;
}

/* -------------------------------------------------------------------------
 * Function: factorial_recursive
 * Description: Computes n! using recursion.
 *              WARNING: Each call adds a stack frame (~16-32 bytes on ARM).
 *              Avoid for n > 10 on MCUs with limited stack.
 * ------------------------------------------------------------------------- */
uint64_t factorial_recursive(uint8_t n)
{
    /* Base case: 0! = 1! = 1 */
    if (n <= 1U)
    {
        return 1ULL;
    }
    /* Recursive case: n! = n * (n-1)! */
    return (uint64_t)n * factorial_recursive(n - 1U);
}

/* -------------------------------------------------------------------------
 * Lookup table: Factorial of 0–12 stored in ROM (const array).
 * In embedded C, 'const' arrays are placed in Flash (ROM), saving RAM.
 * PREFERRED for real-time systems where computation time must be minimal.
 * ------------------------------------------------------------------------- */
static const uint32_t FACTORIAL_LUT[13] = {
    1U,          /* 0!  = 1          */
    1U,          /* 1!  = 1          */
    2U,          /* 2!  = 2          */
    6U,          /* 3!  = 6          */
    24U,         /* 4!  = 24         */
    120U,        /* 5!  = 120        */
    720U,        /* 6!  = 720        */
    5040U,       /* 7!  = 5040       */
    40320U,      /* 8!  = 40320      */
    362880U,     /* 9!  = 362880     */
    3628800U,    /* 10! = 3628800    */
    39916800U,   /* 11! = 39916800   */
    479001600U   /* 12! = 479001600  */
};

/* =========================================================================
 * SECTION 2: FIBONACCI
 * F(0)=0, F(1)=1, F(n) = F(n-1) + F(n-2)
 * 0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, ...
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: fibonacci_iterative
 * Description: Computes Fibonacci series up to n terms — PREFERRED method.
 *              Time O(n), Space O(1) — excellent for embedded.
 * Parameters : n - number of terms
 *              arr - output array (must be pre-allocated by caller)
 * ------------------------------------------------------------------------- */
void fibonacci_iterative(uint8_t n, uint32_t *arr)
{
    if (n == 0U || arr == NULL) return;

    arr[0] = 0U;  /* F(0) */
    if (n == 1U) return;

    arr[1] = 1U;  /* F(1) */

    for (uint8_t i = 2U; i < n; i++)
    {
        arr[i] = arr[i-1] + arr[i-2];  /* F(n) = F(n-1) + F(n-2) */
    }
}

/* -------------------------------------------------------------------------
 * Function: fibonacci_recursive
 * Description: Recursive Fibonacci — O(2^n) time, O(n) stack depth.
 *              NEVER use this in embedded systems for large n!
 *              Shown here for academic/interview understanding only.
 * ------------------------------------------------------------------------- */
uint32_t fibonacci_recursive(uint8_t n)
{
    if (n == 0U) return 0U;   /* Base case */
    if (n == 1U) return 1U;   /* Base case */
    return fibonacci_recursive(n-1U) + fibonacci_recursive(n-2U);
}

/* -------------------------------------------------------------------------
 * Function: fibonacci_nth
 * Description: Returns only the Nth Fibonacci term — O(n) time, O(1) space.
 *              Most efficient for embedded — no array needed.
 * ------------------------------------------------------------------------- */
uint32_t fibonacci_nth(uint8_t n)
{
    if (n == 0U) return 0U;
    if (n == 1U) return 1U;

    uint32_t prev2 = 0U;  /* F(n-2) */
    uint32_t prev1 = 1U;  /* F(n-1) */
    uint32_t curr  = 0U;  /* F(n)   */

    for (uint8_t i = 2U; i <= n; i++)
    {
        curr  = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return curr;
}

/* =========================================================================
 * SECTION 3: LCM and GCD
 * LCM = Least Common Multiple (used in timer prescaler calculations)
 * GCD = Greatest Common Divisor (Euclidean algorithm)
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: gcd
 * Description: Euclidean algorithm — O(log(min(a,b)))
 *              Used in embedded: timer period calculation, fraction reduction
 * ------------------------------------------------------------------------- */
uint32_t gcd(uint32_t a, uint32_t b)
{
    while (b != 0U)
    {
        uint32_t temp = b;
        b = a % b;
        a = temp;
    }
    return a;  /* When b=0, a contains the GCD */
}

/* -------------------------------------------------------------------------
 * Function: lcm
 * Description: LCM using GCD identity: LCM(a,b) = (a * b) / GCD(a,b)
 *              Divide first to avoid overflow: LCM = a / GCD(a,b) * b
 * ------------------------------------------------------------------------- */
uint32_t lcm(uint32_t a, uint32_t b)
{
    if (a == 0U || b == 0U) return 0U;
    return (a / gcd(a, b)) * b;  /* Divide first to prevent overflow */
}

int main(void)
{
    /* --- Factorial Demonstration --- */
    printf("=== FACTORIAL ===\n");
    printf("%-5s  %-20s  %-20s  %-15s\n",
           "n", "Iterative", "Recursive", "LUT");

    for (uint8_t n = 0U; n <= 12U; n++)
    {
        uint64_t iter = factorial_iterative(n);
        uint64_t rec  = factorial_recursive(n);
        uint32_t lut  = FACTORIAL_LUT[n];
        printf("%-5u  %-20llu  %-20llu  %-15u\n", n, iter, rec, lut);
    }

    /* --- Fibonacci Demonstration --- */
    printf("\n=== FIBONACCI SERIES (First 15 Terms) ===\n");
    #define FIB_TERMS 15U
    uint32_t fib_arr[FIB_TERMS];
    fibonacci_iterative(FIB_TERMS, fib_arr);

    printf("Series: ");
    for (uint8_t i = 0U; i < FIB_TERMS; i++)
    {
        printf("%u ", fib_arr[i]);
    }
    printf("\n");

    printf("\nNth Fibonacci (Direct):\n");
    for (uint8_t n = 0U; n < 10U; n++)
    {
        printf("F(%u) = %u\n", n, fibonacci_nth(n));
    }

    /* --- GCD and LCM --- */
    printf("\n=== GCD and LCM ===\n");
    uint32_t pairs[][2] = {{12U, 18U}, {36U, 48U}, {7U, 5U}, {100U, 75U}};
    for (uint8_t i = 0U; i < 4U; i++)
    {
        uint32_t a = pairs[i][0];
        uint32_t b = pairs[i][1];
        printf("GCD(%u, %u) = %u | LCM(%u, %u) = %u\n",
               a, b, gcd(a, b), a, b, lcm(a, b));
    }

    /* Embedded Application: Timer Prescaler */
    printf("\n--- Embedded Application: Timer Prescaler ---\n");
    uint32_t sys_clk_hz = 72000000U;   /* 72 MHz system clock */
    uint32_t desired_hz = 1000U;       /* 1 kHz desired timer frequency */
    uint32_t prescaler  = sys_clk_hz / desired_hz;
    printf("System Clock   : %u Hz\n", sys_clk_hz);
    printf("Desired Freq   : %u Hz\n", desired_hz);
    printf("Timer Prescaler: %u\n", prescaler);

    return 0;
}
