/*
 * ===========================================================================
 * File        : interrupts_programming.c
 * Description : Complete Interrupt programming reference for Embedded C.
 *               Covers: ISR design principles, NVIC, external interrupts,
 *               button interrupt with debounce, timer interrupt,
 *               interrupt priority, and critical section protection.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * Interrupt Fundamentals:
 *   - ISR (Interrupt Service Routine) is a function called by hardware
 *   - ISR should be SHORT and FAST — keep critical code in main loop
 *   - Use volatile for variables shared between ISR and main
 *   - Never use blocking calls (delay, printf) inside ISR
 *   - Use flags and ring buffers to communicate ISR → main
 *
 * ARM Cortex-M NVIC:
 *   - NVIC: Nested Vectored Interrupt Controller
 *   - Priority: 0 = highest, 15 = lowest (configurable)
 *   - Preemption: higher priority ISR can interrupt lower priority ISR
 *   - Vector table: array of function pointers at address 0x00000000
 *
 * Critical Section (disable/enable interrupts):
 *   __disable_irq() / __enable_irq() on ARM Cortex-M
 *   cli() / sei() on AVR
 *
 * Time  Complexity: O(1) for ISR handlers
 * Space Complexity: O(1) — ISR should use minimal stack
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* =========================================================================
 * INTERRUPT SIMULATION INFRASTRUCTURE
 * ========================================================================= */

/* Simulated interrupt flags (volatile — shared between ISR and main) */
static volatile uint8_t  g_timer_tick_flag   = 0U;  /* Set by timer ISR */
static volatile uint8_t  g_button_flag       = 0U;  /* Set by EXTI ISR */
static volatile uint8_t  g_uart_rx_flag      = 0U;  /* Set by UART ISR */
static volatile uint32_t g_tick_count        = 0U;  /* Millisecond counter */
static volatile uint32_t g_button_press_count = 0U; /* Button press counter */
static volatile uint8_t  g_uart_rx_byte      = 0U;  /* Last received byte */

/* Critical section simulation */
static volatile uint8_t  g_irq_disabled = 0U;

/* =========================================================================
 * SIMULATED ISR DISPATCH
 * In a real embedded system, ISRs are defined in the vector table
 * and have specific names matching the MCU's exception table.
 * ========================================================================= */

/* =========================================================================
 * SECTION 1: TIMER INTERRUPT
 * SysTick is the system timer on ARM Cortex-M — generates tick every 1ms.
 * Used as: RTOS tick, software delay, timeout management.
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * ISR: SysTick_Handler
 * Description: Called every 1ms by the SysTick timer.
 *              CRITICAL RULES for ISRs:
 *              1. Must be as SHORT as possible
 *              2. Never call blocking functions (delay, malloc, printf)
 *              3. Only set flags for main loop to process
 *              4. Use volatile for shared variables
 *              5. Always clear interrupt flag (if hardware requires it)
 *
 * Signature in CMSIS: void SysTick_Handler(void)
 * ------------------------------------------------------------------------- */
void SysTick_Handler_Sim(void)
{
    /* -----------------------------------------------------------------------
     * This function executes in INTERRUPT CONTEXT — keep it minimal!
     * ----------------------------------------------------------------------- */

    g_tick_count++;           /* Increment system tick counter */
    g_timer_tick_flag = 1U;   /* Signal to main loop that tick occurred */

    /* Example: Debounce counter (decremented each tick if active) */
    /* Example: Watchdog refresh trigger */
    /* Example: RTOS context switch trigger */
}

/* -------------------------------------------------------------------------
 * Function: HAL_GetTick
 * Description: Returns current system tick count (milliseconds).
 *              This is the standard function in STM32 HAL / CMSIS.
 * Returns    : tick count since startup (ms)
 * ------------------------------------------------------------------------- */
uint32_t HAL_GetTick(void)
{
    return g_tick_count;
}

/* -------------------------------------------------------------------------
 * Function: HAL_Delay
 * Description: Blocking delay using SysTick timer.
 *              In real code: polls tick counter until delay expires.
 *              NOTE: This blocks the CPU — use RTOS delays for non-blocking.
 * Parameters : ms - delay in milliseconds
 * ------------------------------------------------------------------------- */
void HAL_Delay(uint32_t ms)
{
    /* Simulate delay by advancing tick counter */
    uint32_t start = g_tick_count;
    while ((g_tick_count - start) < ms)
    {
        SysTick_Handler_Sim();  /* In real code: waits for ISR to fire */
    }
    printf("[Delayed %u ms, current tick=%u]\n", ms, g_tick_count);
}

/* =========================================================================
 * SECTION 2: EXTERNAL INTERRUPT (EXTI) — Button Interrupt
 * External interrupts trigger on GPIO pin state changes.
 * Used for: push buttons, encoders, sensor output pulses.
 * ========================================================================= */

#define BUTTON_PIN         13U  /* GPIOC Pin 13 on Nucleo */
#define DEBOUNCE_TICKS     20U  /* 20ms debounce via tick counter */

static volatile uint32_t g_last_press_tick = 0U;  /* For debounce in ISR */

/* -------------------------------------------------------------------------
 * ISR: EXTI15_10_IRQHandler
 * Description: Called when GPIO Pin 13 changes state (button press).
 *              This covers EXTI lines 10–15 on STM32.
 *
 *              ISR Design Pattern:
 *              1. Check which EXTI line triggered
 *              2. Clear the pending flag
 *              3. Set a flag for main loop
 *              4. Exit ISR immediately
 * ------------------------------------------------------------------------- */
void EXTI15_10_IRQHandler_Sim(uint8_t simulated_pin_state)
{
    /* Step 1: Check if interrupt came from pin 13 */
    /* In real code: if (EXTI->PR & (1U << 13U)) */

    /* Step 2: Clear pending interrupt flag (MUST do before processing!) */
    /* In real code: EXTI->PR |= (1U << 13U);  (write 1 to clear) */

    /* Step 3: Software debounce — ignore bounces within 20ms */
    uint32_t current_tick = g_tick_count;
    if ((current_tick - g_last_press_tick) >= DEBOUNCE_TICKS)
    {
        /* Step 4: Valid press — set flag for main loop */
        if (simulated_pin_state == 0U)  /* Active LOW button pressed */
        {
            g_button_flag = 1U;
            g_button_press_count++;
            g_last_press_tick = current_tick;
        }
    }
    /* else: bounce within debounce window — ignore */
}

/* =========================================================================
 * SECTION 3: UART RECEIVE INTERRUPT
 * ========================================================================= */

/* UART RX Ring Buffer (interrupt-safe) */
#define UART_RX_BUF_SIZE    64U

typedef struct {
    volatile uint8_t  buf[UART_RX_BUF_SIZE];
    volatile uint8_t  head;
    volatile uint8_t  tail;
    volatile uint8_t  count;
    volatile uint32_t overflow_count;
} IRQ_RingBuf_t;

static IRQ_RingBuf_t uart_irq_buf;

/* -------------------------------------------------------------------------
 * ISR: USART1_IRQHandler
 * Description: Called when UART receives a byte.
 *              Reads DR register and pushes to ring buffer.
 *              Main loop reads from ring buffer asynchronously.
 * ------------------------------------------------------------------------- */
void USART1_IRQHandler_Sim(uint8_t received_byte)
{
    /* In real code: check RXNE flag before reading DR */
    /* if (USART1->SR & USART_SR_RXNE) { received_byte = USART1->DR; } */

    /* Push to ring buffer */
    if (uart_irq_buf.count < UART_RX_BUF_SIZE)
    {
        uart_irq_buf.buf[uart_irq_buf.head] = received_byte;
        uart_irq_buf.head = (uart_irq_buf.head + 1U) % UART_RX_BUF_SIZE;
        uart_irq_buf.count++;

        g_uart_rx_flag  = 1U;
        g_uart_rx_byte  = received_byte;
    }
    else
    {
        uart_irq_buf.overflow_count++;  /* Count buffer overflows */
    }

    /* Note: Reading DR automatically clears RXNE on most MCUs */
}

/* =========================================================================
 * SECTION 4: NVIC PRIORITY CONFIGURATION
 * ========================================================================= */

/* NVIC Priority Groups (STM32/ARM Cortex-M4) */
typedef enum {
    NVIC_PRIORITY_GROUP_0 = 0x00000007U,  /* 0 bits preemption, 4 bits sub */
    NVIC_PRIORITY_GROUP_1 = 0x00000006U,  /* 1 bit  preemption, 3 bits sub */
    NVIC_PRIORITY_GROUP_2 = 0x00000005U,  /* 2 bits preemption, 2 bits sub */
    NVIC_PRIORITY_GROUP_3 = 0x00000004U,  /* 3 bits preemption, 1 bit  sub */
    NVIC_PRIORITY_GROUP_4 = 0x00000003U   /* 4 bits preemption, 0 bits sub */
} NVIC_PriorityGroup_t;

/* IRQ numbers (simplified simulation) */
typedef enum {
    IRQ_SysTick    = -1,  /* ARM Cortex-M SysTick */
    IRQ_USART1     =  37, /* USART1 interrupt */
    IRQ_EXTI_13    =  40, /* EXTI Line 15-10 */
    IRQ_TIM2       =  28, /* TIM2 interrupt */
    IRQ_DMA1_CH1   =  11, /* DMA1 Channel 1 */
    IRQ_ADC         = 18   /* ADC1/2/3 */
} IRQ_Number_t;

typedef struct {
    IRQ_Number_t  irq;
    uint8_t       preempt_priority;  /* Lower = higher priority */
    uint8_t       sub_priority;
    const char   *name;
} IRQ_Config_t;

void NVIC_Configure_Print(const IRQ_Config_t *configs, uint8_t count)
{
    printf("NVIC Priority Configuration:\n");
    printf("%-20s  %-10s  %-8s  %-10s\n",
           "IRQ Name", "IRQ#", "Preempt", "Sub");
    printf("%-20s  %-10s  %-8s  %-10s\n",
           "--------", "----", "-------", "---");

    for (uint8_t i = 0U; i < count; i++)
    {
        printf("%-20s  %-10d  %-8u  %-10u\n",
               configs[i].name,
               configs[i].irq,
               configs[i].preempt_priority,
               configs[i].sub_priority);
    }
}

/* =========================================================================
 * SECTION 5: CRITICAL SECTION
 * Critical sections protect shared resources from race conditions.
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Simulated atomic access for critical sections.
 * On ARM Cortex-M: __disable_irq() / __enable_irq()
 * Or: use LDREX/STREX for atomic operations.
 * Or: use RTOS mutexes/semaphores for multi-task environments.
 * ------------------------------------------------------------------------- */

#define ENTER_CRITICAL()  do { g_irq_disabled = 1U; /* __disable_irq() */ } while(0)
#define EXIT_CRITICAL()   do { g_irq_disabled = 0U; /* __enable_irq()  */ } while(0)

/* Shared resource (protected by critical section) */
static uint32_t g_shared_counter = 0U;

void increment_counter_safe(void)
{
    ENTER_CRITICAL();     /* Disable interrupts */
    g_shared_counter++;   /* Atomic (protected) operation */
    EXIT_CRITICAL();      /* Re-enable interrupts */
}

/* =========================================================================
 * SECTION 6: ISR VECTOR TABLE (ARM Cortex-M Style)
 * The vector table contains function pointers for all interrupts.
 * ========================================================================= */

typedef void (*ISR_Handler_t)(void);

/* Simplified vector table simulation */
typedef struct {
    uint8_t       irq_num;
    const char   *irq_name;
    ISR_Handler_t handler;
    uint8_t       priority;
} VectorEntry_t;

/* ISR stubs for demonstration */
static void SysTick_ISR(void)  { SysTick_Handler_Sim(); }
static void UART_ISR(void)     { USART1_IRQHandler_Sim(0x41U); }  /* Simulate 'A' */
static void Button_ISR(void)   { EXTI15_10_IRQHandler_Sim(0U); }  /* Simulate press */
static void Timer_ISR(void)    { g_timer_tick_flag = 1U; }

static const VectorEntry_t vector_table[] = {
    {0U,  "SysTick",   SysTick_ISR, 0U},
    {1U,  "USART1",    UART_ISR,    3U},
    {2U,  "EXTI15_10", Button_ISR,  5U},
    {3U,  "TIM2",      Timer_ISR,   2U},
};

void print_vector_table(void)
{
    printf("\nISR Vector Table:\n");
    printf("%-5s  %-15s  %-20s  %-8s\n",
           "IRQ", "Name", "Handler Address", "Priority");
    printf("%-5s  %-15s  %-20s  %-8s\n",
           "---", "----", "---------------", "--------");

    for (uint8_t i = 0U; i < 4U; i++)
    {
        printf("%-5u  %-15s  %-20p  %-8u\n",
               vector_table[i].irq_num,
               vector_table[i].irq_name,
               (void *)vector_table[i].handler,
               vector_table[i].priority);
    }
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    printf("=== INTERRUPT PROGRAMMING DEMONSTRATION ===\n\n");

    /* --- NVIC Priority Setup --- */
    printf("=== NVIC PRIORITY CONFIGURATION ===\n");
    const IRQ_Config_t irq_configs[] = {
        {IRQ_SysTick,  0U, 0U, "SysTick"},
        {IRQ_TIM2,     1U, 0U, "TIM2"},
        {IRQ_USART1,   2U, 0U, "USART1"},
        {IRQ_EXTI_13,  3U, 0U, "EXTI_Button"},
        {IRQ_DMA1_CH1, 0U, 1U, "DMA1_Ch1"},
    };
    NVIC_Configure_Print(irq_configs, 5U);

    /* --- Timer Interrupt Demo --- */
    printf("\n=== TIMER INTERRUPT (SysTick) ===\n");
    printf("Simulating 10 SysTick interrupts (10ms):\n");
    for (uint8_t i = 0U; i < 10U; i++)
    {
        SysTick_Handler_Sim();
        if (g_timer_tick_flag)
        {
            printf("  Tick %u — g_tick_count = %u ms\n", i, g_tick_count);
            g_timer_tick_flag = 0U;
        }
    }

    /* --- HAL_Delay using SysTick --- */
    printf("\n--- HAL_Delay Example ---\n");
    HAL_Delay(50U);
    printf("After HAL_Delay(50): tick = %u\n", g_tick_count);

    /* --- External Interrupt (Button) --- */
    printf("\n=== EXTERNAL INTERRUPT (Button) ===\n");
    printf("Simulating button presses:\n");

    /* Advance tick to simulate timing */
    for (uint8_t t = 0U; t < 30U; t++) SysTick_Handler_Sim();

    EXTI15_10_IRQHandler_Sim(0U);  /* Valid press */
    printf("After press 1: button_count = %u\n", g_button_press_count);

    /* Bounce within 20ms — should be ignored */
    EXTI15_10_IRQHandler_Sim(0U);
    printf("After bounce:  button_count = %u (same — bounced ignored)\n",
           g_button_press_count);

    /* Advance 25ms before next press */
    for (uint8_t t = 0U; t < 25U; t++) SysTick_Handler_Sim();
    EXTI15_10_IRQHandler_Sim(0U);  /* Valid press */
    printf("After press 2: button_count = %u\n", g_button_press_count);

    /* Main loop processing button event */
    if (g_button_flag)
    {
        printf("Main loop: processing button event (press #%u)\n",
               g_button_press_count);
        g_button_flag = 0U;  /* Clear flag */
    }

    /* --- UART RX Interrupt --- */
    printf("\n=== UART RX INTERRUPT ===\n");
    const char *sim_rx = "HELLO";
    printf("Simulating UART receive: '%s'\n", sim_rx);

    for (uint8_t i = 0U; i < 5U; i++)
    {
        USART1_IRQHandler_Sim((uint8_t)sim_rx[i]);
    }

    printf("Ring buffer count: %u\n", uart_irq_buf.count);
    printf("Reading from buffer: ");
    while (uart_irq_buf.count > 0U)
    {
        uint8_t byte = uart_irq_buf.buf[uart_irq_buf.tail];
        uart_irq_buf.tail = (uart_irq_buf.tail + 1U) % UART_RX_BUF_SIZE;
        uart_irq_buf.count--;
        printf("%c", byte);
    }
    printf("\n");

    /* --- Critical Section --- */
    printf("\n=== CRITICAL SECTION ===\n");
    printf("Incrementing shared counter safely:\n");
    for (uint8_t i = 0U; i < 5U; i++)
    {
        increment_counter_safe();
    }
    printf("Shared counter = %u\n", g_shared_counter);

    /* --- Vector Table --- */
    print_vector_table();

    /* --- ISR Design Rules Summary --- */
    printf("\n=== ISR DESIGN RULES ===\n");
    printf("1. KEEP ISRs SHORT — only set flags, read data, clear hardware flags\n");
    printf("2. USE volatile for ALL ISR-shared variables\n");
    printf("3. NEVER use printf(), malloc(), or blocking calls in ISR\n");
    printf("4. PROTECT shared resources with critical sections\n");
    printf("5. CLEAR interrupt pending flags before processing\n");
    printf("6. SET correct NVIC priority — higher priority ISR can preempt lower\n");
    printf("7. USE ring buffers for ISR-to-main data transfer\n");
    printf("8. AVOID long computations in ISR — use DMA instead\n");

    return 0;
}
