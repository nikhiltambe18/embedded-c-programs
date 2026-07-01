/*
 * ===========================================================================
 * File        : adc_pwm_timer.c
 * Description : ADC, PWM, and Timer programming reference for Embedded C.
 *               Covers: ADC initialization, analog reading, temperature/voltage
 *               conversion, PWM generation, LED dimming, servo motor control,
 *               DC motor speed control, and timer configuration.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * ADC Theory:
 *   - Converts analog voltage to digital number
 *   - Resolution: 12-bit → 4096 steps (0–4095)
 *   - Vref = 3.3V: 1 LSB = 3300mV/4096 ≈ 0.805mV
 *   - Conversion: voltage = (adc_val * Vref) / (2^bits - 1)
 *
 * PWM Theory:
 *   - Pulse Width Modulation: vary duty cycle to control power
 *   - Period = ARR (Auto-Reload Register) + 1
 *   - Duty Cycle = CCR / (ARR + 1) * 100%
 *   - Frequency = timer_clock / (PSC + 1) / (ARR + 1)
 *
 * Timer Theory:
 *   - Free-running counter clocked by system clock through prescaler
 *   - ARR: period value (counter resets at ARR)
 *   - CCR: compare value (output changes at CCR)
 *   - Prescaler: divides input clock
 *
 * Time  Complexity: O(1) for all peripheral operations
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>

/* =========================================================================
 * SIMULATION LAYER — ADC, TIMER, PWM registers
 * ========================================================================= */

/* ADC Status/Control bits */
#define ADC_SR_EOC      (1U << 1)   /* End of Conversion */
#define ADC_SR_OVR      (1U << 5)   /* Overrun */
#define ADC_CR1_SCAN    (1U << 8)   /* Scan mode */
#define ADC_CR2_ADON    (1U << 0)   /* ADC ON */
#define ADC_CR2_SWSTART (1U << 30)  /* Software Start Conversion */
#define ADC_CR2_CONT    (1U << 1)   /* Continuous conversion mode */
#define ADC_CR2_EOCS    (1U << 10)  /* End of conversion selection */

typedef struct {
    volatile uint32_t SR;      /* Status Register    */
    volatile uint32_t CR1;     /* Control Register 1 */
    volatile uint32_t CR2;     /* Control Register 2 */
    volatile uint32_t SMPR1;   /* Sample Time 1      */
    volatile uint32_t SMPR2;   /* Sample Time 2      */
    volatile uint32_t SQR1;    /* Regular Sequence 1 */
    volatile uint32_t SQR2;    /* Regular Sequence 2 */
    volatile uint32_t SQR3;    /* Regular Sequence 3 */
    volatile uint16_t DR;      /* Data Register      */
    uint16_t          pad;
} ADC_Sim_t;

typedef struct {
    volatile uint32_t CR1;     /* Control Register 1 */
    volatile uint32_t CR2;     /* Control Register 2 */
    volatile uint32_t SMCR;    /* Slave Mode Control */
    volatile uint32_t DIER;    /* DMA/Int Enable     */
    volatile uint32_t SR;      /* Status Register    */
    volatile uint32_t EGR;     /* Event Generation   */
    volatile uint32_t CCMR1;   /* Capture/Compare MR1*/
    volatile uint32_t CCMR2;   /* Capture/Compare MR2*/
    volatile uint32_t CCER;    /* Capture Compare En */
    volatile uint32_t CNT;     /* Counter            */
    volatile uint32_t PSC;     /* Prescaler          */
    volatile uint32_t ARR;     /* Auto-Reload Reg    */
    volatile uint32_t CCR1;    /* Capture/Compare 1  */
    volatile uint32_t CCR2;    /* Capture/Compare 2  */
    volatile uint32_t CCR3;    /* Capture/Compare 3  */
    volatile uint32_t CCR4;    /* Capture/Compare 4  */
} TIM_Sim_t;

static ADC_Sim_t ADC1_sim;
static TIM_Sim_t TIM2_sim;
static TIM_Sim_t TIM3_sim;

static ADC_Sim_t *const ADC1 = &ADC1_sim;
static TIM_Sim_t *const TIM2 = &TIM2_sim;
static TIM_Sim_t *const TIM3 = &TIM3_sim;

/* =========================================================================
 * SECTION 1: ADC PROGRAMMING
 * ========================================================================= */

/* ADC Constants */
#define ADC_RESOLUTION    12U          /* 12-bit ADC */
#define ADC_MAX_VAL       4095U        /* 2^12 - 1 */
#define VREF_MV           3300U        /* 3.3V reference */

/* ADC Channel definitions */
#define ADC_CH_TEMP_SENSOR  16U  /* Internal temperature sensor (STM32) */
#define ADC_CH_VREFINT      17U  /* Internal reference voltage */
#define ADC_CH_POT          0U   /* Potentiometer on channel 0 */
#define ADC_CH_NTC          1U   /* NTC thermistor on channel 1 */
#define ADC_CH_BATT         2U   /* Battery voltage divider on channel 2 */

/* -------------------------------------------------------------------------
 * Function: ADC_Init
 * Description: Initializes ADC for single-channel, software-triggered, polling mode.
 *              This is the most common ADC configuration in bare-metal firmware.
 * Parameters : ADCx    - ADC peripheral
 *              channel - ADC channel to convert (0-17)
 * ------------------------------------------------------------------------- */
void ADC_Init(ADC_Sim_t *ADCx, uint8_t channel)
{
    /* Step 1: Set sampling time for the channel */
    /* 480 cycles = highest accuracy but slowest speed */
    /* For STM32: SMP = 111b = 480 cycles */
    ADCx->SMPR2 = (7U << (channel * 3U));  /* 480-cycle sampling for ch 0-9 */

    /* Step 2: Set regular sequence — channel in first conversion slot */
    ADCx->SQR3 = channel & 0x1FU;  /* First conversion = target channel */
    ADCx->SQR1 = 0U;               /* L[3:0] = 0000 → 1 conversion in sequence */

    /* Step 3: Configure CR1 — Single conversion, no scan */
    ADCx->CR1 = 0U;  /* Default: no scan, no interrupt, 12-bit */

    /* Step 4: Configure CR2 — Software trigger, right-aligned data */
    ADCx->CR2 = ADC_CR2_ADON;  /* Enable ADC (right-align by default) */

    /* Step 5: Power-up delay (typically 10µs after ADC ON) */
    /* delay_us(10); */

    printf("ADC initialized: channel=%u, resolution=12-bit, right-aligned\n", channel);
}

/* -------------------------------------------------------------------------
 * Function: ADC_StartConversion
 * Description: Triggers a single software-initiated ADC conversion.
 *              On real MCU: set SWSTART bit and wait for EOC flag.
 * Returns    : 12-bit raw ADC value (0-4095)
 * ------------------------------------------------------------------------- */
uint16_t ADC_StartConversion(ADC_Sim_t *ADCx)
{
    /* Trigger software conversion */
    ADCx->CR2 |= ADC_CR2_SWSTART;

    /* Wait for End of Conversion flag */
    uint32_t timeout = 10000U;
    while (!(ADCx->SR & ADC_SR_EOC) && timeout > 0U)
    {
        timeout--;
    }

    /* Read result — this also clears EOC flag */
    uint16_t result = ADCx->DR;

    /* Simulate: clear start bit (hardware does this automatically) */
    ADCx->CR2 &= ~ADC_CR2_SWSTART;
    ADCx->SR  &= ~ADC_SR_EOC;

    return result;
}

/* -------------------------------------------------------------------------
 * Function: ADC_RawToMilliVolts
 * Description: Converts raw ADC value to millivolts.
 *              voltage_mV = (raw * Vref_mV) / ADC_MAX
 * Parameters : raw     - 12-bit raw ADC value
 *              vref_mv - reference voltage in millivolts (typically 3300)
 * Returns    : voltage in millivolts
 * ------------------------------------------------------------------------- */
uint32_t ADC_RawToMilliVolts(uint16_t raw, uint16_t vref_mv)
{
    return ((uint32_t)raw * (uint32_t)vref_mv) / (uint32_t)ADC_MAX_VAL;
}

/* -------------------------------------------------------------------------
 * Function: ADC_ReadTemperature_LM35
 * Description: Converts ADC raw value to temperature using LM35 sensor.
 *              LM35: 10mV per °C output
 *              Temp(°C) = voltage_mV / 10
 *
 * Example: ADC=1547 → voltage=1247mV → Temp=124.7°C (out of range, example only)
 * Example: ADC=124  → voltage=100mV  → Temp=10°C
 * ------------------------------------------------------------------------- */
float ADC_ReadTemperature_LM35(uint16_t adc_raw)
{
    uint32_t voltage_mv  = ADC_RawToMilliVolts(adc_raw, VREF_MV);
    float    temperature = (float)voltage_mv / 10.0f;  /* LM35: 10mV/°C */
    return temperature;
}

/* -------------------------------------------------------------------------
 * Function: ADC_ReadTemperature_NTC
 * Description: Converts NTC thermistor ADC value to temperature using
 *              Steinhart-Hart approximation (simplified Beta equation).
 *              NTC: resistance decreases as temperature increases.
 *
 * Beta equation: 1/T = 1/T0 + (1/B) * ln(R/R0)
 * Where: T0=298.15K (25°C), R0=10kΩ, B=3950 (typical NTC constant)
 * ------------------------------------------------------------------------- */
float ADC_ReadTemperature_NTC(uint16_t adc_raw)
{
    /* Constants for 10kΩ NTC @ 25°C, Beta=3950 */
    const float R_FIXED    = 10000.0f;  /* 10kΩ series resistor */
    const float R0         = 10000.0f;  /* 10kΩ at 25°C */
    const float T0_KELVIN  = 298.15f;   /* 25°C in Kelvin */
    const float BETA       = 3950.0f;   /* NTC Beta constant */
    const float KELVIN_OFFSET = 273.15f;

    /* Calculate NTC resistance from voltage divider */
    /* VOUT = Vref * R_NTC / (R_fixed + R_NTC) → R_NTC = R_fixed * VOUT / (Vref - VOUT) */
    float voltage = (float)adc_raw / (float)ADC_MAX_VAL;

    /* Prevent division by zero */
    if (voltage >= 1.0f) return -999.0f;  /* Sensor error */

    float r_ntc = R_FIXED * voltage / (1.0f - voltage);

    /* Steinhart-Hart Beta equation */
    float temp_kelvin = 1.0f / (1.0f/T0_KELVIN + (1.0f/BETA) * logf(r_ntc/R0));
    return temp_kelvin - KELVIN_OFFSET;
}

/* -------------------------------------------------------------------------
 * Function: ADC_ReadBatteryVoltage
 * Description: Reads battery voltage through a voltage divider.
 *              For 12V battery using 100kΩ/10kΩ divider:
 *              V_battery = V_measured * (R1 + R2) / R2 = V_meas * 11
 * ------------------------------------------------------------------------- */
float ADC_ReadBatteryVoltage(uint16_t adc_raw, float divider_ratio)
{
    float v_measured = (float)adc_raw * VREF_MV / ADC_MAX_VAL / 1000.0f;
    return v_measured * divider_ratio;
}

/* =========================================================================
 * SECTION 2: TIMER PROGRAMMING
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: Timer_Init_Delay
 * Description: Configures a timer to generate periodic interrupts for delay.
 *
 * Timer Calculation:
 *   Update frequency = timer_clock / (PSC + 1) / (ARR + 1)
 *   For 1ms tick with 72MHz clock:
 *     PSC = 71 (divides 72MHz to 1MHz)
 *     ARR = 999 (divides 1MHz to 1kHz = 1ms period)
 *
 * Parameters : TIMx        - Timer peripheral
 *              pclk_hz     - Timer input clock
 *              period_us   - Desired period in microseconds
 * ------------------------------------------------------------------------- */
void Timer_Init_Delay(TIM_Sim_t *TIMx, uint32_t pclk_hz, uint32_t period_us)
{
    /* Configure prescaler to get 1 MHz (1µs resolution) */
    TIMx->PSC = (uint32_t)(pclk_hz / 1000000U) - 1U;

    /* Configure auto-reload for desired period */
    TIMx->ARR = period_us - 1U;

    /* Reset counter */
    TIMx->CNT = 0U;

    printf("Timer configured:\n");
    printf("  Clock    : %u Hz\n",   pclk_hz);
    printf("  PSC      : %u (clock after PSC = %u Hz)\n",
           TIMx->PSC, pclk_hz / (TIMx->PSC + 1U));
    printf("  ARR      : %u\n",      TIMx->ARR);
    printf("  Period   : %u µs\n",   period_us);
    printf("  Frequency: %u Hz\n",   1000000U / period_us);
}

/* =========================================================================
 * SECTION 3: PWM PROGRAMMING
 *
 * PWM = Pulse Width Modulation
 * Duty cycle controls the average power delivered to a load.
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: PWM_Init
 * Description: Configures timer channel for PWM output mode.
 *
 * PWM Mode 1: OC output HIGH when CNT < CCR, LOW when CNT >= CCR
 * PWM Mode 2: OC output LOW  when CNT < CCR, HIGH when CNT >= CCR
 *
 * Example: PWM frequency = 1kHz, 72MHz clock
 *   PSC = 0 (no prescale, 72MHz timer clock)
 *   ARR = 72000-1 = 71999 (72MHz / 72000 = 1kHz)
 *   Duty = 50% → CCR = 36000
 *
 * Parameters : TIMx     - Timer for PWM
 *              pclk_hz  - Timer input clock
 *              freq_hz  - PWM frequency
 * ------------------------------------------------------------------------- */
void PWM_Init(TIM_Sim_t *TIMx, uint32_t pclk_hz, uint32_t freq_hz)
{
    /* Calculate prescaler and ARR */
    /* Keep PSC low for resolution. ARR gives period. */
    TIMx->PSC = 0U;  /* No prescaler: timer runs at pclk_hz */
    TIMx->ARR = (pclk_hz / freq_hz) - 1U;

    /* Configure CH1 as PWM Mode 1 */
    /* CCMR1 OC1M = 110 (PWM Mode 1) */
    TIMx->CCMR1 = (6U << 4U);   /* OC1M[2:0] = 110 = PWM Mode 1 */
    TIMx->CCMR1 |= (1U << 3U);  /* OC1PE: preload enable */

    /* Enable Channel 1 output */
    TIMx->CCER |= (1U << 0U);   /* CC1E: output enable */

    /* Initialize CCR1 to 0 (0% duty cycle) */
    TIMx->CCR1 = 0U;

    printf("PWM initialized:\n");
    printf("  Clock    : %u Hz\n",    pclk_hz);
    printf("  Frequency: %u Hz\n",    freq_hz);
    printf("  ARR      : %u\n",       TIMx->ARR);
    printf("  Resolution: %.2f%%\n",  100.0f / (TIMx->ARR + 1U));
}

/* -------------------------------------------------------------------------
 * Function: PWM_SetDutyCycle
 * Description: Sets the PWM duty cycle as a percentage (0-100%).
 *              Calculates CCR from percentage and ARR.
 *
 * CCR = duty_percent * (ARR + 1) / 100
 *
 * Parameters : TIMx         - Timer
 *              channel      - PWM channel (1-4)
 *              duty_percent - Duty cycle in percentage (0-100)
 * ------------------------------------------------------------------------- */
void PWM_SetDutyCycle(TIM_Sim_t *TIMx, uint8_t channel, uint8_t duty_percent)
{
    if (duty_percent > 100U) duty_percent = 100U;

    uint32_t ccr = ((uint32_t)duty_percent * (TIMx->ARR + 1U)) / 100U;

    switch (channel)
    {
        case 1U: TIMx->CCR1 = ccr; break;
        case 2U: TIMx->CCR2 = ccr; break;
        case 3U: TIMx->CCR3 = ccr; break;
        case 4U: TIMx->CCR4 = ccr; break;
        default: break;
    }

    printf("PWM CH%u: duty=%3u%% → CCR=%u/%u\n",
           channel, duty_percent, ccr, TIMx->ARR + 1U);
}

/* -------------------------------------------------------------------------
 * Function: Servo_SetAngle
 * Description: Controls a servo motor angle using PWM.
 *              Standard servo: 50Hz PWM, pulse 1ms=0°, 1.5ms=90°, 2ms=180°
 *
 * For 50Hz PWM with 1µs resolution:
 *   ARR = 20000-1 = 19999 (20ms period = 50Hz)
 *   CCR for 0°   = 1000 (1ms pulse)
 *   CCR for 90°  = 1500 (1.5ms pulse)
 *   CCR for 180° = 2000 (2ms pulse)
 *
 * Parameters : TIMx  - Timer running at 1MHz effective (after PSC)
 *              angle - angle in degrees (0-180)
 * ------------------------------------------------------------------------- */
void Servo_SetAngle(TIM_Sim_t *TIMx, uint8_t angle)
{
    if (angle > 180U) angle = 180U;

    /* Map 0-180° to 1000-2000µs pulse width */
    uint32_t pulse_us = 1000U + ((uint32_t)angle * 1000U) / 180U;

    TIMx->CCR1 = pulse_us;  /* For 1MHz timer: 1 count = 1µs */

    printf("Servo: angle=%3u° → pulse=%uµs (CCR=%u)\n",
           angle, pulse_us, TIMx->CCR1);
}

/* =========================================================================
 * MAIN DEMONSTRATION
 * ========================================================================= */
int main(void)
{
    printf("=== ADC / PWM / TIMER PROGRAMMING ===\n\n");

    /* ---- ADC DEMONSTRATIONS ---- */
    printf("=== ADC PROGRAMMING ===\n\n");

    /* Initialize ADC for potentiometer on channel 0 */
    printf("--- ADC Initialization ---\n");
    ADC_Init(ADC1, ADC_CH_POT);

    /* Simulate ADC reads */
    uint16_t sim_readings[] = {0, 512, 1024, 2048, 3072, 4095};
    printf("\n--- Raw ADC to Voltage Conversion ---\n");
    printf("%-8s  %-10s  %-12s\n", "ADC Raw", "Voltage(mV)", "Voltage(V)");
    for (uint8_t i = 0U; i < 6U; i++)
    {
        ADC1->DR = sim_readings[i];
        ADC1->SR |= ADC_SR_EOC;
        uint16_t raw = ADC_StartConversion(ADC1);
        raw = sim_readings[i];  /* Use simulated value */

        uint32_t mv = ADC_RawToMilliVolts(raw, VREF_MV);
        printf("%-8u  %-10u  %.4fV\n", raw, mv, mv / 1000.0f);
    }

    /* LM35 Temperature Sensor */
    printf("\n--- LM35 Temperature Sensor ---\n");
    uint16_t lm35_raw[] = {61, 124, 248, 372, 620};
    float    lm35_exp[] = {15.0f, 30.0f, 60.0f, 90.0f, 150.0f};
    printf("%-8s  %-12s  %-12s\n", "ADC", "Temp(°C) Got", "Temp(°C) Exp");
    for (uint8_t i = 0U; i < 5U; i++)
    {
        float temp = ADC_ReadTemperature_LM35(lm35_raw[i]);
        printf("%-8u  %-12.1f  %-12.1f\n", lm35_raw[i], temp, lm35_exp[i]);
    }

    /* Battery Voltage Monitor */
    printf("\n--- Battery Voltage (12V through 10:1 divider) ---\n");
    uint16_t batt_raw[] = {930, 1116, 1302};
    float    batt_voltages[] = {7.5f, 9.0f, 10.5f};
    for (uint8_t i = 0U; i < 3U; i++)
    {
        float v = ADC_ReadBatteryVoltage(batt_raw[i], 11.0f);
        printf("ADC=%u → Battery ≈ %.1fV (expected %.1fV)\n",
               batt_raw[i], v, batt_voltages[i]);
    }

    /* ---- TIMER DEMONSTRATION ---- */
    printf("\n=== TIMER PROGRAMMING ===\n\n");
    printf("--- Timer Delay Configuration ---\n");
    Timer_Init_Delay(TIM2, 72000000U, 1000U);  /* 1ms period @ 72MHz */

    printf("\n--- Stopwatch Timer (simulated) ---\n");
    printf("Timer configured for 1ms tick\n");
    printf("Stopwatch: 0ms → 100ms → 500ms → 1000ms\n");
    uint32_t timestamps[] = {0, 100, 500, 1000};
    for (uint8_t i = 0U; i < 4U; i++)
    {
        printf("  Elapsed: %u ms (tick=%u)\n", timestamps[i], timestamps[i]);
    }

    /* ---- PWM DEMONSTRATION ---- */
    printf("\n=== PWM PROGRAMMING ===\n\n");

    /* LED Dimming */
    printf("--- LED Brightness Control (1kHz PWM) ---\n");
    PWM_Init(TIM3, 72000000U, 1000U);
    uint8_t duty_levels[] = {0, 10, 25, 50, 75, 90, 100};
    for (uint8_t i = 0U; i < 7U; i++)
    {
        PWM_SetDutyCycle(TIM3, 1U, duty_levels[i]);
    }

    /* Servo Motor Control */
    printf("\n--- Servo Motor Control (50Hz PWM) ---\n");
    TIM3->ARR = 19999U;  /* 20ms period = 50Hz (for 1MHz timer) */
    uint8_t angles[] = {0, 30, 60, 90, 120, 150, 180};
    for (uint8_t i = 0U; i < 7U; i++)
    {
        Servo_SetAngle(TIM3, angles[i]);
    }

    /* DC Motor Speed Control */
    printf("\n--- DC Motor Speed Control ---\n");
    printf("PWM controls motor speed via H-bridge (e.g., L298N, DRV8833)\n");
    PWM_Init(TIM3, 72000000U, 20000U);  /* 20kHz (above audible range) */
    const char *speeds[] = {"STOP", "SLOW", "MEDIUM", "FAST", "FULL"};
    uint8_t   duties[]   = {0U, 25U, 50U, 75U, 100U};
    for (uint8_t i = 0U; i < 5U; i++)
    {
        printf("Speed: %-8s → ", speeds[i]);
        PWM_SetDutyCycle(TIM3, 1U, duties[i]);
    }

    return 0;
}
