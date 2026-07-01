/*
 * ===========================================================================
 * File        : uart.c
 * Description : Bare-metal UART Driver implementation.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * ===========================================================================
 */

#include "uart.h"
#include <stddef.h>

UART_Regs_t USART1_Port;

/**
 * @brief Initialize UART: configures baud rate, enables TX/RX, enables UART.
 */
void UART_Init(UART_Regs_t *UARTx, uint32_t clock_hz, uint32_t baud_rate)
{
    /* 1. Disable USART first */
    UARTx->CR1 &= ~USART_CR1_UE;

    /* 2. Configure Baud Rate */
    /* BRR = clock_hz / baud_rate */
    UARTx->BRR = clock_hz / baud_rate;

    /* 3. Enable Transmitter, Receiver, and UART */
    UARTx->CR1 |= (USART_CR1_TE | USART_CR1_RE | USART_CR1_UE);

    /* Set TXE initially so it's ready to transmit */
    UARTx->SR |= USART_SR_TXE;
}

/**
 * @brief Sends a single byte over UART using polling.
 */
bool UART_SendByte(UART_Regs_t *UARTx, uint8_t byte)
{
    uint32_t timeout = 10000U;
    while (!(UARTx->SR & USART_SR_TXE) && (timeout > 0U))
    {
        timeout--;
    }

    if (timeout == 0U)
    {
        return false;
    }

    UARTx->DR = byte;
    UARTx->SR &= ~USART_SR_TXE; /* Clear TXE simulated flag */
    return true;
}

/**
 * @brief Reads a single byte from UART using polling.
 */
bool UART_ReadByte(UART_Regs_t *UARTx, uint8_t *byte)
{
    if (UARTx->SR & USART_SR_RXNE)
    {
        *byte = (uint8_t)(UARTx->DR & 0xFFU);
        UARTx->SR &= ~USART_SR_RXNE; /* Clear flag */
        return true;
    }
    return false;
}

/**
 * @brief Sends a null-terminated string over UART.
 */
void UART_SendString(UART_Regs_t *UARTx, const char *str)
{
    if (str == NULL) return;

    while (*str != '\0')
    {
        UART_SendByte(UARTx, (uint8_t)*str);
        str++;
    }
}
