/*
 * ===========================================================================
 * File        : reverse_strings_numbers.c
 * Description : Reversing numbers and strings — classic interview programs
 *               with embedded applications in UART echo, data framing,
 *               and CRC/checksum processing.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Concepts    : String manipulation, digit extraction, two-pointer technique,
 *               in-place algorithms (O(1) space)
 *
 * Embedded Applications:
 *   - Reverse Number  : Reading sensor data bytes in big/little endian format
 *   - Reverse String  : Building AT command response parser
 *   - String Functions: UART receive buffer management
 *
 * Time  Complexity: O(n) where n = digits or string length
 * Space Complexity: O(1) — in-place operations
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

/* =========================================================================
 * SECTION 1: REVERSE NUMBER
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: reverse_integer
 * Description: Reverses digits of an integer.
 *              Example: 12345 → 54321, -123 → -321
 * Returns    : reversed number, 0 if overflow would occur
 * ------------------------------------------------------------------------- */
int32_t reverse_integer(int32_t num)
{
    int32_t reversed = 0;
    int8_t  sign     = (num < 0) ? -1 : 1;
    int32_t temp     = (num < 0) ? -num : num;  /* Work with absolute value */

    while (temp != 0)
    {
        int32_t digit = temp % 10;

        /* Overflow check before multiplying */
        if (reversed > (INT32_MAX / 10))
        {
            printf("WARNING: Overflow detected during reversal!\n");
            return 0;
        }

        reversed = (reversed * 10) + digit;
        temp /= 10;
    }

    return sign * reversed;
}

/* -------------------------------------------------------------------------
 * Function: reverse_bytes
 * Description: Reverses byte order — used for big/little endian conversion.
 *              Critical in embedded communication protocols (CAN, SPI, I2C).
 * Parameters : data  - pointer to data buffer
 *              len   - number of bytes
 * ------------------------------------------------------------------------- */
void reverse_bytes(uint8_t *data, uint8_t len)
{
    uint8_t left  = 0U;
    uint8_t right = len - 1U;

    while (left < right)
    {
        uint8_t temp  = data[left];
        data[left]    = data[right];
        data[right]   = temp;
        left++;
        right--;
    }
}

/* =========================================================================
 * SECTION 2: REVERSE STRING
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: reverse_string_inplace
 * Description: Reverses a string in-place using two-pointer technique.
 *              No extra memory — O(1) space. Ideal for embedded.
 * Parameters : str - null-terminated char array (mutable)
 * ------------------------------------------------------------------------- */
void reverse_string_inplace(char *str)
{
    if (str == NULL) return;

    uint8_t len   = 0U;
    while (str[len] != '\0') len++;

    uint8_t left  = 0U;
    uint8_t right = len - 1U;

    while (left < right)
    {
        char temp    = str[left];
        str[left]    = str[right];
        str[right]   = temp;
        left++;
        right--;
    }
}

/* -------------------------------------------------------------------------
 * Function: reverse_words
 * Description: Reverses words in a sentence.
 *              Example: "Hello World Embedded" → "Embedded World Hello"
 *              Algorithm:
 *               1. Reverse entire string
 *               2. Reverse each word individually
 * ------------------------------------------------------------------------- */
void reverse_words(char *str)
{
    if (str == NULL) return;

    uint8_t len = 0U;
    while (str[len] != '\0') len++;

    /* Step 1: Reverse entire string */
    uint8_t l = 0U, r = len - 1U;
    while (l < r)
    {
        char tmp = str[l]; str[l] = str[r]; str[r] = tmp;
        l++; r--;
    }

    /* Step 2: Reverse each word */
    uint8_t start = 0U;
    for (uint8_t i = 0U; i <= len; i++)
    {
        if (str[i] == ' ' || str[i] == '\0')
        {
            /* Reverse word from start to i-1 */
            uint8_t ws = start, we = i - 1U;
            while (ws < we)
            {
                char tmp = str[ws]; str[ws] = str[we]; str[we] = tmp;
                ws++; we--;
            }
            start = i + 1U;
        }
    }
}

/* =========================================================================
 * SECTION 3: STRING OPERATIONS
 * Custom implementations without using <string.h> — common in embedded!
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: my_strlen
 * Description: Returns length of string without using strlen().
 *              In embedded, you often implement your own string library.
 * ------------------------------------------------------------------------- */
uint16_t my_strlen(const char *str)
{
    uint16_t len = 0U;
    if (str == NULL) return 0U;
    while (*str != '\0') { len++; str++; }
    return len;
}

/* -------------------------------------------------------------------------
 * Function: my_strcmp
 * Description: Compares two strings character by character.
 * Returns    : 0 if equal, <0 if str1 < str2, >0 if str1 > str2
 * ------------------------------------------------------------------------- */
int8_t my_strcmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && (*s1 == *s2))
    {
        s1++;
        s2++;
    }
    return (int8_t)(*s1 - *s2);
}

/* -------------------------------------------------------------------------
 * Function: my_strcpy
 * Description: Copies string src to dst. Must ensure dst has enough space.
 *              In embedded: use safe version with size limit (like strlcpy).
 * ------------------------------------------------------------------------- */
void my_strcpy(char *dst, const char *src, uint16_t dst_size)
{
    uint16_t i = 0U;
    while ((i < (dst_size - 1U)) && (src[i] != '\0'))
    {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';  /* Null-terminate */
}

/* -------------------------------------------------------------------------
 * Function: to_uppercase
 * Description: Converts string to uppercase in-place.
 *              Used in UART command parsing (AT commands are case-insensitive).
 * ------------------------------------------------------------------------- */
void to_uppercase(char *str)
{
    while (*str != '\0')
    {
        if (*str >= 'a' && *str <= 'z')
        {
            *str = (char)(*str - 32); /* ASCII: 'a' - 'A' = 32 */
        }
        str++;
    }
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    /* --- Reverse Number --- */
    printf("=== REVERSE NUMBER ===\n");
    int32_t nums[] = {12345, -6789, 100, 0, 987};
    for (uint8_t i = 0U; i < 5U; i++)
    {
        printf("Reverse of %6d = %d\n", nums[i], reverse_integer(nums[i]));
    }

    /* --- Byte Reversal (Endian Conversion) --- */
    printf("\n=== BYTE REVERSAL (Endian Conversion) ===\n");
    uint8_t data[] = {0x12, 0x34, 0x56, 0x78};
    printf("Before: 0x%02X 0x%02X 0x%02X 0x%02X\n",
           data[0], data[1], data[2], data[3]);
    reverse_bytes(data, 4U);
    printf("After : 0x%02X 0x%02X 0x%02X 0x%02X\n",
           data[0], data[1], data[2], data[3]);

    /* --- Reverse String --- */
    printf("\n=== REVERSE STRING ===\n");
    char str1[] = "HelloEmbedded";
    printf("Original : %s\n", str1);
    reverse_string_inplace(str1);
    printf("Reversed : %s\n", str1);

    char str2[] = "racecar";
    reverse_string_inplace(str2);
    printf("Reverse of 'racecar' = '%s'\n", str2);

    /* --- Reverse Words --- */
    printf("\n=== REVERSE WORDS ===\n");
    char sentence[] = "Hello World Embedded C";
    printf("Original     : '%s'\n", sentence);
    reverse_words(sentence);
    printf("Words Reversed: '%s'\n", sentence);

    /* --- Custom String Functions --- */
    printf("\n=== CUSTOM STRING FUNCTIONS ===\n");
    const char *test = "Embedded Systems";
    printf("Length of '%s' = %u\n", test, my_strlen(test));
    printf("'hello' == 'hello' : %d (0=equal)\n", my_strcmp("hello", "hello"));
    printf("'abc'   == 'abd'   : %d\n",           my_strcmp("abc", "abd"));

    char buf[50];
    my_strcpy(buf, "Automotive ECU", sizeof(buf));
    printf("Copied string: '%s'\n", buf);

    char cmd[] = "at+uart=9600";
    to_uppercase(cmd);
    printf("Uppercase AT command: '%s'\n", cmd);

    return 0;
}
