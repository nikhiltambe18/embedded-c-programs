/*
 * ===========================================================================
 * File        : embedded_c_basics.c
 * Description : Complete Embedded C keywords and constructs reference.
 *               Demonstrates volatile, const, static, extern, inline,
 *               macros, conditional compilation, memory-mapped registers,
 *               infinite loop, and delay functions with embedded context.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * This is the file interviewers use to assess whether you TRULY understand
 * embedded programming vs generic C programming.
 *
 * Time  Complexity: O(1) for most examples
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* =========================================================================
 * SECTION 1: MACROS — The Embedded Programmer's Tool
 *
 * Macros are preprocessor substitutions — no runtime overhead, no type safety.
 * In embedded, used for: constants, register addresses, bit manipulation,
 * assertion checks, and conditional compilation.
 * ========================================================================= */

/* --- Constant Macros --- */
#define MCU_CLOCK_HZ        72000000UL  /* 72 MHz — use UL suffix for large values */
#define UART_BAUD_RATE      9600U
#define ADC_RESOLUTION_BITS 12U
#define ADC_MAX_VALUE       ((1U << ADC_RESOLUTION_BITS) - 1U)  /* 4095 */
#define VREF_MV             3300U       /* Reference voltage in millivolts */

/* --- Function-like Macros --- */
/* ALWAYS parenthesize arguments and result to avoid operator precedence bugs */
#define MAX(a, b)           (((a) > (b)) ? (a) : (b))
#define MIN(a, b)           (((a) < (b)) ? (a) : (b))
#define ABS(x)              (((x) >= 0) ? (x) : -(x))
#define CLAMP(x, lo, hi)    (MAX((lo), MIN((x), (hi))))

/* --- Bit Manipulation Macros (Production Grade) --- */
#define BIT(n)              (1U << (n))
#define SET_BIT(reg, n)     ((reg) |=  BIT(n))
#define CLR_BIT(reg, n)     ((reg) &= ~BIT(n))
#define TOG_BIT(reg, n)     ((reg) ^=  BIT(n))
#define READ_BIT(reg, n)    (((reg) >> (n)) & 1U)

/* --- Array Size Macro (safer than sizeof/sizeof without parens) --- */
#define ARRAY_SIZE(arr)     (sizeof(arr) / sizeof((arr)[0]))

/* --- ADC to Voltage Conversion Macro --- */
#define ADC_TO_MV(raw)      (((raw) * VREF_MV) / ADC_MAX_VALUE)

/* --- Debug Assert Macro (disabled in release builds) --- */
#ifdef DEBUG
    #define ASSERT(cond)    do { \
        if (!(cond)) { \
            printf("ASSERT FAIL: %s | %s:%d\n", #cond, __FILE__, __LINE__); \
        } \
    } while (0)
#else
    #define ASSERT(cond)    ((void)0)  /* Completely compiled out in release */
#endif

/* --- Macro side effect DANGER demonstration --- */
/* BAD:  #define SQUARE(x)  (x*x)        — side effect with x++ */
/* GOOD: #define SQUARE(x)  ((x)*(x))    — still has side effect with x++ */
/* BEST: use inline function for type safety */
#define SQUARE_MACRO(x)     ((x) * (x))

static inline int32_t square_inline(int32_t x)
{
    return x * x;  /* No side effect — argument evaluated ONCE */
}

void section_macros(void)
{
    printf("=== SECTION 1: MACROS ===\n\n");

    printf("MCU Clock   : %lu Hz\n", MCU_CLOCK_HZ);
    printf("UART Baud   : %u bps\n", UART_BAUD_RATE);
    printf("ADC Max     : %u (12-bit)\n", ADC_MAX_VALUE);

    /* ADC conversion */
    uint32_t adc_raw = 2048U;
    printf("ADC Raw     : %u → %u mV\n", adc_raw, ADC_TO_MV(adc_raw));

    /* Function-like macros */
    printf("\nMAX(3, 7)   = %d\n", MAX(3, 7));
    printf("MIN(3, 7)   = %d\n", MIN(3, 7));
    printf("ABS(-15)    = %d\n", ABS(-15));
    printf("CLAMP(150, 0, 100) = %d\n", CLAMP(150, 0, 100));

    /* Side effect demonstration */
    int32_t a = 3;
    printf("\nMacro SQUARE(a++) where a=3: %d, a after=%d\n",
           SQUARE_MACRO(a++), a);  /* a evaluated twice: 3*4=12, a becomes 5! */

    a = 3;
    printf("Inline square_inline(a++) where a=3: %d, a after=%d\n",
           square_inline(a++), a);  /* a evaluated once: 3*3=9, a becomes 4 */

    printf("\nBit Macros (register simulation):\n");
    uint32_t reg = 0x00000000U;
    SET_BIT(reg, 5);
    printf("After SET_BIT 5 : 0x%08X\n", reg);
    SET_BIT(reg, 13);
    printf("After SET_BIT 13: 0x%08X\n", reg);
    CLR_BIT(reg, 5);
    printf("After CLR_BIT 5 : 0x%08X\n", reg);
    printf("READ_BIT 13     : %u\n", READ_BIT(reg, 13));
}

/* =========================================================================
 * SECTION 2: VOLATILE KEYWORD
 *
 * 'volatile' tells the compiler: "DO NOT optimize reads/writes to this variable.
 * Its value can change outside the program's control."
 *
 * WHEN TO USE volatile IN EMBEDDED:
 *   1. Hardware registers (always!)
 *   2. Variables shared between ISR and main code
 *   3. Variables modified by DMA
 *   4. Variables in multi-core/multi-processor systems
 *   5. Delay loops (prevent compiler from removing them)
 *
 * WHAT HAPPENS WITHOUT volatile:
 *   The compiler reads the variable once into a CPU register and uses that
 *   cached value — it NEVER re-reads from memory. If hardware changes the
 *   register, your code never sees the update.
 * ========================================================================= */

/* Simulated hardware register (would be at a fixed memory address on MCU) */
static volatile uint32_t TIMER_COUNTER = 0U;  /* Modified by timer ISR */
static volatile uint8_t  uart_rx_flag  = 0U;  /* Set by UART ISR */
static volatile uint8_t  uart_rx_data  = 0U;  /* Set by UART ISR */

/* Simulated ISR (Interrupt Service Routine) */
void UART_IRQHandler(void)
{
    /* In real code: triggered by hardware interrupt */
    uart_rx_data = 0x41U;  /* Simulated received byte: 'A' */
    uart_rx_flag = 1U;     /* Signal to main loop that data arrived */
}

void section_volatile(void)
{
    printf("\n=== SECTION 2: VOLATILE KEYWORD ===\n\n");

    printf("volatile uint32_t: Hardware register — must re-read every access\n");
    printf("volatile uint8_t : ISR shared flag — always read from memory\n\n");

    /* Show how volatile prevents optimization */
    printf("Without volatile: compiler may cache register value in CPU register.\n");
    printf("  while (STATUS_REG == 0) {} — compiler might loop forever!\n\n");
    printf("With volatile: compiler re-reads from actual memory address.\n");
    printf("  while (*((volatile uint32_t *)REG_ADDR) == 0) {} — correct!\n\n");

    /* Simulate ISR communication pattern */
    UART_IRQHandler();  /* Simulated interrupt */

    /* Main loop checking volatile flag */
    if (uart_rx_flag != 0U)
    {
        printf("Data received: 0x%02X = '%c'\n", uart_rx_data, uart_rx_data);
        uart_rx_flag = 0U;  /* Clear flag */
    }

    /* volatile in practice: hardware register pointer */
    uint32_t fake_hw_reg = 0x00000000U;
    volatile uint32_t *hw_reg_ptr = &fake_hw_reg;  /* volatile pointer */

    *hw_reg_ptr = 0x12345678U;  /* Write to "hardware" */
    printf("Hardware register read: 0x%08X\n", *hw_reg_ptr);  /* Always re-read */
}

/* =========================================================================
 * SECTION 3: CONST KEYWORD
 *
 * 'const' declares a variable as read-only. In embedded:
 *   - const global/static → stored in FLASH (ROM) — saves RAM
 *   - const pointer → prevents accidental modification of read-only data
 *   - const function parameter → documents that function won't modify argument
 * ========================================================================= */

/* const arrays in Flash — Zero RAM usage for these lookup tables */
static const uint16_t SINE_LUT[8] = {
    0,    /* sin(0°)   = 0.000 * 1000 */
    707,  /* sin(45°)  = 0.707 * 1000 */
    1000, /* sin(90°)  = 1.000 * 1000 */
    707,  /* sin(135°) = 0.707 * 1000 */
    0,    /* sin(180°) = 0.000 * 1000 */
    707,  /* sin(225°) =-0.707 * 1000 (simplified positive) */
    1000, /* sin(270°) =-1.000 * 1000 (simplified positive) */
    707   /* sin(315°) =-0.707 * 1000 (simplified positive) */
};

static const char *const MONTH_NAMES[] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

void section_const(void)
{
    printf("\n=== SECTION 3: CONST KEYWORD ===\n\n");

    printf("Sine LUT (stored in Flash/ROM):\n");
    for (uint8_t i = 0U; i < ARRAY_SIZE(SINE_LUT); i++)
    {
        printf("  sin(%3u°) = %c0.%03u\n",
               (uint16_t)(i * 45U),
               (i >= 4U) ? '-' : '+',
               SINE_LUT[i]);
    }

    printf("\nMonths (const string table in Flash):\n");
    for (uint8_t i = 0U; i < 12U; i++)
    {
        printf("  %2u: %s\n", i+1U, MONTH_NAMES[i]);
    }

    /* const vs #define for constants */
    printf("\nconst vs #define:\n");
    printf("  #define: no type, no scope, processed by preprocessor\n");
    printf("  const:   typed, scoped, debuggable, compiler error on modify\n");
    printf("  Embedded preference: const for typed constants, #define for macros\n");
}

/* =========================================================================
 * SECTION 4: STATIC KEYWORD
 *
 * Two uses of 'static':
 *   1. static local variable: lives in BSS/Data (not stack), persists across calls
 *   2. static global/function: limits visibility to current translation unit (.c file)
 * ========================================================================= */

/* Static local: count how many times a function is called */
uint32_t get_call_count(void)
{
    static uint32_t call_count = 0U;  /* Initialized once, persistent */
    call_count++;
    return call_count;
}

/* Static global: module-private state (cannot be accessed from other .c files) */
static uint32_t module_error_count = 0U;

/* Static function: implementation detail — not visible outside this file */
static void increment_error_count(void)
{
    module_error_count++;
}

void section_static(void)
{
    printf("\n=== SECTION 4: STATIC KEYWORD ===\n\n");

    printf("Static local (persistent call counter):\n");
    for (uint8_t i = 0U; i < 5U; i++)
    {
        printf("  Call #%u: count = %u\n", i+1U, get_call_count());
    }

    increment_error_count();
    increment_error_count();
    printf("\nStatic global (module-private): error_count = %u\n",
           module_error_count);

    printf("\nStatic in embedded:\n");
    printf("  static local   → BSS/Data section (not stack) — stack safe!\n");
    printf("  static global  → module encapsulation (like 'private' in C++)\n");
    printf("  static function→ internal implementation, reduces symbol table\n");
}

/* =========================================================================
 * SECTION 5: INLINE FUNCTIONS
 *
 * inline tells compiler to insert function body at call site.
 * Eliminates function call overhead (push args, jump, pop) — critical for
 * time-sensitive operations like bit manipulation in ISRs.
 * ========================================================================= */

static inline uint32_t clz_software(uint32_t x)
{
    /* Count Leading Zeros — used in FreeRTOS task scheduler */
    uint32_t count = 0U;
    if (x == 0U) return 32U;
    while ((x & 0x80000000U) == 0U) { count++; x <<= 1U; }
    return count;
}

static inline uint32_t ms_to_ticks(uint32_t ms, uint32_t tick_freq_hz)
{
    /* Convert milliseconds to RTOS tick count */
    return (ms * tick_freq_hz) / 1000U;
}

static inline uint32_t adc_to_celsius(uint16_t adc_val)
{
    /* LM35 temperature sensor: 10mV/°C, 3.3V ref, 12-bit ADC */
    /* Temp(°C) = (ADC * 3300) / 4095 / 10 */
    return ((uint32_t)adc_val * 3300U) / (4095U * 10U);
}

void section_inline(void)
{
    printf("\n=== SECTION 5: INLINE FUNCTIONS ===\n\n");

    printf("clz_software(0x00F00000) = %u leading zeros\n", clz_software(0x00F00000U));
    printf("clz_software(0x80000000) = %u leading zeros\n", clz_software(0x80000000U));
    printf("clz_software(0x00000001) = %u leading zeros\n", clz_software(0x00000001U));

    printf("\nms_to_ticks(100ms, 1000Hz) = %u ticks\n", ms_to_ticks(100U, 1000U));
    printf("ms_to_ticks(250ms, 1000Hz) = %u ticks\n", ms_to_ticks(250U, 1000U));

    printf("\nadc_to_celsius(ADC=1241) = %u°C\n", adc_to_celsius(1241U));
    printf("adc_to_celsius(ADC=2482) = %u°C\n", adc_to_celsius(2482U));
}

/* =========================================================================
 * SECTION 6: CONDITIONAL COMPILATION
 * Used for: debug/release builds, platform-specific code, feature flags
 * ========================================================================= */

/* Platform target — typically defined via compiler flags: -DSTM32F4 */
#define PLATFORM_STM32F4  1

#ifdef PLATFORM_STM32F4
    #define FLASH_SIZE_KB   512U
    #define RAM_SIZE_KB     192U
    #define CPU_FREQ_MHZ    168U
    #define PLATFORM_NAME   "STM32F4"
#elif defined(PLATFORM_NXP_S32K)
    #define FLASH_SIZE_KB   1024U
    #define RAM_SIZE_KB     128U
    #define CPU_FREQ_MHZ    112U
    #define PLATFORM_NAME   "NXP S32K144"
#else
    #define FLASH_SIZE_KB   256U
    #define RAM_SIZE_KB     64U
    #define CPU_FREQ_MHZ    72U
    #define PLATFORM_NAME   "Generic MCU"
#endif

#define FIRMWARE_VERSION_MAJOR  1U
#define FIRMWARE_VERSION_MINOR  2U
#define FIRMWARE_VERSION_PATCH  5U

void section_conditional_compilation(void)
{
    printf("\n=== SECTION 6: CONDITIONAL COMPILATION ===\n\n");

    printf("Platform     : %s\n", PLATFORM_NAME);
    printf("Flash        : %u KB\n", FLASH_SIZE_KB);
    printf("RAM          : %u KB\n", RAM_SIZE_KB);
    printf("CPU Freq     : %u MHz\n", CPU_FREQ_MHZ);
    printf("FW Version   : v%u.%u.%u\n",
           FIRMWARE_VERSION_MAJOR,
           FIRMWARE_VERSION_MINOR,
           FIRMWARE_VERSION_PATCH);

    /* Build type */
#ifdef DEBUG
    printf("Build Type   : DEBUG\n");
    printf("Optimization : -O0 (no optimization)\n");
#else
    printf("Build Type   : RELEASE\n");
    printf("Optimization : -Os (size optimized)\n");
#endif

    /* Stringification */
    printf("\nCompilation date  : %s\n", __DATE__);
    printf("Compilation time  : %s\n", __TIME__);
    printf("Compiler          : GCC " __VERSION__ "\n");
    printf("C Standard        : %ldL\n", (long)__STDC_VERSION__);
}

/* =========================================================================
 * SECTION 7: MEMORY-MAPPED REGISTERS
 * In embedded systems, every peripheral is accessed through specific memory
 * addresses. The CPU reads/writes these addresses to control hardware.
 * ========================================================================= */

/* Simulated MCU Memory Map (STM32F4 style) */
#define PERIPH_BASE     0x40000000UL
#define AHB1_BASE       (PERIPH_BASE + 0x00020000UL)
#define GPIOA_BASE      (AHB1_BASE   + 0x00000000UL)
#define GPIOB_BASE      (AHB1_BASE   + 0x00000400UL)
#define RCC_BASE        (AHB1_BASE   + 0x00003800UL)

/* Register offset definitions */
#define GPIO_MODER_OFFSET  0x00UL
#define GPIO_ODR_OFFSET    0x14UL
#define GPIO_IDR_OFFSET    0x10UL
#define RCC_AHB1ENR_OFFSET 0x30UL

/* Pointer to memory-mapped register (simulation with local var) */
static uint32_t sim_gpio_moder = 0U;
static uint32_t sim_gpio_odr   = 0U;

#define SIM_GPIOA_MODER  (*((volatile uint32_t *)&sim_gpio_moder))
#define SIM_GPIOA_ODR    (*((volatile uint32_t *)&sim_gpio_odr))

void section_memory_mapped(void)
{
    printf("\n=== SECTION 7: MEMORY-MAPPED REGISTERS ===\n\n");

    printf("MCU Peripheral Memory Map:\n");
    printf("  PERIPH_BASE  : 0x%08lX\n", PERIPH_BASE);
    printf("  GPIOA_BASE   : 0x%08lX\n", GPIOA_BASE);
    printf("  GPIOB_BASE   : 0x%08lX\n", GPIOB_BASE);
    printf("  RCC_BASE     : 0x%08lX\n", RCC_BASE);

    printf("\nAccessing GPIO register via pointer:\n");
    printf("  volatile uint32_t *MODER = (volatile uint32_t *)0x%08lX;\n",
           GPIOA_BASE + GPIO_MODER_OFFSET);
    printf("  *MODER |= (0x1 << (5*2)); // Pin 5 = Output mode\n");

    /* Simulated register access */
    SIM_GPIOA_MODER |= (0x1U << (5U * 2U));  /* Pin 5 as output */
    SIM_GPIOA_ODR   |= (1U << 5U);            /* Set pin 5 HIGH */

    printf("\nSimulated GPIO:\n");
    printf("  GPIOA_MODER = 0x%08X (pin5 configured as output)\n", sim_gpio_moder);
    printf("  GPIOA_ODR   = 0x%08X (pin5 set HIGH)\n", sim_gpio_odr);
}

/* =========================================================================
 * SECTION 8: INFINITE LOOP & DELAY (Superloop Architecture)
 * ========================================================================= */

/* Software delay — count down from N */
static void software_delay_ms(uint32_t ms)
{
    /* Calibrated for ~72 MHz: adjust multiplier for your clock */
    volatile uint32_t count = ms * 8000U;  /* Approximate cycles */
    while (count > 0U) { count--; }
}

void section_infinite_loop_delay(void)
{
    printf("\n=== SECTION 8: INFINITE LOOP & DELAY ===\n\n");

    printf("Embedded Superloop Architecture:\n\n");
    printf("  int main(void) {\n");
    printf("      hardware_init();  // Initialize peripherals\n");
    printf("      \n");
    printf("      while (1) {       // Infinite loop (never returns)\n");
    printf("          read_sensors();\n");
    printf("          process_data();\n");
    printf("          control_outputs();\n");
    printf("          communicate();\n");
    printf("          watchdog_kick();  // Prevent watchdog reset\n");
    printf("      }\n");
    printf("  }\n\n");

    printf("Software Delay (for simulation):\n");
    printf("Delaying 10ms...\n");
    software_delay_ms(10U);
    printf("Done.\n");

    printf("\nWARNING: Software delays block the CPU!\n");
    printf("Use hardware timers + interrupts for precise timing in production.\n");
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    printf("=== EMBEDDED C BASICS — Complete Reference ===\n\n");

    section_macros();
    section_volatile();
    section_const();
    section_static();
    section_inline();
    section_conditional_compilation();
    section_memory_mapped();
    section_infinite_loop_delay();

    printf("\n=== All Embedded C basic concepts demonstrated ===\n");
    return 0;
}
