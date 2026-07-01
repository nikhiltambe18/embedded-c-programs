/*
 * ===========================================================================
 * File        : gpio.h
 * Description : Bare-metal GPIO Driver header.
 *               Defines register maps, pin mode configurations, and driver APIs.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * ===========================================================================
 */

#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

/* Register structure matching GPIO port layout */
typedef struct {
    volatile uint32_t MODER;   /* Mode: Input, Output, AF, Analog */
    volatile uint32_t OTYPER;  /* Output Type: Push-Pull, Open-Drain */
    volatile uint32_t OSPEEDR; /* Speed configuration */
    volatile uint32_t PUPDR;   /* Pull-up/pull-down configuration */
    volatile uint32_t IDR;     /* Input Data Register */
    volatile uint32_t ODR;     /* Output Data Register */
    volatile uint32_t BSRR;    /* Bit Set/Reset Register (Atomic Write) */
} GPIO_Regs_t;

/* Simulating Base Addresses */
extern GPIO_Regs_t GPIOA_Port;
extern GPIO_Regs_t GPIOB_Port;

#define GPIOA_BASE  (&GPIOA_Port)
#define GPIOB_BASE  (&GPIOB_Port)

/* GPIO Configuration Constants */
typedef enum {
    GPIO_MODE_INPUT  = 0x00U,
    GPIO_MODE_OUTPUT = 0x01U,
    GPIO_MODE_AF     = 0x02U,
    GPIO_MODE_ANALOG = 0x03U
} GPIO_Mode_t;

typedef enum {
    GPIO_PULL_NONE = 0x00U,
    GPIO_PULL_UP   = 0x01U,
    GPIO_PULL_DOWN = 0x02U
} GPIO_Pull_t;

typedef enum {
    GPIO_PIN_0  = 0U,
    GPIO_PIN_1  = 1U,
    GPIO_PIN_2  = 2U,
    GPIO_PIN_3  = 3U,
    GPIO_PIN_4  = 4U,
    GPIO_PIN_5  = 5U,
    GPIO_PIN_6  = 6U,
    GPIO_PIN_7  = 7U,
    GPIO_PIN_8  = 8U,
    GPIO_PIN_9  = 9U,
    GPIO_PIN_10 = 10U,
    GPIO_PIN_11 = 11U,
    GPIO_PIN_12 = 12U,
    GPIO_PIN_13 = 13U,
    GPIO_PIN_14 = 14U,
    GPIO_PIN_15 = 15U
} GPIO_Pin_t;

typedef enum {
    GPIO_PIN_RESET = 0U,
    GPIO_PIN_SET   = 1U
} GPIO_PinState_t;

/* API Prototypes */
void GPIO_Init(GPIO_Regs_t *GPIOx, GPIO_Pin_t pin, GPIO_Mode_t mode, GPIO_Pull_t pull);
void GPIO_WritePin(GPIO_Regs_t *GPIOx, GPIO_Pin_t pin, GPIO_PinState_t state);
void GPIO_TogglePin(GPIO_Regs_t *GPIOx, GPIO_Pin_t pin);
GPIO_PinState_t GPIO_ReadPin(const GPIO_Regs_t *GPIOx, GPIO_Pin_t pin);

#endif /* GPIO_H */
