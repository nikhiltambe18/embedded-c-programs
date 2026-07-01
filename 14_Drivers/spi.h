/*
 * ===========================================================================
 * File        : spi.h
 * Description : Bare-metal SPI Driver header.
 *               Defines register maps, status flags, and API prototypes.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * ===========================================================================
 */

#ifndef SPI_H
#define SPI_H

#include <stdint.h>
#include <stdbool.h>

/* SPI register structure */
typedef struct {
    volatile uint32_t CR1; /* Control Register 1 */
    volatile uint32_t SR;  /* Status Register */
    volatile uint32_t DR;  /* Data Register */
} SPI_Regs_t;

extern SPI_Regs_t SPI1_Port;
#define SPI1_BASE (&SPI1_Port)

/* Bit definitions */
#define SPI_CR1_SPE     (1U << 6)
#define SPI_CR1_MSTR    (1U << 2)
#define SPI_CR1_CPOL    (1U << 1)
#define SPI_CR1_CPHA    (1U << 0)
#define SPI_SR_TXE      (1U << 1)
#define SPI_SR_RXNE     (1U << 0)
#define SPI_SR_BSY      (1U << 7)

/* API Prototypes */
void SPI_Init(SPI_Regs_t *SPIx, bool polarity_high, bool phase_2nd_edge);
uint8_t SPI_TransferByte(SPI_Regs_t *SPIx, uint8_t data);

#endif /* SPI_H */
