/*
 * ===========================================================================
 * File        : register_operations.c
 * Description : Real-world register-level bit operations used in embedded systems.
 *               Simulates actual MCU peripheral register configuration patterns
 *               used at companies like STMicroelectronics, NXP, TI, and Renesas.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Topics      : Memory-mapped registers, read-modify-write, bit fields in structs,
 *               register masking, atomic bit operations, CMSIS-style patterns
 *
 * Embedded Note:
 *   All MCU peripherals are controlled via memory-mapped registers.
 *   Each bit or group of bits controls specific functionality.
 *   You MUST use read-modify-write to avoid corrupting other bits.
 *
 * Time  Complexity: O(1) per register operation
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* =========================================================================
 * SIMULATED REGISTER DEFINITIONS
 * In real firmware, these are volatile pointers to hardware addresses:
 * #define GPIOA_MODER   (*((volatile uint32_t *)0x48000000U))
 * ========================================================================= */

/* GPIO Register Set (STM32-style simulation) */
typedef struct {
    volatile uint32_t MODER;    /* Mode Register           (0x00) */
    volatile uint32_t OTYPER;   /* Output Type Register    (0x04) */
    volatile uint32_t OSPEEDR;  /* Output Speed Register   (0x08) */
    volatile uint32_t PUPDR;    /* Pull-Up/Pull-Down Reg   (0x0C) */
    volatile uint32_t IDR;      /* Input Data Register     (0x10) */
    volatile uint32_t ODR;      /* Output Data Register    (0x14) */
    volatile uint32_t BSRR;     /* Bit Set/Reset Register  (0x18) */
    volatile uint32_t LCKR;     /* Lock Register           (0x1C) */
    volatile uint32_t AFR[2];   /* Alternate Function Reg  (0x20) */
} GPIO_TypeDef;

/* UART Register Set (simplified simulation) */
typedef struct {
    volatile uint32_t SR;       /* Status Register         */
    volatile uint32_t DR;       /* Data Register           */
    volatile uint32_t BRR;      /* Baud Rate Register      */
    volatile uint32_t CR1;      /* Control Register 1      */
    volatile uint32_t CR2;      /* Control Register 2      */
    volatile uint32_t CR3;      /* Control Register 3      */
} USART_TypeDef;

/* Simulated peripheral instances */
static GPIO_TypeDef  GPIOA_sim;
static USART_TypeDef USART1_sim;

/* Pointer aliases (mimics real MCU header style) */
static GPIO_TypeDef  *const GPIOA  = &GPIOA_sim;
static USART_TypeDef *const USART1 = &USART1_sim;

/* =========================================================================
 * BIT MANIPULATION MACROS (Production-Grade)
 * ========================================================================= */
#define REG_SET_BIT(reg, bit)       ((reg) |=  (1U << (bit)))
#define REG_CLEAR_BIT(reg, bit)     ((reg) &= ~(1U << (bit)))
#define REG_TOGGLE_BIT(reg, bit)    ((reg) ^=  (1U << (bit)))
#define REG_READ_BIT(reg, bit)      (((reg) >> (bit)) & 1U)
#define REG_WRITE_MASK(reg, mask, val) ((reg) = (((reg) & ~(mask)) | ((val) & (mask))))

/* =========================================================================
 * SECTION 1: GPIO CONFIGURATION
 * STM32 GPIO MODER: 2 bits per pin
 *   00 = Input, 01 = Output, 10 = Alternate Function, 11 = Analog
 * ========================================================================= */

typedef enum {
    GPIO_MODE_INPUT   = 0x0U,
    GPIO_MODE_OUTPUT  = 0x1U,
    GPIO_MODE_AF      = 0x2U,
    GPIO_MODE_ANALOG  = 0x3U
} GPIO_Mode;

typedef enum {
    GPIO_NOPULL   = 0x0U,
    GPIO_PULLUP   = 0x1U,
    GPIO_PULLDOWN = 0x2U
} GPIO_Pull;

/* -------------------------------------------------------------------------
 * Function: GPIO_SetMode
 * Description: Configures pin mode using 2-bit field in MODER register.
 *              Demonstrates multi-bit field manipulation.
 * Parameters : GPIOx - pointer to GPIO peripheral
 *              pin   - pin number (0–15)
 *              mode  - pin mode (Input/Output/AF/Analog)
 * ------------------------------------------------------------------------- */
void GPIO_SetMode(GPIO_TypeDef *GPIOx, uint8_t pin, GPIO_Mode mode)
{
    uint32_t tmp = GPIOx->MODER;

    /* Clear the 2-bit field for this pin: bits [2n+1:2n] */
    tmp &= ~(0x3U << (pin * 2U));

    /* Set the new mode value in the 2-bit field */
    tmp |= ((uint32_t)mode << (pin * 2U));

    GPIOx->MODER = tmp;
}

/* -------------------------------------------------------------------------
 * Function: GPIO_SetPull
 * Description: Configures pull-up/pull-down using PUPDR register.
 * ------------------------------------------------------------------------- */
void GPIO_SetPull(GPIO_TypeDef *GPIOx, uint8_t pin, GPIO_Pull pull)
{
    uint32_t tmp = GPIOx->PUPDR;
    tmp &= ~(0x3U << (pin * 2U));
    tmp |= ((uint32_t)pull << (pin * 2U));
    GPIOx->PUPDR = tmp;
}

/* -------------------------------------------------------------------------
 * Function: GPIO_SetPin
 * Description: Sets GPIO pin HIGH using BSRR (atomic, no read-modify-write).
 *              BSRR bits [15:0] = Set, bits [31:16] = Reset.
 *              Writing BSRR is atomic — no interrupt risk!
 * ------------------------------------------------------------------------- */
void GPIO_SetPin(GPIO_TypeDef *GPIOx, uint8_t pin)
{
    GPIOx->BSRR = (1U << pin);        /* Set bit: lower 16 bits */
}

/* -------------------------------------------------------------------------
 * Function: GPIO_ResetPin
 * Description: Clears GPIO pin LOW using BSRR atomic operation.
 * ------------------------------------------------------------------------- */
void GPIO_ResetPin(GPIO_TypeDef *GPIOx, uint8_t pin)
{
    GPIOx->BSRR = (1U << (pin + 16U)); /* Reset bit: upper 16 bits */
}

/* -------------------------------------------------------------------------
 * Function: GPIO_TogglePin
 * Description: Toggles GPIO pin using ODR XOR.
 * ------------------------------------------------------------------------- */
void GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint8_t pin)
{
    GPIOx->ODR ^= (1U << pin);
}

/* -------------------------------------------------------------------------
 * Function: GPIO_ReadPin
 * Description: Reads current state of GPIO input pin from IDR.
 * Returns    : 1 if HIGH, 0 if LOW
 * ------------------------------------------------------------------------- */
uint8_t GPIO_ReadPin(const GPIO_TypeDef *GPIOx, uint8_t pin)
{
    return (uint8_t)((GPIOx->IDR >> pin) & 1U);
}

/* =========================================================================
 * SECTION 2: UART CONFIGURATION
 * Demonstrates multi-bit field manipulation for CR1/CR2/BRR registers
 * ========================================================================= */

/* CR1 Register Bit Definitions */
#define USART_CR1_UE_BIT    13U  /* UART Enable */
#define USART_CR1_M_BIT     12U  /* Word Length: 0=8bit, 1=9bit */
#define USART_CR1_PCE_BIT   10U  /* Parity Control Enable */
#define USART_CR1_PS_BIT     9U  /* Parity Selection: 0=Even, 1=Odd */
#define USART_CR1_TXEIE_BIT  7U  /* TX Empty Interrupt Enable */
#define USART_CR1_RXNEIE_BIT 5U  /* RX Not Empty Interrupt Enable */
#define USART_CR1_TE_BIT     3U  /* Transmitter Enable */
#define USART_CR1_RE_BIT     2U  /* Receiver Enable */

/* SR Register Status Bits */
#define USART_SR_TXE_BIT     7U  /* TX register Empty */
#define USART_SR_RXNE_BIT    5U  /* RX register Not Empty */
#define USART_SR_PE_BIT      0U  /* Parity Error */

/* -------------------------------------------------------------------------
 * Function: USART_Init
 * Description: Initializes UART peripheral with given baud rate.
 *              Demonstrates register configuration pattern used in every
 *              embedded firmware project.
 * Parameters : USARTx     - pointer to USART peripheral
 *              baud_rate  - desired baud rate
 *              pclk_freq  - peripheral clock frequency
 *              odd_parity - true for odd parity, false for even
 * ------------------------------------------------------------------------- */
void USART_Init(USART_TypeDef *USARTx, uint32_t baud_rate, uint32_t pclk_freq, bool odd_parity)
{
    /* 1. Configure Baud Rate Register (BRR) */
    /* USARTDIV = fCK / (16 * BaudRate) for standard mode */
    USARTx->BRR = pclk_freq / baud_rate;
    printf("BRR = %u (for %u baud @ %u Hz clock)\n",
           USARTx->BRR, baud_rate, pclk_freq);

    /* 2. Configure CR1 */
    uint32_t cr1 = 0U;

    /* Enable transmitter */
    cr1 |= (1U << USART_CR1_TE_BIT);

    /* Enable receiver */
    cr1 |= (1U << USART_CR1_RE_BIT);

    /* Configure parity if needed */
    if (odd_parity)
    {
        cr1 |= (1U << USART_CR1_PCE_BIT);  /* Enable parity */
        cr1 |= (1U << USART_CR1_PS_BIT);   /* Select odd parity */
    }

    /* Enable RX interrupt */
    cr1 |= (1U << USART_CR1_RXNEIE_BIT);

    USARTx->CR1 = cr1;

    /* 3. Enable UART — do this LAST after all config */
    REG_SET_BIT(USARTx->CR1, USART_CR1_UE_BIT);

    printf("USART CR1 = 0x%08X\n", USARTx->CR1);
    printf("  UE  (bit13) = %u (UART Enabled)\n", REG_READ_BIT(USARTx->CR1, USART_CR1_UE_BIT));
    printf("  TE  (bit 3) = %u (TX Enabled)\n",   REG_READ_BIT(USARTx->CR1, USART_CR1_TE_BIT));
    printf("  RE  (bit 2) = %u (RX Enabled)\n",   REG_READ_BIT(USARTx->CR1, USART_CR1_RE_BIT));
    printf("  PCE (bit10) = %u (Parity: %s)\n",   REG_READ_BIT(USARTx->CR1, USART_CR1_PCE_BIT),
           odd_parity ? "ODD" : "NONE");
}

/* =========================================================================
 * SECTION 3: XOR SWAP — Advanced Bit Trick
 * Swap two variables without a temporary variable using XOR.
 * WARNING: Do NOT use if both pointers point to the same variable!
 * ========================================================================= */
void xor_swap(uint32_t *a, uint32_t *b)
{
    if (a == b) return;  /* Guard: same address would corrupt the value */
    *a = *a ^ *b;        /* Step 1: a = a XOR b */
    *b = *a ^ *b;        /* Step 2: b = (a XOR b) XOR b = a */
    *a = *a ^ *b;        /* Step 3: a = (a XOR b) XOR a = b */
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    printf("=== REGISTER-LEVEL BIT OPERATIONS ===\n\n");

    /* --- GPIO Configuration Demo --- */
    printf("--- GPIO Configuration ---\n");

    /* Initialize all pins as input (reset state) */
    GPIOA->MODER = 0x00000000U;

    /* Configure pin 5 (LED) as output */
    GPIO_SetMode(GPIOA, 5U, GPIO_MODE_OUTPUT);
    printf("GPIOA MODER after pin5=OUTPUT: 0x%08X\n", GPIOA->MODER);

    /* Configure pin 13 (button) as input with pullup */
    GPIO_SetMode(GPIOA, 13U, GPIO_MODE_INPUT);
    GPIO_SetPull(GPIOA, 13U, GPIO_PULLUP);
    printf("GPIOA MODER after pin13=INPUT : 0x%08X\n", GPIOA->MODER);
    printf("GPIOA PUPDR (pin13=PULLUP)    : 0x%08X\n", GPIOA->PUPDR);

    /* LED operations */
    GPIO_SetPin(GPIOA, 5U);
    printf("LED Pin5 SET   - BSRR = 0x%08X\n", GPIOA->BSRR);

    GPIO_ResetPin(GPIOA, 5U);
    printf("LED Pin5 RESET - BSRR = 0x%08X\n", GPIOA->BSRR);

    GPIO_TogglePin(GPIOA, 5U);
    printf("LED Pin5 TOGGLE - ODR = 0x%08X\n", GPIOA->ODR);

    /* Simulate button read */
    GPIOA->IDR = (1U << 13U);  /* Simulate button NOT pressed (pull-up = HIGH) */
    uint8_t btn = GPIO_ReadPin(GPIOA, 13U);
    printf("Button Pin13: %s\n", (btn == 0U) ? "PRESSED" : "NOT PRESSED");

    /* --- UART Configuration Demo --- */
    printf("\n--- UART Configuration ---\n");
    USART_Init(USART1, 9600U, 72000000U, false);

    /* --- XOR Swap Demo --- */
    printf("\n--- XOR Swap ---\n");
    uint32_t x = 0xDEADBEEFU;
    uint32_t y = 0xCAFEBABEU;
    printf("Before: x=0x%X, y=0x%X\n", x, y);
    xor_swap(&x, &y);
    printf("After : x=0x%X, y=0x%X\n", x, y);

    return 0;
}
