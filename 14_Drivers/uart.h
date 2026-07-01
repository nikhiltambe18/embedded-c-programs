/*
 * ===========================================================================
 * File        : uart.h
 * Description : Bare-metal UART Driver header.
 *               Defines register maps, status flags, and API prototypes.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * ===========================================================================
 */

#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdbool.h>

/* USART register structure */
typedef struct {
    volatile uint32_t SR;   /* Status register */
    volatile uint32_t DR;   /* Data register */
    volatile uint32_t BRR;  /* Baud Rate Register */
    volatile uint32_t CR1;  /* Control Register 1 */
} UART_Regs_t;

extern UART_Regs_t USART1_Port;
#define USART1_BASE (&USART1_Port)

/* Bit definitions for SR and CR1 */
#define USART_SR_TXE    (1U << 7)
#define USART_SR_RXNE   (1U << 5)
#define USART_CR1_UE    (1U << 13)
#define USART_CR1_TE    (1U << 3)
#define USART_CR1_RE    (1U << 2)

/* API Prototypes */
void UART_Init(UART_Regs_t *UARTx, uint32_t clock_hz, uint32_t baud_rate);
bool UART_SendByte(UART_Regs_t *UARTx, uint8_t byte);
bool UART_ReadByte(UART_Regs_t *UARTx, uint8_t *byte);
void UART_SendString(UART_Regs_t *UARTx, const char *str);

#endif /* UART_H */
