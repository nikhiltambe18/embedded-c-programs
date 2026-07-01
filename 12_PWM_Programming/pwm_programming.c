/*
 * ===========================================================================
 * File        : pwm_programming.c
 * Description : Complete register-level simulation of PWM (Pulse Width
 *               Modulation) operations in Embedded C.
 *               Covers:
 *               1. PWM Frequency & Period register settings (PSC, ARR)
 *               2. PWM duty cycle configuration registers (CCR)
 *               3. LED dimming duty cycles
 *               4. Servo motor angle-to-pulse mapping (50Hz servo timing)
 *               5. DC motor speed control via H-bridge (20kHz PWM)
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * Time  Complexity: O(1) for register writes and mapping equations
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* =========================================================================
 * SIMULATED TIM REGISTERS FOR PWM
 * ========================================================================= */

typedef struct {
    volatile uint32_t CR1;     /* Control Register 1 */
    volatile uint32_t CCMR1;   /* Capture/Compare Mode Register 1 */
    volatile uint32_t CCER;    /* Capture/Compare Enable Register */
    volatile uint32_t CNT;     /* Counter Register */
    volatile uint32_t PSC;     /* Prescaler */
    volatile uint32_t ARR;     /* Auto-Reload Register (Period) */
    volatile uint32_t CCR1;    /* Capture/Compare Register 1 (Duty) */
    volatile uint32_t CCR2;    /* Capture/Compare Register 2 */
} TIM_TypeDef;

static TIM_TypeDef TIM3_Regs;
static TIM_TypeDef *const TIM3 = &TIM3_Regs;

/* =========================================================================
 * PWM DRIVER API
 * ========================================================================= */

/**
 * @brief Initialize Timer for PWM Mode 1 on Channel 1.
 * @param TIMx Pointer to Timer registers.
 * @param pclk_hz Peripheral clock frequency in Hz.
 * @param freq_hz Target PWM frequency in Hz.
 */
void PWM_Init(TIM_TypeDef *TIMx, uint32_t pclk_hz, uint32_t freq_hz)
{
    /* Use 0 prescaler for maximum resolution */
    TIMx->PSC = 0U;

    /* ARR = (clock / frequency) - 1 */
    TIMx->ARR = (pclk_hz / freq_hz) - 1U;

    /* Configure Capture/Compare Mode Register 1 (CCMR1) */
    /* Set Channel 1 to PWM Mode 1: OC1M[2:0] = 110 (bits 6:4) */
    /* Preload Enable: OC1PE = 1 (bit 3) */
    TIMx->CCMR1 &= ~((7U << 4U) | (1U << 3U));
    TIMx->CCMR1 |=  ((6U << 4U) | (1U << 3U));

    /* Enable Channel 1 Output (CC1E = 1 in CCER) */
    TIMx->CCER |= (1U << 0U);

    /* Initialize duty cycle to 0% */
    TIMx->CCR1 = 0U;

    printf("PWM initialized:\n");
    printf("  Clock    : %u Hz\n", pclk_hz);
    printf("  Frequency: %u Hz\n", freq_hz);
    printf("  ARR      : %u\n", TIMx->ARR);
    printf("  Resolution: %.2f%%\n", 100.0f / (float)(TIMx->ARR + 1U));
}

/**
 * @brief Set the duty cycle of the PWM signal.
 * @param TIMx Pointer to Timer registers.
 * @param channel Channel number (only CH1 simulated).
 * @param duty_percent Duty cycle as a percentage (0-100).
 */
void PWM_SetDutyCycle(TIM_TypeDef *TIMx, uint8_t channel, uint8_t duty_percent)
{
    if (duty_percent > 100U)
    {
        duty_percent = 100U;
    }

    /* CCR = duty_percent * (ARR + 1) / 100 */
    uint32_t ccr = ((uint32_t)duty_percent * (TIMx->ARR + 1U)) / 100U;

    if (channel == 1U)
    {
        TIMx->CCR1 = ccr;
    }
    else if (channel == 2U)
    {
        TIMx->CCR2 = ccr;
    }

    printf("PWM CH%u: duty=%3u%% → CCR=%u/%u\n",
           channel, duty_percent, ccr, TIMx->ARR + 1U);
}

/* =========================================================================
 * PRACTICAL APPLICATIONS
 * ========================================================================= */

/**
 * @brief Configure standard RC Servo motor angle.
 *        Servo timing: 50Hz frequency (20ms period).
 *        High pulse: 1ms (0°) to 2ms (180°).
 *        Assumes timer prescaler configured to get 1us tick resolution.
 * @param TIMx Pointer to Timer registers.
 * @param angle Angle in degrees (0-180).
 */
void Servo_SetAngle(TIM_TypeDef *TIMx, uint8_t angle)
{
    if (angle > 180U)
    {
        angle = 180U;
    }

    /* Map 0-180 degrees to 1000-2000 microseconds */
    uint32_t pulse_us = 1000U + ((uint32_t)angle * 1000U) / 180U;

    /* Since timer runs with 1us resolution, write pulse width directly to CCR */
    TIMx->CCR1 = pulse_us;

    printf("Servo: angle=%3u° → pulse=%uµs (CCR=%u)\n", angle, pulse_us, TIMx->CCR1);
}

/* =========================================================================
 * MAIN FUNCTIONS & TESTS
 * ========================================================================= */

int main(void)
{
    printf("=== PWM PROGRAMMING DEMONSTRATION ===\n\n");

    /* 1. LED Dimming Simulation (1kHz PWM) */
    printf("--- LED Dimming duty levels ---\n");
    PWM_Init(TIM3, 72000000UL, 1000U); /* 1kHz frequency @ 72MHz clock */
    
    uint8_t duty_levels[] = {0, 10, 25, 50, 75, 90, 100};
    for (uint8_t i = 0; i < sizeof(duty_levels)/sizeof(duty_levels[0]); i++)
    {
        PWM_SetDutyCycle(TIM3, 1, duty_levels[i]);
    }

    /* 2. RC Servo Control Simulation (50Hz PWM) */
    printf("\n--- Servo Motor Control (50Hz PWM) ---\n");
    /* Configure Timer for 50Hz frequency.
     * With 1us resolution:
     * Clock input = 1MHz (prescaler set to 71 for 72MHz clock)
     * ARR = (1,000,000 / 50) - 1 = 19999 (20ms period)
     */
    TIM3->PSC = 71U;
    TIM3->ARR = 19999U; /* 20ms period */
    
    uint8_t angles[] = {0, 30, 60, 90, 120, 150, 180};
    for (uint8_t i = 0; i < sizeof(angles)/sizeof(angles[0]); i++)
    {
        Servo_SetAngle(TIM3, angles[i]);
    }

    /* 3. DC Motor Speed Control Simulation (20kHz PWM) */
    printf("\n--- DC Motor Speed Control ---\n");
    /* DC motors typically run at 20kHz PWM to avoid audible switching hum.
     * ARR = (72,000,000 / 20,000) - 1 = 3599
     */
    PWM_Init(TIM3, 72000000UL, 20000U);
    const char *speeds[] = {"STOP", "SLOW", "MEDIUM", "FAST", "FULL"};
    uint8_t duties[] = {0, 25, 50, 75, 100};
    for (uint8_t i = 0; i < sizeof(duties)/sizeof(duties[0]); i++)
    {
        printf("Speed: %-8s → ", speeds[i]);
        PWM_SetDutyCycle(TIM3, 1, duties[i]);
    }

    return 0;
}
