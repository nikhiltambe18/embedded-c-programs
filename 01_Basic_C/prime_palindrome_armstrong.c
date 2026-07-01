/*
 * ===========================================================================
 * File        : prime_palindrome_armstrong.c
 * Description : Three classic programs — Prime Number Check, Palindrome Check,
 *               and Armstrong Number — demonstrating conditional logic, loops,
 *               and mathematical reasoning essential in embedded interviews.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Concepts    : while loop, for loop, modulus operator, digit extraction,
 *               mathematical algorithms, input validation
 *
 * Embedded Applications:
 *   - Prime check: Cryptographic key generation in secure MCUs
 *   - Palindrome:  CAN frame ID symmetry check, data validation
 *   - Armstrong:   Checksum/hash verification in communication protocols
 *
 * Time  Complexity: Prime O(√n), Palindrome O(digits), Armstrong O(digits)
 * Space Complexity: O(1) for all three
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <math.h>     /* For pow() in Armstrong — link with -lm */
#include <stdbool.h>  /* For bool type */

/* =========================================================================
 * SECTION 1: PRIME NUMBER
 * A prime number is divisible only by 1 and itself.
 * Optimized: check divisors only up to sqrt(n).
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: is_prime
 * Description: Checks if a given number is prime.
 *              Uses trial division up to sqrt(n) for efficiency.
 * Parameters : n - the number to check (uint32_t for positive values)
 * Returns    : true if prime, false otherwise
 * ------------------------------------------------------------------------- */
bool is_prime(uint32_t n)
{
    if (n < 2U) return false;       /* 0, 1 are not prime */
    if (n == 2U) return true;       /* 2 is the only even prime */
    if ((n % 2U) == 0U) return false; /* All other even numbers are not prime */

    /*
     * Check odd divisors from 3 to sqrt(n).
     * If n has a factor > sqrt(n), then n also has a factor < sqrt(n).
     * So we only need to check up to sqrt(n).
     */
    for (uint32_t i = 3U; (i * i) <= n; i += 2U)
    {
        if ((n % i) == 0U)
        {
            return false;  /* Found a divisor, not prime */
        }
    }
    return true;
}

/* -------------------------------------------------------------------------
 * Function: print_primes_in_range
 * Description: Prints all prime numbers in a given range [start, end].
 *              Useful for generating lookup tables in embedded systems.
 * ------------------------------------------------------------------------- */
void print_primes_in_range(uint32_t start, uint32_t end)
{
    printf("Primes between %u and %u: ", start, end);
    for (uint32_t i = start; i <= end; i++)
    {
        if (is_prime(i))
        {
            printf("%u ", i);
        }
    }
    printf("\n");
}

/* =========================================================================
 * SECTION 2: PALINDROME
 * A number/string reads the same forward and backward.
 * Example: 121, "madam", "racecar"
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: is_palindrome_number
 * Description: Checks if an integer is a palindrome without converting to string.
 *              Uses digit reversal technique.
 * Parameters : num - integer to check
 * Returns    : true if palindrome, false otherwise
 * ------------------------------------------------------------------------- */
bool is_palindrome_number(int32_t num)
{
    if (num < 0)
    {
        return false; /* Negative numbers are never palindromes: -121 ≠ 121- */
    }

    int32_t original   = num;
    int32_t reversed   = 0;
    int32_t temp       = num;

    /* Algorithm: Reverse the number digit by digit */
    while (temp != 0)
    {
        int32_t digit = temp % 10;   /* Extract last digit */
        reversed = (reversed * 10) + digit; /* Append digit to reversed */
        temp /= 10;                  /* Remove last digit */
    }

    return (original == reversed);
}

/* -------------------------------------------------------------------------
 * Function: is_palindrome_string
 * Description: Checks if a string is a palindrome using two-pointer technique.
 *              In-place check without extra memory — important for RAM-limited MCUs.
 * Parameters : str - null-terminated string
 * Returns    : true if palindrome, false otherwise
 * ------------------------------------------------------------------------- */
bool is_palindrome_string(const char *str)
{
    if (str == NULL) return false;

    /* Find string length without strlen() — embedded preference */
    int32_t length = 0;
    while (str[length] != '\0')
    {
        length++;
    }

    /* Two-pointer approach: compare from both ends */
    int32_t left  = 0;
    int32_t right = length - 1;

    while (left < right)
    {
        if (str[left] != str[right])
        {
            return false;
        }
        left++;
        right--;
    }
    return true;
}

/* =========================================================================
 * SECTION 3: ARMSTRONG NUMBER
 * An Armstrong number (Narcissistic number) equals the sum of its digits
 * each raised to the power of the number of digits.
 * Example: 153 = 1^3 + 5^3 + 3^3 = 1 + 125 + 27 = 153 ✓
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: count_digits
 * Description: Returns the number of digits in an integer.
 * ------------------------------------------------------------------------- */
uint8_t count_digits(uint32_t n)
{
    uint8_t count = 0U;
    if (n == 0U) return 1U;
    while (n > 0U)
    {
        count++;
        n /= 10U;
    }
    return count;
}

/* -------------------------------------------------------------------------
 * Function: power_integer
 * Description: Computes base^exp for non-negative integers.
 *              Avoids floating-point pow() for embedded compatibility.
 * ------------------------------------------------------------------------- */
uint32_t power_integer(uint32_t base, uint8_t exp)
{
    uint32_t result = 1U;
    for (uint8_t i = 0U; i < exp; i++)
    {
        result *= base;
    }
    return result;
}

/* -------------------------------------------------------------------------
 * Function: is_armstrong
 * Description: Checks if a number is an Armstrong (Narcissistic) number.
 * Parameters : n - number to check
 * Returns    : true if Armstrong, false otherwise
 * ------------------------------------------------------------------------- */
bool is_armstrong(uint32_t n)
{
    uint8_t  digits    = count_digits(n);
    uint32_t temp      = n;
    uint32_t sum       = 0U;

    while (temp > 0U)
    {
        uint32_t digit = temp % 10U;           /* Extract digit */
        sum += power_integer(digit, digits);    /* Add digit^num_digits */
        temp /= 10U;                            /* Remove digit */
    }

    return (sum == n);
}

/* -------------------------------------------------------------------------
 * Function: main
 * Description: Demonstrates all three classic algorithms.
 * ------------------------------------------------------------------------- */
int main(void)
{
    /* --- Prime Number Tests --- */
    printf("=== PRIME NUMBER CHECK ===\n");
    uint32_t test_primes[] = {1, 2, 7, 11, 17, 25, 97, 100};
    uint8_t num_tests = sizeof(test_primes) / sizeof(test_primes[0]);

    for (uint8_t i = 0U; i < num_tests; i++)
    {
        printf("%3u is %s\n", test_primes[i],
               is_prime(test_primes[i]) ? "PRIME" : "NOT PRIME");
    }

    print_primes_in_range(1U, 50U);

    /* --- Palindrome Tests --- */
    printf("\n=== PALINDROME CHECK ===\n");
    int32_t test_nums[] = {121, 123, 1221, -121, 1001};
    for (uint8_t i = 0U; i < 5U; i++)
    {
        printf("%5d is %s\n", test_nums[i],
               is_palindrome_number(test_nums[i]) ? "a PALINDROME" : "NOT a palindrome");
    }

    const char *strings[] = {"madam", "hello", "racecar", "abcba", "level"};
    for (uint8_t i = 0U; i < 5U; i++)
    {
        printf("'%s' is %s\n", strings[i],
               is_palindrome_string(strings[i]) ? "a PALINDROME" : "NOT a palindrome");
    }

    /* --- Armstrong Number Tests --- */
    printf("\n=== ARMSTRONG NUMBER CHECK ===\n");
    uint32_t test_arm[] = {0, 1, 153, 370, 371, 407, 9474, 200};
    for (uint8_t i = 0U; i < 8U; i++)
    {
        printf("%4u is %s\n", test_arm[i],
               is_armstrong(test_arm[i]) ? "an ARMSTRONG number" : "NOT an Armstrong number");
    }

    return 0;
}
