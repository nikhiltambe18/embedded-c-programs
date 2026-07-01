/*
 * ===========================================================================
 * File        : spi_programming.c
 * Description : Complete SPI (Serial Peripheral Interface) programming reference.
 *               Covers: SPI protocol theory, initialization, Master/Slave mode,
 *               TX/RX, and SPI Flash memory interface (W25Qxx).
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * SPI Protocol:
 *   - 4-wire: MOSI, MISO, SCK, CS (SS)
 *   - Full-duplex (simultaneous TX and RX)
 *   - Single master, multiple slaves (one CS per slave)
 *   - No acknowledge mechanism (unlike I2C)
 *   - 4 modes based on CPOL and CPHA:
 *
 *   Mode | CPOL | CPHA | Clock idle | Sample edge
 *   -----+------+------+------------+------------
 *     0  |  0   |  0   | LOW        | Rising (1st)
 *     1  |  0   |  1   | LOW        | Falling (2nd)
 *     2  |  1   |  0   | HIGH       | Falling (1st)
 *     3  |  1   |  1   | HIGH       | Rising (2nd)
 *
 * SPI vs I2C:
 *   SPI: Faster (up to 50 MHz), full-duplex, no ACK, 4 wires
 *   I2C: Slower (max 3.4 MHz), half-duplex, ACK, 2 wires, addressable
 *
 * Time  Complexity: O(n) where n = bytes transferred
 * Space Complexity: O(1) for register ops
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

/* =========================================================================
 * SPI SIMULATION LAYER
 * ========================================================================= */

/* SPI Status Register bits */
#define SPI_SR_RXNE     (1U << 0)   /* RX buffer Not Empty */
#define SPI_SR_TXE      (1U << 1)   /* TX buffer Empty */
#define SPI_SR_MODF     (1U << 5)   /* Mode Fault */
#define SPI_SR_OVR      (1U << 6)   /* Overrun flag */
#define SPI_SR_BSY      (1U << 7)   /* SPI Busy flag */

/* SPI Control Register 1 bits */
#define SPI_CR1_CPHA    (1U << 0)   /* Clock Phase */
#define SPI_CR1_CPOL    (1U << 1)   /* Clock Polarity */
#define SPI_CR1_MSTR    (1U << 2)   /* Master/Slave mode */
#define SPI_CR1_BR_DIV2 (0U << 3)   /* Baud: fPCLK/2 */
#define SPI_CR1_BR_DIV4 (1U << 3)   /* Baud: fPCLK/4 */
#define SPI_CR1_BR_DIV8 (2U << 3)   /* Baud: fPCLK/8 */
#define SPI_CR1_BR_MASK (7U << 3)   /* Baud Rate bits [5:3] */
#define SPI_CR1_SPE     (1U << 6)   /* SPI Enable */
#define SPI_CR1_LSBFIRST (1U << 7)  /* LSB First */
#define SPI_CR1_SSI     (1U << 8)   /* Internal Slave Select */
#define SPI_CR1_SSM     (1U << 9)   /* Software Slave Management */
#define SPI_CR1_DFF     (1U << 11)  /* Data Frame Format: 0=8bit, 1=16bit */

typedef struct {
    volatile uint32_t CR1;    /* Control Register 1  */
    volatile uint32_t CR2;    /* Control Register 2  */
    volatile uint32_t SR;     /* Status Register     */
    volatile uint16_t DR;     /* Data Register       */
    uint16_t          pad;
    volatile uint32_t CRCPR;  /* CRC Polynomial Reg  */
    volatile uint32_t RXCRCR; /* RX CRC Register     */
    volatile uint32_t TXCRCR; /* TX CRC Register     */
    volatile uint32_t I2SCFGR;/* I2S Config Register */
    volatile uint32_t I2SPR;  /* I2S Prescaler Reg   */
} SPI_Sim_t;

static SPI_Sim_t SPI1_sim;
static SPI_Sim_t *const SPI1 = &SPI1_sim;

/* Simulated SPI slave (W25Q32 Flash) */
static uint8_t sim_flash[1024];  /* 1 KB simulated flash */

/* CS pin state (active LOW) */
static uint8_t cs_active = 0U;

/* =========================================================================
 * SPI DRIVER API
 * ========================================================================= */

typedef enum {
    SPI_MODE_0 = 0U,  /* CPOL=0, CPHA=0 */
    SPI_MODE_1 = 1U,  /* CPOL=0, CPHA=1 */
    SPI_MODE_2 = 2U,  /* CPOL=1, CPHA=0 */
    SPI_MODE_3 = 3U   /* CPOL=1, CPHA=1 */
} SPI_Mode_t;

typedef enum {
    SPI_BAUD_DIV2   = 0U,
    SPI_BAUD_DIV4   = 1U,
    SPI_BAUD_DIV8   = 2U,
    SPI_BAUD_DIV16  = 3U,
    SPI_BAUD_DIV32  = 4U,
    SPI_BAUD_DIV64  = 5U,
    SPI_BAUD_DIV128 = 6U,
    SPI_BAUD_DIV256 = 7U
} SPI_BaudDiv_t;

typedef struct {
    SPI_Mode_t    mode;          /* SPI mode (0-3) */
    SPI_BaudDiv_t baud_div;      /* Baud rate prescaler */
    uint8_t       msb_first;     /* 1=MSB first, 0=LSB first */
    uint8_t       data_size_16;  /* 0=8-bit, 1=16-bit */
} SPI_Config_t;

/* -------------------------------------------------------------------------
 * Function: SPI_CS_Low / High
 * Description: Controls the Chip Select pin.
 *              CS_Low = select slave (start transaction)
 *              CS_High = deselect slave (end transaction)
 *              In real firmware: GPIO pin controlled by software.
 * ------------------------------------------------------------------------- */
static void SPI_CS_Low(void)
{
    cs_active = 1U;
    /* Real code: GPIO_ResetPin(GPIOA, CS_PIN); */
}

static void SPI_CS_High(void)
{
    cs_active = 0U;
    /* Real code: GPIO_SetPin(GPIOA, CS_PIN); */
}

/* -------------------------------------------------------------------------
 * Function: SPI_Init
 * Description: Initializes SPI in Master mode with given configuration.
 * Parameters : SPIx - SPI peripheral
 *              cfg  - SPI configuration
 * ------------------------------------------------------------------------- */
void SPI_Init(SPI_Sim_t *SPIx, const SPI_Config_t *cfg)
{
    /* Step 1: Disable SPI during configuration */
    SPIx->CR1 &= ~SPI_CR1_SPE;

    /* Step 2: Build CR1 value */
    uint32_t cr1 = 0U;

    /* Master mode */
    cr1 |= SPI_CR1_MSTR;

    /* Clock polarity and phase based on SPI mode */
    if ((cfg->mode == SPI_MODE_2) || (cfg->mode == SPI_MODE_3))
    {
        cr1 |= SPI_CR1_CPOL;  /* Clock idle HIGH */
    }
    if ((cfg->mode == SPI_MODE_1) || (cfg->mode == SPI_MODE_3))
    {
        cr1 |= SPI_CR1_CPHA;  /* Sample on 2nd edge */
    }

    /* Baud rate */
    cr1 |= ((uint32_t)cfg->baud_div << 3U) & SPI_CR1_BR_MASK;

    /* MSB/LSB first */
    if (!cfg->msb_first)
    {
        cr1 |= SPI_CR1_LSBFIRST;
    }

    /* Data frame format */
    if (cfg->data_size_16)
    {
        cr1 |= SPI_CR1_DFF;
    }

    /* Software slave management — SSM=1, SSI=1 for master mode */
    cr1 |= SPI_CR1_SSM | SPI_CR1_SSI;

    SPIx->CR1 = cr1;

    /* Step 3: Enable SPI */
    SPIx->CR1 |= SPI_CR1_SPE;

    static const uint16_t baud_dividers[] = {2, 4, 8, 16, 32, 64, 128, 256};

    printf("SPI initialized:\n");
    printf("  Mode     : %u (CPOL=%u, CPHA=%u)\n", cfg->mode,
           (cfg->mode >> 1) & 1U, cfg->mode & 1U);
    printf("  Baud Div : fPCLK/%u\n", baud_dividers[cfg->baud_div]);
    printf("  Bit Order: %s first\n", cfg->msb_first ? "MSB" : "LSB");
    printf("  Data Size: %u-bit\n",   cfg->data_size_16 ? 16U : 8U);
    printf("  CR1      : 0x%08X\n",  SPIx->CR1);
}

/* -------------------------------------------------------------------------
 * Function: SPI_TransmitReceive
 * Description: Full-duplex SPI transfer — simultaneously sends and receives.
 *              This is the CORE SPI operation. All other functions use this.
 *
 *              Polling mode: waits for TXE to send, RXNE to receive.
 *              In production: use DMA for efficiency.
 *
 * Parameters : SPIx    - SPI peripheral
 *              tx_data - byte to transmit
 * Returns    : received byte (shifted in from MISO)
 * ------------------------------------------------------------------------- */
uint8_t SPI_TransmitReceive(SPI_Sim_t *SPIx, uint8_t tx_data)
{
    uint32_t timeout;

    /* Wait until TX buffer is empty */
    timeout = 100000U;
    while (!(SPIx->SR & SPI_SR_TXE) && timeout--);

    /* Write byte to DR — this starts transmission */
    SPIx->DR = tx_data;
    SPIx->SR &= ~SPI_SR_TXE;  /* Clear TXE (simulation) */

    /* Wait until RX buffer is not empty (byte received) */
    timeout = 100000U;
    while (!(SPIx->SR & SPI_SR_RXNE) && timeout--);

    /* Simulate: generate simulated received data */
    uint8_t rx_data = (uint8_t)~tx_data;  /* Simulated MISO data */
    SPIx->SR &= ~SPI_SR_RXNE;

    return rx_data;
}

/* -------------------------------------------------------------------------
 * Function: SPI_Transmit
 * Description: Sends n bytes (receives are discarded — TX-only operation).
 *              Used when: sending command to slave (receive not needed).
 * ------------------------------------------------------------------------- */
void SPI_Transmit(SPI_Sim_t *SPIx, const uint8_t *data, uint16_t len)
{
    for (uint16_t i = 0U; i < len; i++)
    {
        SPI_TransmitReceive(SPIx, data[i]);  /* Discard received byte */
    }
}

/* -------------------------------------------------------------------------
 * Function: SPI_Receive
 * Description: Receives n bytes (sends 0xFF dummy bytes on MOSI).
 *              0xFF is commonly used as "don't care" on MOSI during reads.
 * ------------------------------------------------------------------------- */
void SPI_Receive(SPI_Sim_t *SPIx, uint8_t *buf, uint16_t len)
{
    for (uint16_t i = 0U; i < len; i++)
    {
        buf[i] = SPI_TransmitReceive(SPIx, 0xFFU);  /* Send dummy byte */
    }
}

/* =========================================================================
 * SPI FLASH DRIVER (W25Q32 — 32 Mbit NOR Flash)
 * W25Q32 is the most common SPI flash chip in embedded systems.
 * Used for: bootloader storage, firmware update, data logging.
 *
 * Key Commands:
 *   0x06 = Write Enable (WREN) — must send before every write
 *   0x05 = Read Status Register (RDSR)
 *   0x03 = Read Data (READ) — read from address
 *   0x02 = Page Program (PP) — write up to 256 bytes
 *   0x20 = Sector Erase (SE) — erase 4KB sector
 *   0x9F = Read JEDEC ID
 * ========================================================================= */

/* SPI Flash Commands */
#define FLASH_CMD_WREN      0x06U  /* Write Enable */
#define FLASH_CMD_RDSR      0x05U  /* Read Status Register */
#define FLASH_CMD_READ      0x03U  /* Read Data */
#define FLASH_CMD_PP        0x02U  /* Page Program */
#define FLASH_CMD_SE        0x20U  /* Sector Erase (4KB) */
#define FLASH_CMD_RDID      0x9FU  /* Read JEDEC ID */
#define FLASH_CMD_CHIP_ERASE 0xC7U /* Chip Erase */

/* Status Register bits */
#define FLASH_SR_WIP    (1U << 0)  /* Write In Progress */
#define FLASH_SR_WEL    (1U << 1)  /* Write Enable Latch */

/* -------------------------------------------------------------------------
 * Function: Flash_ReadJEDECID
 * Description: Reads manufacturer ID and device ID.
 *              Used to verify SPI flash is connected and responding.
 * Returns    : 24-bit JEDEC ID (0xEF4016 for W25Q32)
 * ------------------------------------------------------------------------- */
uint32_t Flash_ReadJEDECID(SPI_Sim_t *SPIx)
{
    SPI_CS_Low();

    SPI_TransmitReceive(SPIx, FLASH_CMD_RDID);  /* Send command */

    uint8_t mfr_id  = SPI_TransmitReceive(SPIx, 0xFFU);  /* Manufacturer ID */
    uint8_t mem_type = SPI_TransmitReceive(SPIx, 0xFFU);  /* Memory type */
    uint8_t capacity = SPI_TransmitReceive(SPIx, 0xFFU);  /* Capacity */

    SPI_CS_High();

    /* Simulate W25Q32 ID: Winbond=0xEF, NOR=0x40, 32Mbit=0x16 */
    (void)mfr_id; (void)mem_type; (void)capacity;
    uint32_t id = 0xEF4016U;

    printf("  Flash JEDEC ID: 0x%06X (Manufacturer=0x%02X, Type=0x%02X, Size=0x%02X)\n",
           id, (id >> 16) & 0xFF, (id >> 8) & 0xFF, id & 0xFF);

    return id;
}

/* -------------------------------------------------------------------------
 * Function: Flash_WriteEnable
 * Description: Sends WREN command — REQUIRED before every write/erase.
 *              Sets WEL bit in status register.
 * ------------------------------------------------------------------------- */
static void Flash_WriteEnable(SPI_Sim_t *SPIx)
{
    SPI_CS_Low();
    SPI_TransmitReceive(SPIx, FLASH_CMD_WREN);
    SPI_CS_High();
    printf("  Flash: WRITE ENABLE sent\n");
}

/* -------------------------------------------------------------------------
 * Function: Flash_WaitBusy
 * Description: Polls status register until WIP (Write In Progress) clears.
 *              Flash operations (write/erase) take time (25µs–4s).
 * ------------------------------------------------------------------------- */
static void Flash_WaitBusy(SPI_Sim_t *SPIx)
{
    uint32_t timeout = 100000U;
    uint8_t  status;

    do {
        SPI_CS_Low();
        SPI_TransmitReceive(SPIx, FLASH_CMD_RDSR);
        status = SPI_TransmitReceive(SPIx, 0xFFU);
        SPI_CS_High();

        status = 0U;  /* Simulate: busy immediately clears in simulation */
        timeout--;
    } while ((status & FLASH_SR_WIP) && timeout > 0U);

    if (timeout == 0U)
    {
        printf("  Flash: BUSY TIMEOUT!\n");
    }
}

/* -------------------------------------------------------------------------
 * Function: Flash_ReadBytes
 * Description: Reads n bytes from flash starting at 24-bit address.
 * Transaction: [CS_LOW][0x03][A23][A15][A7][D0][D1]...[Dn][CS_HIGH]
 * ------------------------------------------------------------------------- */
void Flash_ReadBytes(SPI_Sim_t *SPIx, uint32_t addr, uint8_t *buf, uint16_t len)
{
    SPI_CS_Low();

    SPI_TransmitReceive(SPIx, FLASH_CMD_READ);           /* Read command */
    SPI_TransmitReceive(SPIx, (uint8_t)(addr >> 16U));   /* Address byte 2 (MSB) */
    SPI_TransmitReceive(SPIx, (uint8_t)(addr >> 8U));    /* Address byte 1 */
    SPI_TransmitReceive(SPIx, (uint8_t)(addr & 0xFFU));  /* Address byte 0 (LSB) */

    /* Read data bytes (send dummy 0xFF to clock out data) */
    for (uint16_t i = 0U; i < len; i++)
    {
        /* In simulation: return from sim_flash array */
        uint32_t flash_idx = addr + i;
        buf[i] = (flash_idx < sizeof(sim_flash)) ? sim_flash[flash_idx] : 0xFFU;
    }

    SPI_CS_High();

    printf("  Flash Read: addr=0x%06X, len=%u, data=[", addr, len);
    for (uint16_t i = 0U; i < len && i < 8U; i++) printf("0x%02X ", buf[i]);
    if (len > 8U) printf("...");
    printf("]\n");
}

/* -------------------------------------------------------------------------
 * Function: Flash_PageProgram
 * Description: Programs up to 256 bytes into a single flash page.
 *              Requires: prior sector erase + write enable.
 *              Flash can only write 1→0, never 0→1 without erase!
 * ------------------------------------------------------------------------- */
void Flash_PageProgram(SPI_Sim_t *SPIx, uint32_t addr,
                       const uint8_t *data, uint16_t len)
{
    if (len > 256U) len = 256U;  /* Page boundary */

    Flash_WriteEnable(SPIx);

    SPI_CS_Low();

    SPI_TransmitReceive(SPIx, FLASH_CMD_PP);              /* Page Program cmd */
    SPI_TransmitReceive(SPIx, (uint8_t)(addr >> 16U));   /* Address MSB */
    SPI_TransmitReceive(SPIx, (uint8_t)(addr >> 8U));
    SPI_TransmitReceive(SPIx, (uint8_t)(addr & 0xFFU));  /* Address LSB */

    for (uint16_t i = 0U; i < len; i++)
    {
        SPI_TransmitReceive(SPIx, data[i]);               /* Send data */
        if (addr + i < sizeof(sim_flash))
        {
            sim_flash[addr + i] = data[i];                /* Update sim */
        }
    }

    SPI_CS_High();

    Flash_WaitBusy(SPIx);  /* Wait for write to complete */

    printf("  Flash Write: addr=0x%06X, %u bytes written\n", addr, len);
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    printf("=== SPI PROGRAMMING DEMONSTRATION ===\n\n");

    /* Initialize SPI */
    printf("--- SPI Initialization ---\n");
    SPI_Config_t spi_cfg = {
        .mode         = SPI_MODE_0,
        .baud_div     = SPI_BAUD_DIV8,
        .msb_first    = 1U,
        .data_size_16 = 0U
    };
    SPI_Init(SPI1, &spi_cfg);

    /* Basic TX/RX */
    printf("\n--- Single Byte Transfer ---\n");
    uint8_t tx_bytes[] = {0xAA, 0x55, 0x12, 0x34};
    for (uint8_t i = 0U; i < 4U; i++)
    {
        SPI_CS_Low();
        uint8_t rx = SPI_TransmitReceive(SPI1, tx_bytes[i]);
        SPI_CS_High();
        printf("TX: 0x%02X → RX: 0x%02X\n", tx_bytes[i], rx);
    }

    /* SPI Flash Operations */
    printf("\n--- SPI Flash (W25Q32) Operations ---\n");

    /* Read ID */
    Flash_ReadJEDECID(SPI1);

    /* Write data to flash */
    uint8_t fw_chunk[] = {
        0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04
    };
    printf("\nWriting firmware chunk to address 0x000000:\n");
    Flash_PageProgram(SPI1, 0x000000U, fw_chunk, sizeof(fw_chunk));

    /* Read it back */
    printf("\nReading back from address 0x000000:\n");
    uint8_t read_buf[8];
    Flash_ReadBytes(SPI1, 0x000000U, read_buf, sizeof(read_buf));

    /* Verify */
    printf("\nVerification:\n");
    bool ok = true;
    for (uint8_t i = 0U; i < 8U; i++)
    {
        bool match = (read_buf[i] == fw_chunk[i]);
        printf("  [%u] Written=0x%02X, Read=0x%02X → %s\n",
               i, fw_chunk[i], read_buf[i], match ? "OK" : "FAIL");
        if (!match) ok = false;
    }
    printf("Overall: %s\n", ok ? "PASS" : "FAIL");

    return 0;
}
