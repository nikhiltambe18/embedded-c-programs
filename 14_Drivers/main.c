/*
 * ===========================================================================
 * File        : main.c
 * Description : Test application integrating GPIO, UART, and SPI custom drivers.
 *               Simulates hardware configuration and verified driver loops.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "gpio.h"
#include "uart.h"
#include "spi.h"

int main(void)
{
    printf("=== DRIVER INTEGRATION TEST APPLICATION ===\n\n");

    /* 1. Test GPIO Driver */
    printf("--- Testing GPIO Driver ---\n");
    /* Configure Pin 5 (LED) of Port A as output */
    GPIO_Init(GPIOA_BASE, GPIO_PIN_5, GPIO_MODE_OUTPUT, GPIO_PULL_NONE);
    printf("Configured GPIOA Pin 5 as OUTPUT.\n");

    /* Write Pin HIGH */
    GPIO_WritePin(GPIOA_BASE, GPIO_PIN_5, GPIO_PIN_SET);
    printf("Write GPIOA Pin 5 → HIGH. ODR: 0x%08X\n", GPIOA_BASE->ODR);

    /* Toggle Pin */
    GPIO_TogglePin(GPIOA_BASE, GPIO_PIN_5);
    printf("Toggle GPIOA Pin 5. ODR: 0x%08X\n", GPIOA_BASE->ODR);

    /* Read Pin */
    GPIOA_BASE->IDR = (1U << GPIO_PIN_13); /* Simulate input at Pin 13 */
    GPIO_Init(GPIOA_BASE, GPIO_PIN_13, GPIO_MODE_INPUT, GPIO_PULL_UP);
    GPIO_PinState_t pin_val = GPIO_ReadPin(GPIOA_BASE, GPIO_PIN_13);
    printf("Read GPIOA Pin 13 → %s\n\n", (pin_val == GPIO_PIN_SET) ? "HIGH" : "LOW");

    /* 2. Test UART Driver */
    printf("--- Testing UART Driver ---\n");
    /* Initialize UART to 115200 baud on a 72MHz clock */
    UART_Init(USART1_BASE, 72000000UL, 115200UL);
    
    printf("Sending string over UART: ");
    UART_SendString(USART1_BASE, "Hello Drivers!\r\n");

    /* Simulate Receive */
    USART1_BASE->DR = 'A';
    USART1_BASE->SR |= USART_SR_RXNE;
    
    uint8_t rx_val;
    if (UART_ReadByte(USART1_BASE, &rx_val))
    {
        printf("Received byte over UART: '%c'\n\n", rx_val);
    }
    else
    {
        printf("UART Receive failed.\n\n");
    }

    /* 3. Test SPI Driver */
    printf("--- Testing SPI Driver ---\n");
    /* Initialize SPI: CPOL=0, CPHA=0 */
    SPI_Init(SPI1_BASE, false, false);
    printf("SPI Initialized (Mode 0).\n");

    uint8_t tx_val = 0x55U;
    uint8_t spi_rx = SPI_TransferByte(SPI1_BASE, tx_val);
    printf("SPI Full-Duplex Transfer: TX: 0x%02X → RX: 0x%02X\n", tx_val, spi_rx);

    return 0;
}
