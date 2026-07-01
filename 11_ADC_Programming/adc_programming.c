/*
 * ===========================================================================
 * File        : adc_programming.c
 * Description : Complete register-level simulation of ADC (Analog to Digital
 *               Converter) operations in Embedded C.
 *               Covers:
 *               1. ADC initialization and configuration registers
 *               2. Polling conversion loop (polling EOC flag)
 *               3. Raw value to voltage conversion
 *               4. Linear temp sensor (LM35) interface
 *               5. Non-linear temp sensor (NTC thermistor) via Beta equation
 *               6. Battery voltage monitoring using voltage divider scaling
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * Time  Complexity: O(1) for ADC register configurations and calculations
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

/* =========================================================================
 * SIMULATED ADC REGISTER MAP
 * ========================================================================= */

#define ADC_SR_EOC      (1U << 1)   /* End of Conversion flag */
#define ADC_CR2_ADON    (1U << 0)   /* ADC ON / Power-up */
#define ADC_CR2_SWSTART (1U << 30)  /* Software Start Conversion */

typedef struct {
    volatile uint32_t SR;      /* Status Register */
    volatile uint32_t CR1;     /* Control Register 1 */
    volatile uint32_t CR2;     /* Control Register 2 */
    volatile uint32_t SMPR1;   /* Sample Time Register 1 */
    volatile uint32_t SMPR2;   /* Sample Time Register 2 */
    volatile uint32_t SQR1;    /* Regular Sequence Register 1 */
    volatile uint32_t SQR3;    /* Regular Sequence Register 3 */
    volatile uint16_t DR;      /* Data Register */
    uint16_t          pad;
} ADC_TypeDef;

static ADC_TypeDef ADC1_Regs;
static ADC_TypeDef *const ADC1 = &ADC1_Regs;

/* ADC parameters */
#define ADC_RESOLUTION_12BIT  12U
#define ADC_MAX_VALUE         ((1U << ADC_RESOLUTION_12BIT) - 1U) /* 4095 */
#define VREF_MILLIVOLTS       3300U /* 3.3V reference voltage */

/* =========================================================================
 * ADC DRIVER API
 * ========================================================================= */

/**
 * @brief Initialize the ADC for software-triggered single-conversion mode.
 * @param ADCx Pointer to the ADC registers.
 * @param channel Analog channel number.
 */
void ADC_Init(ADC_TypeDef *ADCx, uint8_t channel)
{
    /* Set sampling time to 480 cycles for channel in SMPR2 */
    ADCx->SMPR2 |= (7U << (channel * 3U));

    /* First conversion in sequence is the selected channel */
    ADCx->SQR3 = channel & 0x1FU;
    
    /* Set sequence length to 1 (L[3:0] = 0000 in SQR1) */
    ADCx->SQR1 &= ~(0xFU << 20U);

    /* Enable ADC (ADON) */
    ADCx->CR2 |= ADC_CR2_ADON;

    printf("ADC initialized: channel=%u, resolution=12-bit, right-aligned\n", channel);
}

/**
 * @brief Trigger a single software conversion and return the raw 12-bit value.
 * @param ADCx Pointer to the ADC registers.
 * @return Raw ADC conversion result (0-4095).
 */
uint16_t ADC_StartConversion(ADC_TypeDef *ADCx)
{
    /* Trigger software conversion start */
    ADCx->CR2 |= ADC_CR2_SWSTART;

    /* Poll status register until EOC (End of Conversion) flag is set */
    uint32_t timeout = 100000U;
    while (!(ADCx->SR & ADC_SR_EOC) && (timeout > 0U))
    {
        timeout--;
    }

    /* Clear EOC flag by reading data register */
    uint16_t result = ADCx->DR;
    ADCx->SR &= ~ADC_SR_EOC;
    ADCx->CR2 &= ~ADC_CR2_SWSTART;

    return result;
}

/**
 * @brief Convert raw ADC code to millivolts.
 * @param raw_val 12-bit raw value.
 * @param vref_mv Reference voltage in millivolts.
 * @return Calculated voltage in millivolts.
 */
uint32_t ADC_RawToMilliVolts(uint16_t raw_val, uint16_t vref_mv)
{
    return ((uint32_t)raw_val * (uint32_t)vref_mv) / (uint32_t)ADC_MAX_VALUE;
}

/* =========================================================================
 * SENSOR INTERFACES & CALCULATIONS
 * ========================================================================= */

/**
 * @brief Convert raw ADC code to Celsius using LM35 temperature sensor.
 *        LM35 scale factor: 10 mV / °C.
 * @param raw_val Raw ADC input.
 * @return Temperature in Celsius.
 */
float ADC_To_Celsius_LM35(uint16_t raw_val)
{
    uint32_t voltage_mv = ADC_RawToMilliVolts(raw_val, VREF_MILLIVOLTS);
    return (float)voltage_mv / 10.0f;
}

/**
 * @brief Convert raw ADC code to Celsius using a 10k NTC Thermistor.
 *        Uses Steinhart-Hart equation (Beta parameter formula).
 * @param raw_val Raw ADC input.
 * @param r_pullup Series resistor value in ohms (typical 10k).
 * @param beta Thermistor beta coefficient (typical 3950).
 * @param r0 Thermistor nominal resistance at 25°C (typical 10k).
 * @return Temperature in Celsius.
 */
float ADC_To_Celsius_NTC(uint16_t raw_val, float r_pullup, float beta, float r0)
{
    if (raw_val == 0 || raw_val >= ADC_MAX_VALUE)
    {
        return -999.0f; /* Error value */
    }

    /* Vout = Vref * (R_NTC / (R_pullup + R_NTC)) */
    /* R_NTC = R_pullup * (Vout / (Vref - Vout)) */
    float v_ratio = (float)raw_val / (float)(ADC_MAX_VALUE - raw_val);
    float r_ntc = r_pullup * v_ratio;

    /* Beta Equation: 1/T = 1/T0 + (1/B) * ln(R/R0) */
    const float T0_KELVIN = 273.15f + 25.0f;
    float one_over_t = (1.0f / T0_KELVIN) + (1.0f / beta) * logf(r_ntc / r0);
    float temp_kelvin = 1.0f / one_over_t;

    return temp_kelvin - 273.15f;
}

/**
 * @brief Calculate battery voltage scaled by external voltage divider.
 * @param raw_val Raw ADC input.
 * @param r1 Resistor connected to battery (typical 100k).
 * @param r2 Resistor connected to ground (typical 10k).
 * @return Battery voltage in Volts.
 */
float ADC_To_BatteryVoltage(uint16_t raw_val, float r1, float r2)
{
    uint32_t v_meas_mv = ADC_RawToMilliVolts(raw_val, VREF_MILLIVOLTS);
    float v_meas = (float)v_meas_mv / 1000.0f;
    
    /* V_meas = V_batt * r2 / (r1 + r2) */
    float divider_factor = (r1 + r2) / r2;
    return v_meas * divider_factor;
}

/* =========================================================================
 * MAIN FUNCTIONS & TESTS
 * ========================================================================= */

int main(void)
{
    printf("=== ADC PROGRAMMING DEMONSTRATION ===\n\n");

    /* Initialize ADC simulation */
    ADC_Init(ADC1, 0);

    /* 1. Show raw ADC value to voltage conversion */
    printf("\n--- Raw ADC to Voltage Conversion ---\n");
    uint16_t test_values[] = {0, 512, 1024, 2048, 3072, 4095};
    printf("%-10s  %-12s  %-12s\n", "ADC Raw", "Voltage (mV)", "Voltage (V)");
    printf("%-10s  %-12s  %-12s\n", "-------", "------------", "-----------");
    for (uint8_t i = 0; i < sizeof(test_values)/sizeof(test_values[0]); i++)
    {
        /* Simulate hardware loading the DR register */
        ADC1->DR = test_values[i];
        ADC1->SR |= ADC_SR_EOC;
        
        uint16_t raw = ADC_StartConversion(ADC1);
        uint32_t mv = ADC_RawToMilliVolts(raw, VREF_MILLIVOLTS);
        printf("%-10u  %-12u  %-12.4fV\n", raw, mv, (float)mv / 1000.0f);
    }

    /* 2. LM35 Temperature Sensor Tests */
    printf("\n--- LM35 Temperature Sensor Tests ---\n");
    uint16_t lm35_readings[] = {124, 310, 496, 620};
    for (uint8_t i = 0; i < sizeof(lm35_readings)/sizeof(lm35_readings[0]); i++)
    {
        float temp = ADC_To_Celsius_LM35(lm35_readings[i]);
        printf("ADC Code: %4u → Temperature: %5.1f°C\n", lm35_readings[i], temp);
    }

    /* 3. NTC Thermistor Tests */
    printf("\n--- 10k NTC Thermistor Temperature Tests ---\n");
    /* NTC divider: Vout = Vref * R_ntc / (R_pullup + R_ntc) */
    /* 25°C (10k R_ntc)  → 2048 raw */
    /* 50°C (~3.6k R_ntc)→ 1085 raw */
    /* 0°C (~32.6k R_ntc)→ 3134 raw */
    uint16_t ntc_readings[] = {3134, 2048, 1085};
    float ntc_expected[] = {0.0f, 25.0f, 50.0f};
    for (uint8_t i = 0; i < sizeof(ntc_readings)/sizeof(ntc_readings[0]); i++)
    {
        float temp = ADC_To_Celsius_NTC(ntc_readings[i], 10000.0f, 3950.0f, 10000.0f);
        printf("ADC Code: %4u → Calculated: %5.1f°C | Expected: %5.1f°C\n",
               ntc_readings[i], temp, ntc_expected[i]);
    }

    /* 4. Battery voltage tests */
    printf("\n--- Battery Voltage Divider Tests ---\n");
    /* Divider: R1=100k, R2=10k (scaling factor = 11.0) */
    /* 12V Battery → 1.09V measured → 1353 raw ADC */
    /* 13.8V Battery → 1.25V measured → 1557 raw ADC */
    /* 10.5V Battery → 0.95V measured → 1184 raw ADC */
    uint16_t batt_readings[] = {1184, 1353, 1557};
    float batt_expected[] = {10.5f, 12.0f, 13.8f};
    for (uint8_t i = 0; i < sizeof(batt_readings)/sizeof(batt_readings[0]); i++)
    {
        float voltage = ADC_To_BatteryVoltage(batt_readings[i], 100000.0f, 10000.0f);
        printf("ADC Code: %4u → Calculated Battery: %5.1fV | Expected: %5.1fV\n",
               batt_readings[i], voltage, batt_expected[i]);
    }

    return 0;
}
