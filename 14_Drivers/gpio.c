/*
 * ===========================================================================
 * File        : gpio.c
 * Description : Bare-metal GPIO Driver implementation.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * ===========================================================================
 */

#include "gpio.h"

/* Instantiate Simulated GPIO Ports */
GPIO_Regs_t GPIOA_Port;
GPIO_Regs_t GPIOB_Port;

/**
 * @brief Configure GPIO pin mode and pull settings.
 */
void GPIO_Init(GPIO_Regs_t *GPIOx, GPIO_Pin_t pin, GPIO_Mode_t mode, GPIO_Pull_t pull)
{
    /* Clear and configure mode (2 bits per pin) */
    GPIOx->MODER &= ~(0x3U << (pin * 2U));
    GPIOx->MODER |=  ((uint32_t)mode << (pin * 2U));

    /* Clear and configure pull-up/pull-down (2 bits per pin) */
    GPIOx->PUPDR &= ~(0x3U << (pin * 2U));
    GPIOx->PUPDR |=  ((uint32_t)pull << (pin * 2U));
}

/**
 * @brief Set pin HIGH or LOW using atomic BSRR register.
 */
void GPIO_WritePin(GPIO_Regs_t *GPIOx, GPIO_Pin_t pin, GPIO_PinState_t state)
{
    if (state == GPIO_PIN_SET)
    {
        /* Set Pin: Lower 16 bits of BSRR */
        GPIOx->BSRR = (1U << pin);
        GPIOx->ODR |= (1U << pin);  /* Update status for simulation */
    }
    else
    {
        /* Reset Pin: Upper 16 bits of BSRR */
        GPIOx->BSRR = (1U << (pin + 16U));
        GPIOx->ODR &= ~(1U << pin); /* Update status for simulation */
    }
}

/**
 * @brief Toggle pin state.
 */
void GPIO_TogglePin(GPIO_Regs_t *GPIOx, GPIO_Pin_t pin)
{
    GPIOx->ODR ^= (1U << pin);
}

/**
 * @brief Read pin input state.
 */
GPIO_PinState_t GPIO_ReadPin(const GPIO_Regs_t *GPIOx, GPIO_Pin_t pin)
{
    return (GPIO_PinState_t)((GPIOx->IDR >> pin) & 0x01U);
}
