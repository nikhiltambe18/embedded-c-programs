/*
 * ===========================================================================
 * File        : spi.c
 * Description : Bare-metal SPI Driver implementation.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * ===========================================================================
 */

#include "spi.h"

SPI_Regs_t SPI1_Port;

/**
 * @brief Initialize SPI: configure Master mode, clock phase, polarity, enable SPI.
 */
void SPI_Init(SPI_Regs_t *SPIx, bool polarity_high, bool phase_2nd_edge)
{
    /* Disable SPI */
    SPIx->CR1 &= ~SPI_CR1_SPE;

    uint32_t cr1_val = SPI_CR1_MSTR; /* Force Master mode */

    if (polarity_high)
    {
        cr1_val |= SPI_CR1_CPOL;
    }
    if (phase_2nd_edge)
    {
        cr1_val |= SPI_CR1_CPHA;
    }

    SPIx->CR1 = cr1_val;

    /* Enable SPI */
    SPIx->CR1 |= SPI_CR1_SPE;

    /* Set TXE initially so it's ready */
    SPIx->SR |= SPI_SR_TXE;
}

/**
 * @brief Transfer a single byte (Full-Duplex: Transmit and Receive).
 */
uint8_t SPI_TransferByte(SPI_Regs_t *SPIx, uint8_t data)
{
    uint32_t timeout = 10000U;

    /* Wait for TXE (Transmit buffer empty) */
    while (!(SPIx->SR & SPI_SR_TXE) && (timeout > 0U))
    {
        timeout--;
    }

    /* Write data to start transmission */
    SPIx->DR = data;
    SPIx->SR &= ~SPI_SR_TXE; /* Clear TXE simulated flag */

    /* Wait for RXNE (Receive buffer not empty) */
    timeout = 10000U;
    while (!(SPIx->SR & SPI_SR_RXNE) && (timeout > 0U))
    {
        timeout--;
    }

    /* Simulate: generate returned byte (complement of data) */
    uint8_t rx_data = (uint8_t)~data;
    SPIx->SR &= ~SPI_SR_RXNE; /* Clear flag */
    SPIx->SR |= SPI_SR_TXE;  /* Reset TXE flag */

    return rx_data;
}
