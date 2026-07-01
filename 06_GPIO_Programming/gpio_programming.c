/*
 * ===========================================================================
 * File        : gpio_programming.c
 * Description : Generic Embedded C GPIO Programming examples.
 *               Simulates LED blink, multiple LEDs, push button with debounce,
 *               traffic light controller, and 7-segment display decoder.
 *               Written for ARM Cortex-M class MCUs (STM32/NXP/Renesas style).
 *               NO Arduino functions, NO HAL library — pure register-level logic.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * Note: This file simulates GPIO behavior on a host PC for demonstration.
 *       On a real MCU, replace the simulation layer with actual register writes.
 *
 * Time  Complexity: O(1) per GPIO operation
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* =========================================================================
 * GPIO SIMULATION LAYER
 * On a real MCU, these would be volatile register pointers.
 * Example: #define GPIOA_ODR (*((volatile uint32_t *)0x48000014))
 * ========================================================================= */

/* Simulated GPIO Port (32-bit port, 16 pins used) */
typedef struct {
    volatile uint32_t MODER;    /* Mode Register       */
    volatile uint32_t OTYPER;   /* Output Type         */
    volatile uint32_t OSPEEDR;  /* Speed Register      */
    volatile uint32_t PUPDR;    /* Pull-Up/Down        */
    volatile uint32_t IDR;      /* Input Data Register */
    volatile uint32_t ODR;      /* Output Data Register*/
    volatile uint32_t BSRR;     /* Bit Set/Reset Reg   */
} GPIO_Sim_t;

static GPIO_Sim_t GPIOA_sim;
static GPIO_Sim_t GPIOB_sim;

static GPIO_Sim_t *const GPIOA = &GPIOA_sim;
static GPIO_Sim_t *const GPIOB = &GPIOB_sim;

/* =========================================================================
 * GPIO DRIVER API — Generic functions used across all GPIO programs
 * ========================================================================= */

typedef enum {
    GPIO_PIN_RESET = 0U,
    GPIO_PIN_SET   = 1U
} GPIO_PinState_t;

typedef enum {
    GPIO_MODE_INPUT         = 0x00U,
    GPIO_MODE_OUTPUT_PP     = 0x01U,  /* Push-Pull */
    GPIO_MODE_OUTPUT_OD     = 0x11U,  /* Open-Drain */
    GPIO_MODE_AF_PP         = 0x02U,  /* Alternate Function Push-Pull */
    GPIO_MODE_ANALOG        = 0x03U
} GPIO_Mode_t;

typedef enum {
    GPIO_NOPULL   = 0x00U,
    GPIO_PULLUP   = 0x01U,
    GPIO_PULLDOWN = 0x02U
} GPIO_Pull_t;

/* -------------------------------------------------------------------------
 * Function: GPIO_Init
 * Description: Initializes a GPIO pin with specified mode and pull configuration.
 * Parameters : GPIOx - GPIO port pointer
 *              pin   - pin number (0-15)
 *              mode  - pin mode
 *              pull  - pull-up/pull-down configuration
 * ------------------------------------------------------------------------- */
void GPIO_Init(GPIO_Sim_t *GPIOx, uint8_t pin, GPIO_Mode_t mode, GPIO_Pull_t pull)
{
    /* Set mode (2 bits per pin in MODER) */
    GPIOx->MODER &= ~(0x3U << (pin * 2U));
    GPIOx->MODER |=  (((uint32_t)mode & 0x3U) << (pin * 2U));

    /* Set output type (bit 4 of mode = open-drain flag) */
    if (mode == GPIO_MODE_OUTPUT_OD)
    {
        GPIOx->OTYPER |= (1U << pin);
    }
    else
    {
        GPIOx->OTYPER &= ~(1U << pin);
    }

    /* Set pull configuration */
    GPIOx->PUPDR &= ~(0x3U << (pin * 2U));
    GPIOx->PUPDR |=  ((uint32_t)pull << (pin * 2U));
}

/* -------------------------------------------------------------------------
 * Function: GPIO_WritePin
 * Description: Sets or clears a GPIO pin using atomic BSRR register.
 *              BSRR is the preferred way — avoids read-modify-write race condition.
 * ------------------------------------------------------------------------- */
void GPIO_WritePin(GPIO_Sim_t *GPIOx, uint8_t pin, GPIO_PinState_t state)
{
    if (state == GPIO_PIN_SET)
    {
        GPIOx->BSRR = (1U << pin);              /* Set: lower 16 bits */
        GPIOx->ODR |= (1U << pin);              /* Update ODR simulation */
    }
    else
    {
        GPIOx->BSRR = (1U << (pin + 16U));      /* Reset: upper 16 bits */
        GPIOx->ODR &= ~(1U << pin);             /* Update ODR simulation */
    }
}

/* -------------------------------------------------------------------------
 * Function: GPIO_TogglePin
 * Description: Toggles a GPIO pin using XOR — commonly used for LED blink.
 * ------------------------------------------------------------------------- */
void GPIO_TogglePin(GPIO_Sim_t *GPIOx, uint8_t pin)
{
    GPIOx->ODR ^= (1U << pin);
}

/* -------------------------------------------------------------------------
 * Function: GPIO_ReadPin
 * Description: Reads the state of a GPIO input pin.
 * Returns    : GPIO_PIN_SET or GPIO_PIN_RESET
 * ------------------------------------------------------------------------- */
GPIO_PinState_t GPIO_ReadPin(const GPIO_Sim_t *GPIOx, uint8_t pin)
{
    return (GPIO_PinState_t)((GPIOx->IDR >> pin) & 1U);
}

/* =========================================================================
 * SECTION 1: LED BLINK
 * Hardware: LED connected to GPIOA Pin 5 (typical on Nucleo-F401RE)
 * Connection: MCU_PIN → 330Ω resistor → LED → GND
 * ========================================================================= */

#define LED_PIN     5U
#define LED_PORT    GPIOA

void demo_led_blink(void)
{
    printf("\n=== LED BLINK ===\n");
    printf("Pin: GPIOA_5 | 5 blink cycles\n\n");

    /* Initialize LED pin as output push-pull */
    GPIO_Init(LED_PORT, LED_PIN, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL);
    GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_RESET);  /* Start OFF */

    /* Blink LED 5 times (simulated) */
    for (uint8_t cycle = 0U; cycle < 5U; cycle++)
    {
        /* LED ON */
        GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
        printf("Cycle %u: LED ON  | ODR=0x%08X\n", cycle+1U, LED_PORT->ODR);
        /* software_delay_ms(500); — would go here on real MCU */

        /* LED OFF */
        GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_RESET);
        printf("Cycle %u: LED OFF | ODR=0x%08X\n", cycle+1U, LED_PORT->ODR);
        /* software_delay_ms(500); */
    }
}

/* =========================================================================
 * SECTION 2: MULTIPLE LEDs
 * Demonstrate LED patterns using bit masking
 * ========================================================================= */

#define LED0_PIN    0U
#define LED1_PIN    1U
#define LED2_PIN    2U
#define LED3_PIN    3U
#define LED_MASK    0x0FU  /* Pins 0-3 */

void demo_multiple_leds(void)
{
    printf("\n=== MULTIPLE LEDs ===\n");
    printf("Pins: GPIOB 0,1,2,3 — Knight Rider pattern\n\n");

    /* Initialize pins 0-3 as outputs */
    for (uint8_t pin = 0U; pin <= 3U; pin++)
    {
        GPIO_Init(GPIOB, pin, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL);
    }

    /* Knight Rider (KITT) pattern */
    uint8_t patterns[] = {
        0b0001,  /* LED0 ON */
        0b0010,  /* LED1 ON */
        0b0100,  /* LED2 ON */
        0b1000,  /* LED3 ON */
        0b0100,  /* LED2 ON */
        0b0010,  /* LED1 ON */
    };

    printf("%-20s  %-16s  %-10s\n", "Pattern", "Binary", "ODR");
    for (uint8_t i = 0U; i < (uint8_t)(sizeof(patterns)/sizeof(patterns[0])); i++)
    {
        /* Apply pattern: clear LED bits, then set new pattern */
        GPIOB->ODR &= ~((uint32_t)LED_MASK);
        GPIOB->ODR |=  (uint32_t)patterns[i];

        printf("Step %-2u: 0b%04b  | [%u%u%u%u]             | 0x%08X\n",
               i, patterns[i],
               (patterns[i] >> 3) & 1, (patterns[i] >> 2) & 1,
               (patterns[i] >> 1) & 1, patterns[i] & 1,
               GPIOB->ODR);
    }

    /* Binary counter on LEDs */
    printf("\nBinary counter (0-15):\n");
    for (uint8_t count = 0U; count < 16U; count++)
    {
        GPIOB->ODR = (GPIOB->ODR & ~((uint32_t)LED_MASK)) | count;
        printf("Count %2u: [LED3=%u LED2=%u LED1=%u LED0=%u]\n",
               count,
               (count >> 3) & 1, (count >> 2) & 1,
               (count >> 1) & 1, count & 1);
    }
}

/* =========================================================================
 * SECTION 3: PUSH BUTTON WITH DEBOUNCE
 *
 * Hardware: Button connected to GPIOA Pin 13 (active LOW, internal pull-up)
 * Software Debounce: Read button N times with delay. Accept state only if
 * consistent. This eliminates mechanical contact bounce (5-50ms).
 *
 * Debounce Algorithm:
 *   1. Detect first press (pin goes LOW)
 *   2. Wait 20ms (debounce period)
 *   3. Re-read pin — if still LOW, it's a valid press
 *   4. Wait for release before accepting next press
 * ========================================================================= */

#define BUTTON_PIN      13U
#define DEBOUNCE_MS     20U   /* 20ms debounce period */

typedef enum {
    BTN_STATE_IDLE     = 0U,
    BTN_STATE_PRESSED  = 1U,
    BTN_STATE_RELEASED = 2U
} Button_State_t;

/* Simulated button press sequence (0=not pressed, 1=pressed) */
static uint8_t sim_button_sequence[] = {
    0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0  /* Simulated pin states */
};
static uint8_t sim_seq_index = 0U;

/* Simulated GPIO read for button (in real code, reads hardware IDR) */
static uint8_t read_button_raw(void)
{
    /* Simulate pull-up active LOW: pin LOW = pressed */
    if (sim_seq_index < sizeof(sim_button_sequence))
    {
        uint8_t state = sim_button_sequence[sim_seq_index++];
        GPIOA->IDR = state ? 0U : (uint32_t)(1U << BUTTON_PIN);
        return state;  /* Returns 1 when pressed */
    }
    return 0U;
}

void demo_push_button(void)
{
    printf("\n=== PUSH BUTTON WITH DEBOUNCE ===\n");
    printf("Pin: GPIOA_13 (active LOW, pull-up)\n\n");

    /* Initialize button pin as input with pull-up */
    GPIO_Init(GPIOA, BUTTON_PIN, GPIO_MODE_INPUT, GPIO_PULLUP);

    uint8_t prev_raw    = 0U;
    uint8_t press_count = 0U;

    printf("Monitoring button (12 samples):\n");
    for (uint8_t sample = 0U; sample < 12U; sample++)
    {
        uint8_t raw = read_button_raw();

        /* Rising edge detection (pressed) */
        if ((raw == 1U) && (prev_raw == 0U))
        {
            /* Debounce: re-read to confirm */
            /* In real MCU: delay_ms(20), then re-read */
            uint8_t confirm = read_button_raw();
            sample++;
            if (confirm == 1U)
            {
                press_count++;
                printf("Sample %2u: VALID PRESS detected! (press #%u)\n",
                       sample, press_count);
            }
            else
            {
                printf("Sample %2u: BOUNCE rejected (not a real press)\n", sample);
            }
        }
        else
        {
            printf("Sample %2u: %s\n", sample+1U, raw ? "PRESSED" : "Released");
        }

        prev_raw = raw;
    }
    printf("\nTotal valid button presses: %u\n", press_count);
}

/* =========================================================================
 * SECTION 4: TRAFFIC LIGHT CONTROLLER (State Machine)
 *
 * Classic embedded interview question!
 * Traffic lights are controlled by a Finite State Machine (FSM).
 * States: RED → GREEN → YELLOW → RED (cycle)
 * ========================================================================= */

/* Pin assignments for traffic light LEDs */
#define TL_RED_PIN      0U  /* GPIOB Pin 0 = RED    */
#define TL_YELLOW_PIN   1U  /* GPIOB Pin 1 = YELLOW */
#define TL_GREEN_PIN    2U  /* GPIOB Pin 2 = GREEN  */

/* Traffic Light States */
typedef enum {
    TL_STATE_RED     = 0U,
    TL_STATE_RED_AMB = 1U,  /* Red + Amber (UK style preparation) */
    TL_STATE_GREEN   = 2U,
    TL_STATE_YELLOW  = 3U,  /* Amber — warning before RED */
    TL_STATE_COUNT   = 4U
} TrafficLight_State_t;

/* State configuration table */
typedef struct {
    uint8_t  red;        /* 1 = ON, 0 = OFF */
    uint8_t  yellow;
    uint8_t  green;
    uint16_t duration_s; /* State duration in seconds (simulated) */
    const char *name;
} TL_StateConfig_t;

static const TL_StateConfig_t TL_CONFIG[TL_STATE_COUNT] = {
    /* State        RED    YEL    GRN    Duration  Name        */
    [TL_STATE_RED]     = {1U, 0U, 0U, 30U, "RED"},
    [TL_STATE_RED_AMB] = {1U, 1U, 0U,  2U, "RED+AMBER"},
    [TL_STATE_GREEN]   = {0U, 0U, 1U, 25U, "GREEN"},
    [TL_STATE_YELLOW]  = {0U, 1U, 0U,  5U, "AMBER"},
};

static TrafficLight_State_t tl_next_state(TrafficLight_State_t current)
{
    return (TrafficLight_State_t)((current + 1U) % TL_STATE_COUNT);
}

void demo_traffic_light(void)
{
    printf("\n=== TRAFFIC LIGHT CONTROLLER ===\n");
    printf("Pins: GPIOB_0=RED, GPIOB_1=YELLOW, GPIOB_2=GREEN\n\n");

    /* Initialize LED pins */
    GPIO_Init(GPIOB, TL_RED_PIN,    GPIO_MODE_OUTPUT_PP, GPIO_NOPULL);
    GPIO_Init(GPIOB, TL_YELLOW_PIN, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL);
    GPIO_Init(GPIOB, TL_GREEN_PIN,  GPIO_MODE_OUTPUT_PP, GPIO_NOPULL);

    TrafficLight_State_t state = TL_STATE_RED;

    printf("%-15s  %-4s  %-6s  %-5s  %-10s\n",
           "State", "RED", "AMBER", "GREEN", "Duration");
    printf("%-15s  %-4s  %-6s  %-5s  %-10s\n",
           "-----", "---", "-----", "-----", "--------");

    /* Run 2 full cycles */
    for (uint8_t cycle = 0U; cycle < 8U; cycle++)
    {
        const TL_StateConfig_t *cfg = &TL_CONFIG[state];

        /* Apply LED states */
        GPIO_WritePin(GPIOB, TL_RED_PIN,    cfg->red    ? GPIO_PIN_SET : GPIO_PIN_RESET);
        GPIO_WritePin(GPIOB, TL_YELLOW_PIN, cfg->yellow ? GPIO_PIN_SET : GPIO_PIN_RESET);
        GPIO_WritePin(GPIOB, TL_GREEN_PIN,  cfg->green  ? GPIO_PIN_SET : GPIO_PIN_RESET);

        printf("%-15s  %-4s  %-6s  %-5s  %us\n",
               cfg->name,
               cfg->red    ? "●" : "○",
               cfg->yellow ? "●" : "○",
               cfg->green  ? "●" : "○",
               cfg->duration_s);

        /* Advance to next state */
        state = tl_next_state(state);
    }
}

/* =========================================================================
 * SECTION 5: SEVEN SEGMENT DISPLAY
 *
 * 7-segment display has 7 LED segments (a–g) + decimal point.
 * We send a 7-bit code where each bit controls one segment.
 *
 * Segment map:
 *      _
 *     |_|    a=top, b=top-right, c=bot-right
 *     |_|    d=bottom, e=bot-left, f=top-left, g=middle
 *
 * Common Anode: segment ON = LOW (0), segment OFF = HIGH (1) → inverted
 * Common Cathode: segment ON = HIGH (1), segment OFF = LOW (0) → direct
 * ========================================================================= */

/* 7-segment codes for digits 0-9 (common cathode, active HIGH)
 * Bit order: gfedcba (bit 0 = a, bit 6 = g)
 */
static const uint8_t SEG7_CODE[10] = {
    /*  gfedcba */
    0b0111111,  /* 0: segments a,b,c,d,e,f = ON */
    0b0000110,  /* 1: segments b,c = ON */
    0b1011011,  /* 2: segments a,b,d,e,g = ON */
    0b1001111,  /* 3: segments a,b,c,d,g = ON */
    0b1100110,  /* 4: segments b,c,f,g = ON */
    0b1101101,  /* 5: segments a,c,d,f,g = ON */
    0b1111101,  /* 6: segments a,c,d,e,f,g = ON */
    0b0000111,  /* 7: segments a,b,c = ON */
    0b1111111,  /* 8: all segments ON */
    0b1101111,  /* 9: segments a,b,c,d,f,g = ON */
};

void decode_7seg(uint8_t digit)
{
    if (digit > 9U) { printf("Invalid digit\n"); return; }

    uint8_t code = SEG7_CODE[digit];
    printf("Digit %u: code=0b%07b | segments: ", digit, code);
    printf("%s%s%s%s%s%s%s\n",
           (code & 0x01U) ? "a" : "-",
           (code & 0x02U) ? "b" : "-",
           (code & 0x04U) ? "c" : "-",
           (code & 0x08U) ? "d" : "-",
           (code & 0x10U) ? "e" : "-",
           (code & 0x20U) ? "f" : "-",
           (code & 0x40U) ? "g" : "-");
}

void demo_seven_segment(void)
{
    printf("\n=== SEVEN SEGMENT DISPLAY ===\n");
    printf("Showing BCD to 7-segment codes:\n\n");

    for (uint8_t d = 0U; d <= 9U; d++)
    {
        decode_7seg(d);
    }

    /* Counter 0-9 (what you'd write to GPIO port) */
    printf("\nSimulated GPIO output for counter 0-9:\n");
    for (uint8_t d = 0U; d <= 9U; d++)
    {
        /* Write 7-segment code to lower 7 bits of GPIO port */
        GPIOB->ODR = (GPIOB->ODR & 0xFFFFFF80U) | SEG7_CODE[d];
        printf("Display %u: GPIOB_ODR[6:0] = 0x%02X\n", d, SEG7_CODE[d]);
    }
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    printf("=== GPIO PROGRAMMING DEMONSTRATIONS ===\n");

    demo_led_blink();
    demo_multiple_leds();
    demo_push_button();
    demo_traffic_light();
    demo_seven_segment();

    printf("\n=== All GPIO programs completed ===\n");
    return 0;
}
