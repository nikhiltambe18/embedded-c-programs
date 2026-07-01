/*
 * ===========================================================================
 * File        : temp_monitor.c
 * Description : Production-grade Temperature Monitor & Alarm System simulation.
 *               Features:
 *               1. Cooperative non-blocking timer ticks (superloop)
 *               2. 12-bit ADC voltage divider input simulation
 *               3. Software Moving Average Filter (4-sample buffer) for noise
 *               4. Battery voltage monitoring with under-voltage alarm (9.6V)
 *               5. High-Temperature Alarm with hysteresis (50°C set, 47°C reset)
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * Time  Complexity:
 *   - Sampling & Filter Update: O(N) where N = filter size (4)
 *   - State checking & calculations: O(1)
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define VREF_MV                 3300U   /* 3.3V reference voltage */
#define ADC_MAX_VAL             4095U   /* 12-bit ADC maximum */
#define FILTER_SIZE             4U      /* Moving average filter size */

/* Alarm thresholds */
#define TEMP_THRESHOLD_HIGH     50.0f   /* High temp alarm set at 50°C */
#define TEMP_HYSTERESIS         3.0f    /* Hysteresis: alarm resets at 47°C */
#define BATT_THRESHOLD_LOW      9.6f    /* Low battery warning below 9.6V */

/* Shared system states */
typedef struct {
    float    current_temp;
    float    current_battery;
    bool     temp_alarm_active;
    bool     batt_warning_active;
    uint32_t system_ticks_ms;
} SystemState_t;

/* Moving Average Filter data structure */
typedef struct {
    uint16_t samples[FILTER_SIZE];
    uint8_t  index;
    uint32_t sum;
} MovingAverage_t;

/* Instantiate global variables */
static SystemState_t  g_sys_state = {25.0f, 12.0f, false, false, 0U};
static MovingAverage_t g_temp_filter = {{0U}, 0U, 0U};

/* =========================================================================
 * 1. MOVING AVERAGE FILTER
 * Algorithm: Subtracts oldest sample, inserts newest sample, divides sum.
 *            This rejects high-frequency sensor noise.
 * ========================================================================= */

/**
 * @brief Initialize the filter buffer with an initial value.
 */
void filter_init(MovingAverage_t *filter, uint16_t initial_value)
{
    filter->sum = 0U;
    filter->index = 0U;
    for (uint8_t i = 0U; i < FILTER_SIZE; i++)
    {
        filter->samples[i] = initial_value;
        filter->sum += initial_value;
    }
}

/**
 * @brief Add a new sample to the circular buffer and get the averaged output.
 */
uint16_t filter_update(MovingAverage_t *filter, uint16_t new_sample)
{
    /* Subtract oldest sample from sum */
    filter->sum -= filter->samples[filter->index];
    
    /* Store new sample */
    filter->samples[filter->index] = new_sample;
    
    /* Add new sample to sum */
    filter->sum += new_sample;
    
    /* Advance circular index */
    filter->index = (filter->index + 1U) % FILTER_SIZE;

    /* Return averaged output */
    return (uint16_t)(filter->sum / FILTER_SIZE);
}

/* =========================================================================
 * 2. CONVERSION FUNCTIONS
 * ========================================================================= */

/**
 * @brief Map ADC code to Temperature (°C) assuming LM35 (10mV/°C).
 */
float adc_to_temp(uint16_t raw_adc)
{
    uint32_t mv = ((uint32_t)raw_adc * VREF_MV) / ADC_MAX_VAL;
    return (float)mv / 10.0f;
}

/**
 * @brief Map ADC code to Battery Voltage (V) divider ratio = 11.0 (100k/10k).
 */
float adc_to_battery(uint16_t raw_adc)
{
    uint32_t mv = ((uint32_t)raw_adc * VREF_MV) / ADC_MAX_VAL;
    float measured_v = (float)mv / 1000.0f;
    return measured_v * 11.0f; /* Voltage divider scaling */
}

/* =========================================================================
 * 3. CONTROL & STATE HYSTERESIS
 * Algorithm: Checks limits with hysteresis.
 *            Alarm sets if temp > 50°C.
 *            Alarm resets ONLY if temp falls below 47°C.
 *            This prevents alarm toggling repeatedly due to tiny noise cycles.
 * ========================================================================= */

void check_alarms(SystemState_t *state)
{
    /* Hysteresis Logic for temperature alarm */
    if (!state->temp_alarm_active)
    {
        if (state->current_temp >= TEMP_THRESHOLD_HIGH)
        {
            state->temp_alarm_active = true;
        }
    }
    else
    {
        if (state->current_temp < (TEMP_THRESHOLD_HIGH - TEMP_HYSTERESIS))
        {
            state->temp_alarm_active = false;
        }
    }

    /* Battery under-voltage warning */
    if (state->current_battery < BATT_THRESHOLD_LOW)
    {
        state->batt_warning_active = true;
    }
    else
    {
        state->batt_warning_active = false;
    }
}

/* =========================================================================
 * 4. SYSTEM EVENT SIMULATOR (TICK BASED TASK SCHEDULER)
 * ========================================================================= */

void print_system_status(void)
{
    printf("[Tick %5u ms] Battery: %4.1fV (%s) | Temp: %5.1f°C | status: ",
           g_sys_state.system_ticks_ms,
           g_sys_state.current_battery,
           g_sys_state.batt_warning_active ? "LOW" : "OK ",
           g_sys_state.current_temp);

    if (g_sys_state.temp_alarm_active)
    {
        printf("ALARM! High Temp Warning!");
    }
    else
    {
        printf("NORMAL");
    }

    if (g_sys_state.batt_warning_active)
    {
        printf(" | WARNING: Battery Low!");
    }
    printf("\n");
}

int main(void)
{
    printf("=== TEMPERATURE MONITOR & ALARM SYSTEM ===\n");
    printf("System Initialized.\n\n");

    /* Initialize filter at 25°C equivalent (310 raw ADC) */
    filter_init(&g_temp_filter, 310U);

    /* Simulated sequence of sensor data inputs (ADC raw codes) */
    uint16_t sim_raw_temp[] = {
        310, 312, 311, 315,  /* Normal 25°C range */
        620, 630, 625, 622,  /* Temperature spike to ~50°C */
        560, 555, 550, 545,  /* Temp cooling down to ~45°C */
        310, 310, 310, 310   /* Normal again */
    };

    uint16_t sim_raw_batt[] = {
        1353, 1353, 1353, 1353, /* Battery healthy (~12V) */
        1353, 1353, 1353, 1353,
        1000, 990,  990,  990,  /* Battery drops below limit (~9V) */
        1353, 1353, 1353, 1353  /* Battery recovers */
    };

    uint8_t steps = (uint8_t)(sizeof(sim_raw_temp) / sizeof(sim_raw_temp[0]));

    /* Simulated superloop tick timer execution */
    for (uint8_t tick = 0U; tick < steps; tick++)
    {
        /* 1. Read sensors (simulated ADC inputs) */
        uint16_t raw_temp = sim_raw_temp[tick];
        uint16_t raw_batt = sim_raw_batt[tick];

        /* 2. Filter temperature reading */
        uint16_t filtered_temp_adc = filter_update(&g_temp_filter, raw_temp);

        /* 3. Convert ADC values to real-world parameters */
        g_sys_state.current_temp = adc_to_temp(filtered_temp_adc);
        g_sys_state.current_battery = adc_to_battery(raw_batt);

        /* 4. Run safety & alarm check routines */
        check_alarms(&g_sys_state);

        /* 5. Print status logging output */
        print_system_status();

        /* Advance cooperative scheduler tick time (1000ms steps) */
        g_sys_state.system_ticks_ms += 1000U;
    }

    return 0;
}
