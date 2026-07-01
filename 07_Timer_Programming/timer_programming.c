/*
 * ===========================================================================
 * File        : timer_programming.c
 * Description : Timer programming implementations for Electronics Engineers.
 *               Includes:
 *               1. Software Delay (imprecise CPU-blocking loops)
 *               2. Timer Delay (precise register polling)
 *               3. Stopwatch Logic (start, stop, split times)
 *               4. Digital Clock Logic (hour/minute/second calendar rollover)
 *               5. Timer Overflow handling (resolving register rollover)
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * Time  Complexity:
 *   - Software/Timer Delay: O(ms) blocking
 *   - Stopwatch/Clock Update: O(1)
 *   - Overflow tracking: O(1)
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* =========================================================================
 * SIMULATION REGISTER DEFINITIONS
 * ========================================================================= */

typedef struct {
    volatile uint32_t CR1;  /* Control Register 1 */
    volatile uint32_t PSC;  /* Prescaler */
    volatile uint32_t ARR;  /* Auto-Reload Register */
    volatile uint32_t CNT;  /* Counter Register */
    volatile uint32_t SR;   /* Status Register */
} TIM_TypeDef;

/* Simulated Timer 2 peripheral */
static TIM_TypeDef TIM2_Regs;
static TIM_TypeDef *const TIM2 = &TIM2_Regs;

/* Status Register Bit masks */
#define TIM_SR_UIF   (1U << 0)  /* Update Interrupt Flag (Overflow) */

/* System clock simulation constant */
#define SYSTEM_CLOCK_HZ  72000000UL /* 72 MHz clock */

/* =========================================================================
 * 1. SOFTWARE DELAY
 * Algorithm: Blocking loop that decrements a volatile variable.
 *            The compiler is prevented from optimizing this loop away.
 * Time Complexity: O(N) where N is number of loops.
 * Space Complexity: O(1).
 * ========================================================================= */

/**
 * @brief Software delay loop. Imprecise, blocks the CPU completely.
 * @param count Number of iterations.
 */
void software_delay(volatile uint32_t count)
{
    while (count > 0)
    {
        count--;
    }
}

/* =========================================================================
 * 2. TIMER DELAY (Hardware Polling)
 * Algorithm: Configure prescaler to divide clock to 1 MHz (1 us resolution).
 *            Load ARR with delay count. Clear count, enable timer, poll UIF flag.
 * Time Complexity: O(ticks) blocking.
 * Space Complexity: O(1).
 * ========================================================================= */

/**
 * @brief Initialize Hardware Timer simulation.
 * @param psc Prescaler value.
 */
void TIM2_Init(uint32_t psc)
{
    TIM2->PSC = psc;
    TIM2->ARR = 0xFFFFU; /* 16-bit timer maximum */
    TIM2->CNT = 0U;
    TIM2->SR &= ~TIM_SR_UIF;
}

/**
 * @brief Precise hardware polling delay using 1us timer ticks.
 * @param us Microseconds to delay.
 */
void delay_us(uint32_t us)
{
    /* Clear counter */
    TIM2->CNT = 0;
    TIM2->SR &= ~TIM_SR_UIF; /* Clear overflow flag */
    
    /* Wait until counter reaches the target microsecond value */
    while (TIM2->CNT < us)
    {
        /* Simulate counter increments (in hardware this is automatic) */
        TIM2->CNT++;
        
        /* Check if timer overflowed */
        if (TIM2->CNT >= TIM2->ARR)
        {
            TIM2->SR |= TIM_SR_UIF;
            break;
        }
    }
}

/**
 * @brief Delay for milliseconds.
 * @param ms Milliseconds to delay.
 */
void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
    {
        delay_us(1000);
    }
}

/* =========================================================================
 * 3. STOPWATCH LOGIC
 * Algorithm: Records start tick. Computes difference between current tick and
 *            start tick. Handles rollover of the clock ticks.
 * Time Complexity: O(1).
 * Space Complexity: O(1).
 * ========================================================================= */

typedef struct {
    uint32_t start_time;
    uint32_t stop_time;
    bool is_running;
} Stopwatch_t;

void stopwatch_start(Stopwatch_t *sw, uint32_t current_tick)
{
    sw->start_time = current_tick;
    sw->is_running = true;
}

void stopwatch_stop(Stopwatch_t *sw, uint32_t current_tick)
{
    if (sw->is_running)
    {
        sw->stop_time = current_tick;
        sw->is_running = false;
    }
}

uint32_t stopwatch_get_elapsed(const Stopwatch_t *sw, uint32_t current_tick)
{
    if (sw->is_running)
    {
        /* Handle counter rollover: current_tick < start_time */
        if (current_tick >= sw->start_time)
        {
            return current_tick - sw->start_time;
        }
        else
        {
            /* Rollover handling for 32-bit counter */
            return (0xFFFFFFFFU - sw->start_time) + current_tick + 1U;
        }
    }
    else
    {
        if (sw->stop_time >= sw->start_time)
        {
            return sw->stop_time - sw->start_time;
        }
        else
        {
            return (0xFFFFFFFFU - sw->start_time) + sw->stop_time + 1U;
        }
    }
}

/* =========================================================================
 * 4. DIGITAL CLOCK LOGIC
 * Algorithm: Increments seconds. Rollover to minutes at 60. Rollover to hours
 *            at 60. Rollover to days at 24.
 * Time Complexity: O(1).
 * Space Complexity: O(1).
 * ========================================================================= */

typedef struct {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
} DigitalClock_t;

/**
 * @brief Update clock by one second.
 * @param clock Pointer to clock structure.
 * @return true if day rollover occurred, false otherwise.
 */
bool clock_tick(DigitalClock_t *clock)
{
    bool day_rollover = false;
    clock->seconds++;
    if (clock->seconds >= 60)
    {
        clock->seconds = 0;
        clock->minutes++;
        if (clock->minutes >= 60)
        {
            clock->minutes = 0;
            clock->hours++;
            if (clock->hours >= 24)
            {
                clock->hours = 0;
                day_rollover = true;
            }
        }
    }
    return day_rollover;
}

/* =========================================================================
 * 5. TIMER OVERFLOW TRACKING
 * Algorithm: When 16-bit counter overflows, an interrupt flags the rollover.
 *            The software maintains a high-resolution 32-bit or 64-bit value:
 *            total_ticks = (overflow_count * ARR) + current_CNT
 * Time Complexity: O(1).
 * Space Complexity: O(1).
 * ========================================================================= */

typedef struct {
    uint32_t overflow_count;
    uint16_t auto_reload;
} HighResTimer_t;

void timer_handle_overflow(HighResTimer_t *timer)
{
    timer->overflow_count++;
}

uint64_t timer_get_total_ticks(const HighResTimer_t *timer, uint16_t current_cnt)
{
    return ((uint64_t)timer->overflow_count * timer->auto_reload) + current_cnt;
}

/* =========================================================================
 * MAIN FUNCTIONS & TESTS
 * ========================================================================= */

int main(void)
{
    printf("=== EMBEDDED C TIMERS PROGRAMMING ===\n\n");

    /* 1. Software vs Hardware delay */
    printf("--- Delay Types ---\n");
    printf("Executing Software Delay (10,000,000 counts)...\n");
    software_delay(10000000U);
    printf("Software Delay finished.\n\n");

    /* Init simulated timer register for 1us ticks */
    /* Prescaler = System Clock / 1,000,000 - 1 = 72 - 1 = 71 */
    TIM2_Init(71);
    printf("Executing precise Timer Delay (500 ms)... \n");
    delay_ms(500);
    printf("Timer Delay finished.\n\n");

    /* 2. Stopwatch Logic Demonstration */
    printf("--- Stopwatch Demonstration ---\n");
    Stopwatch_t sw = {0};
    uint32_t current_time_ms = 1000;
    
    stopwatch_start(&sw, current_time_ms);
    printf("Stopwatch started at %u ms\n", current_time_ms);

    /* Simulate elapsed time */
    current_time_ms += 15340; /* 15.34 seconds */
    printf("Elapsed: %.3f seconds\n", (float)stopwatch_get_elapsed(&sw, current_time_ms) / 1000.0f);

    current_time_ms += 30372; /* 30.372 seconds */
    stopwatch_stop(&sw, current_time_ms);
    printf("Stopwatch stopped at %u ms\n", current_time_ms);
    printf("Final Elapsed Time: %.3f seconds\n\n", (float)stopwatch_get_elapsed(&sw, current_time_ms) / 1000.0f);

    /* 3. Digital Clock Logic Demonstration */
    printf("--- Digital Clock Rollover Demonstration ---\n");
    DigitalClock_t my_clock = {23, 59, 57};
    for (int i = 0; i < 5; i++)
    {
        printf("Clock: %02d:%02d:%02d\n", my_clock.hours, my_clock.minutes, my_clock.seconds);
        bool rollover = clock_tick(&my_clock);
        if (rollover)
        {
            printf("  [Event: Day Rollover occurred!]\n");
        }
    }
    printf("\n");

    /* 4. Timer Overflow Demonstration */
    printf("--- Timer Overflow Demonstration ---\n");
    HighResTimer_t hr_timer = {0, 65536}; /* 16-bit register rollover at 65536 */
    
    uint16_t current_counter_val = 65530;
    printf("Current CNT register value: %u\n", current_counter_val);
    printf("Total Ticks calculated: %llu\n", timer_get_total_ticks(&hr_timer, current_counter_val));

    /* Simulate overflow event */
    timer_handle_overflow(&hr_timer);
    current_counter_val = 10;
    printf("Overflow occurred! Simulated CNT reset to: %u\n", current_counter_val);
    printf("Total Ticks calculated: %llu\n", timer_get_total_ticks(&hr_timer, current_counter_val));

    return 0;
}
