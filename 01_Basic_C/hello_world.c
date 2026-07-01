/*
 * ===========================================================================
 * File        : hello_world.c
 * Description : Hello World - The starting point of every embedded programmer.
 *               Demonstrates basic C program structure, standard I/O, and
 *               explains how "printf" maps to UART transmission in embedded.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Concepts    : main() structure, return type, stdio.h, character output
 *
 * Embedded Note:
 *   In embedded systems, printf() is typically re-targeted to a UART port.
 *   The output goes through a TX buffer → UART peripheral → serial terminal.
 *   On bare-metal, you implement _write() syscall to redirect stdout to UART.
 *
 * Algorithm   : Sequential execution - print string, return 0
 * Time  Complexity: O(n) where n = string length
 * Space Complexity: O(1) - no extra memory used
 * ===========================================================================
 */

#include <stdio.h>   /* For printf() - in embedded, this maps to UART TX */

int main(void)
{
    /* -----------------------------------------------------------------------
     * In embedded C, the main() function is called by the startup code
     * after: stack pointer setup → BSS initialization → data segment copy
     * main() typically runs in an infinite loop in bare-metal firmware.
     * ----------------------------------------------------------------------- */

    printf("Hello, Embedded World!\n");

    /* Printing various data type sizes - important for portability */
    printf("\n--- Data Type Sizes on This Platform ---\n");
    printf("Size of char       : %zu bytes\n", sizeof(char));
    printf("Size of int        : %zu bytes\n", sizeof(int));
    printf("Size of long       : %zu bytes\n", sizeof(long));
    printf("Size of float      : %zu bytes\n", sizeof(float));
    printf("Size of double     : %zu bytes\n", sizeof(double));
    printf("Size of pointer    : %zu bytes\n", sizeof(void *));

    /* -----------------------------------------------------------------------
     * In embedded systems, knowing data type sizes is CRITICAL.
     * A 32-bit MCU (ARM Cortex-M) has: int=4B, pointer=4B
     * A 16-bit MCU (MSP430)         has: int=2B, pointer=2B
     * Always use <stdint.h> types: uint8_t, uint16_t, uint32_t for portability.
     * ----------------------------------------------------------------------- */

    printf("\n--- Embedded C Best Practice ---\n");
    printf("Use uint8_t  instead of unsigned char\n");
    printf("Use uint16_t instead of unsigned short\n");
    printf("Use uint32_t instead of unsigned int (on 32-bit MCU)\n");
    printf("Use int32_t  instead of signed int\n");

    return 0; /* In embedded bare-metal, main() never returns (infinite loop) */
}
