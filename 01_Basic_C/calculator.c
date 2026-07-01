/*
 * ===========================================================================
 * File        : calculator.c
 * Description : Basic arithmetic calculator demonstrating operators,
 *               switch-case, and division-by-zero handling — critical
 *               for sensor data processing in embedded systems.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Concepts    : Arithmetic operators, switch-case, input validation,
 *               integer vs floating point division
 *
 * Embedded Note:
 *   Integer arithmetic is preferred in embedded systems (no FPU on Cortex-M0).
 *   Fixed-point arithmetic is used for sensor calculations (e.g., ADC scaling).
 *   Division by zero causes a HardFault exception on ARM Cortex-M.
 *
 * Algorithm   : Read two operands and operator, apply operation, print result
 * Time  Complexity: O(1)
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>  /* For fixed-width integer types */

/* -------------------------------------------------------------------------
 * Function: integer_calculator
 * Description: Performs integer arithmetic — preferred in embedded systems
 *              where floating point is expensive or unavailable.
 * Parameters : a - first operand
 *              b - second operand
 *              op - operation character (+, -, *, /)
 * Returns    : Result as int32_t, -1 on error
 * ------------------------------------------------------------------------- */
int32_t integer_calculator(int32_t a, int32_t b, char op)
{
    int32_t result = 0;

    switch (op)
    {
        case '+':
            result = a + b;
            printf("Result: %d + %d = %d\n", a, b, result);
            break;

        case '-':
            result = a - b;
            printf("Result: %d - %d = %d\n", a, b, result);
            break;

        case '*':
            result = a * b;
            printf("Result: %d * %d = %d\n", a, b, result);
            break;

        case '/':
            /* ---------------------------------------------------------------
             * Division by zero check — CRITICAL in embedded systems.
             * On ARM Cortex-M without FPU: integer divide-by-zero triggers
             * UsageFault (if DIVBYZERO bit set in CCR register).
             * Always validate denominator before division!
             * --------------------------------------------------------------- */
            if (b == 0)
            {
                printf("ERROR: Division by zero is undefined!\n");
                printf("Embedded Impact: Causes UsageFault on ARM Cortex-M\n");
                return -1;
            }
            result = a / b;
            printf("Result: %d / %d = %d (Integer division)\n", a, b, result);
            printf("Remainder: %d %% %d = %d\n", a, b, a % b);
            break;

        default:
            printf("ERROR: Invalid operator '%c'\n", op);
            return -1;
    }

    return result;
}

/* -------------------------------------------------------------------------
 * Function: float_calculator
 * Description: Floating point calculator — used when FPU is available
 *              (e.g., ARM Cortex-M4F, Cortex-M7 with FPU enabled).
 *              Used for ADC voltage conversion: Voltage = ADC_val * (Vref / 4096)
 * ------------------------------------------------------------------------- */
float float_calculator(float a, float b, char op)
{
    switch (op)
    {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0.0f)
            {
                printf("ERROR: Float division by zero!\n");
                return 0.0f;
            }
            return a / b;
        default:
            return 0.0f;
    }
}

/* -------------------------------------------------------------------------
 * Fixed-point arithmetic example (Q8.8 format)
 * In embedded systems with no FPU, multiply integers and scale afterward.
 * Example: 3.14 represented as 314 (factor = 100)
 * ------------------------------------------------------------------------- */
void fixed_point_example(void)
{
    /* Simulating voltage reading from ADC */
    uint32_t adc_raw    = 2048U;    /* ADC raw value (12-bit: 0–4095) */
    uint32_t vref_mv    = 3300U;    /* Reference voltage in millivolts */
    uint32_t adc_max    = 4095U;    /* Maximum ADC value (2^12 - 1) */

    /* Fixed-point voltage calculation: voltage_mv = (adc_raw * vref_mv) / adc_max */
    uint32_t voltage_mv = (adc_raw * vref_mv) / adc_max;

    printf("\n--- Fixed-Point Arithmetic (Embedded ADC Example) ---\n");
    printf("ADC Raw Value  : %u\n", adc_raw);
    printf("Vref           : %u mV\n", vref_mv);
    printf("Voltage        : %u mV (%.2f V)\n", voltage_mv, (float)voltage_mv / 1000.0f);
}

int main(void)
{
    printf("=== Embedded C Calculator ===\n\n");

    printf("--- Integer Arithmetic ---\n");
    integer_calculator(25,  4, '+');
    integer_calculator(25,  4, '-');
    integer_calculator(25,  4, '*');
    integer_calculator(25,  4, '/');
    integer_calculator(10,  0, '/');  /* Division by zero test */

    printf("\n--- Float Arithmetic ---\n");
    float r1 = float_calculator(22.5f, 7.0f, '/');
    printf("22.5 / 7.0 = %.4f\n", r1);

    fixed_point_example();

    return 0;
}
