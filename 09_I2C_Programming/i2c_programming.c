/*
 * ===========================================================================
 * File        : i2c_programming.c
 * Description : Complete I2C (Inter-Integrated Circuit) programming reference.
 *               Covers: I2C protocol theory, initialization, Master TX/RX,
 *               EEPROM read/write (AT24Cxx), and sensor interface (LM75).
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * I2C Protocol:
 *   - 2-wire: SDA (data), SCL (clock) — both open-drain with pull-up resistors
 *   - Speeds: Standard (100 kbps), Fast (400 kbps), Fast+ (1 Mbps), HS (3.4 Mbps)
 *   - Multi-master, multi-slave bus
 *   - 7-bit or 10-bit device addressing
 *
 * Transaction Format:
 *   WRITE: [START][ADDR+W][ACK][DATA1][ACK]...[STOP]
 *   READ:  [START][ADDR+R][ACK][DATA1][ACK]...[NACK][STOP]
 *   Write then Read (EEPROM):
 *          [START][ADDR+W][ACK][REG_ADDR][ACK][RESTART][ADDR+R][ACK][DATA][NACK][STOP]
 *
 * Time  Complexity: O(n) where n = number of bytes transferred
 * Space Complexity: O(1) for single transactions, O(n) for buffers
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

/* =========================================================================
 * I2C SIMULATION LAYER
 * ========================================================================= */

/* I2C Status Register bits */
#define I2C_SR1_SB      (1U << 0)   /* Start Bit generated */
#define I2C_SR1_ADDR    (1U << 1)   /* Address sent (master) / matched (slave) */
#define I2C_SR1_BTF     (1U << 2)   /* Byte Transfer Finished */
#define I2C_SR1_TXE     (1U << 7)   /* TX Data Register Empty */
#define I2C_SR1_RXNE    (1U << 6)   /* RX Data Register Not Empty */
#define I2C_SR1_BERR    (1U << 8)   /* Bus Error */
#define I2C_SR1_AF      (1U << 10)  /* Acknowledge Failure */
#define I2C_SR1_OVR     (1U << 11)  /* Overrun/Underrun */

/* I2C Control Register 1 bits */
#define I2C_CR1_PE      (1U << 0)   /* Peripheral Enable */
#define I2C_CR1_START   (1U << 8)   /* START condition */
#define I2C_CR1_STOP    (1U << 9)   /* STOP condition */
#define I2C_CR1_ACK     (1U << 10)  /* Acknowledge Enable */

typedef struct {
    volatile uint32_t CR1;     /* Control Register 1    */
    volatile uint32_t CR2;     /* Control Register 2    */
    volatile uint32_t OAR1;    /* Own Address Register 1*/
    volatile uint32_t OAR2;    /* Own Address Register 2*/
    volatile uint8_t  DR;      /* Data Register         */
    uint8_t           pad[3];
    volatile uint32_t SR1;     /* Status Register 1     */
    volatile uint32_t SR2;     /* Status Register 2     */
    volatile uint32_t CCR;     /* Clock Control Register*/
    volatile uint32_t TRISE;   /* Maximum Rise Time     */
} I2C_Sim_t;

static I2C_Sim_t I2C1_sim;
static I2C_Sim_t *const I2C1 = &I2C1_sim;

/* Simulated I2C slave devices (EEPROM + Temperature sensor) */
#define EEPROM_I2C_ADDR     0x50U   /* AT24C256 EEPROM: A2A1A0=000 */
#define LM75_I2C_ADDR       0x48U   /* LM75 Temperature sensor */

static uint8_t sim_eeprom[256];     /* Simulated 256-byte EEPROM */
static int16_t sim_temperature_raw = 0x1900; /* LM75: 25°C = 0x1900 in 11-bit format */

/* I2C Error Codes */
typedef enum {
    I2C_OK          = 0U,
    I2C_ERROR_START = 1U,
    I2C_ERROR_ADDR  = 2U,
    I2C_ERROR_TX    = 3U,
    I2C_ERROR_RX    = 4U,
    I2C_ERROR_NACK  = 5U,
    I2C_ERROR_TIMEOUT = 6U
} I2C_Status_t;

/* =========================================================================
 * I2C DRIVER IMPLEMENTATION
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: I2C_Init
 * Description: Initializes I2C peripheral for Master mode.
 *
 * Clock Setup (STM32 style):
 *   CCR = fPCLK1 / (2 * SCL_freq)   [Standard mode: duty = 1:1]
 *   CCR = fPCLK1 / (3 * SCL_freq)   [Fast mode: duty = 2:1]
 *   TRISE = (1000ns / tPCLK1) + 1   [Standard mode]
 *
 * Parameters : I2Cx      - I2C peripheral
 *              pclk1_hz  - APB1 clock frequency
 *              scl_hz    - desired SCL frequency
 * ------------------------------------------------------------------------- */
I2C_Status_t I2C_Init(I2C_Sim_t *I2Cx, uint32_t pclk1_hz, uint32_t scl_hz)
{
    /* Step 1: Disable I2C peripheral */
    I2Cx->CR1 &= ~I2C_CR1_PE;

    /* Step 2: Configure APB1 clock frequency in CR2 (in MHz) */
    uint8_t pclk_mhz = (uint8_t)(pclk1_hz / 1000000U);
    I2Cx->CR2 = pclk_mhz & 0x3FU;

    /* Step 3: Configure Clock Control Register (CCR) */
    if (scl_hz <= 100000U)
    {
        /* Standard mode: duty = 1:1 */
        I2Cx->CCR = pclk1_hz / (2U * scl_hz);
    }
    else
    {
        /* Fast mode: duty = 2:1, set FM bit (bit 15) */
        I2Cx->CCR = (1U << 15U) | (pclk1_hz / (3U * scl_hz));
    }

    /* Step 4: Configure maximum rise time */
    if (scl_hz <= 100000U)
    {
        I2Cx->TRISE = pclk_mhz + 1U;  /* 1000ns / (1/fPCLK1) + 1 */
    }
    else
    {
        I2Cx->TRISE = (uint32_t)((pclk_mhz * 300U) / 1000U) + 1U; /* 300ns for FM */
    }

    /* Step 5: Enable ACK and Enable I2C */
    I2Cx->CR1 |= I2C_CR1_ACK | I2C_CR1_PE;

    printf("I2C initialized:\n");
    printf("  PCLK1  : %u MHz\n",  pclk_mhz);
    printf("  SCL    : %u Hz\n",   scl_hz);
    printf("  CCR    : %u\n",      I2Cx->CCR & 0x7FFU);
    printf("  TRISE  : %u\n",      I2Cx->TRISE);
    printf("  Mode   : %s\n",      scl_hz > 100000U ? "Fast (400kHz)" : "Standard (100kHz)");

    return I2C_OK;
}

/* -------------------------------------------------------------------------
 * Function: I2C_Start
 * Description: Generates I2C START condition.
 *              SDA goes LOW while SCL is HIGH → indicates start of transfer.
 * ------------------------------------------------------------------------- */
static I2C_Status_t I2C_Start(I2C_Sim_t *I2Cx)
{
    I2Cx->CR1 |= I2C_CR1_START;  /* Generate START */

    /* Wait for SB (Start Bit) flag — in real code: with timeout */
    I2Cx->SR1 |= I2C_SR1_SB;    /* Simulate flag set by hardware */

    if (!(I2Cx->SR1 & I2C_SR1_SB))
    {
        return I2C_ERROR_START;
    }
    return I2C_OK;
}

/* -------------------------------------------------------------------------
 * Function: I2C_Stop
 * Description: Generates I2C STOP condition.
 *              SDA goes HIGH while SCL is HIGH → ends transaction.
 * ------------------------------------------------------------------------- */
static void I2C_Stop(I2C_Sim_t *I2Cx)
{
    I2Cx->CR1 |= I2C_CR1_STOP;  /* Generate STOP */
    /* Wait for STOP to complete (hardware clears STOP bit automatically) */
    I2Cx->CR1 &= ~I2C_CR1_STOP;
}

/* -------------------------------------------------------------------------
 * Function: I2C_SendAddress
 * Description: Sends 7-bit slave address + R/W bit.
 *              Bit 0 = 0 for WRITE, 1 for READ.
 * ------------------------------------------------------------------------- */
static I2C_Status_t I2C_SendAddress(I2C_Sim_t *I2Cx, uint8_t addr, uint8_t rw)
{
    /* Address byte = 7-bit address shifted left + R/W bit */
    I2Cx->DR = (uint8_t)((addr << 1U) | (rw & 1U));

    /* Wait for ADDR flag (address transmitted and ACK received) */
    I2Cx->SR1 |= I2C_SR1_ADDR;  /* Simulate ACK from slave */

    if (!(I2Cx->SR1 & I2C_SR1_ADDR))
    {
        return I2C_ERROR_ADDR;
    }

    /* Must read SR2 after SR1 to clear ADDR flag */
    (void)I2Cx->SR2;
    I2Cx->SR1 &= ~I2C_SR1_ADDR;

    return I2C_OK;
}

/* -------------------------------------------------------------------------
 * Function: I2C_WriteByte
 * Description: Writes a single byte to I2C slave.
 * ------------------------------------------------------------------------- */
static I2C_Status_t I2C_WriteByte(I2C_Sim_t *I2Cx, uint8_t data)
{
    /* Wait for TXE flag (TX register empty) */
    I2Cx->SR1 |= I2C_SR1_TXE;   /* Simulate hardware flag */
    I2Cx->DR   = data;

    /* Wait for BTF (Byte Transfer Finished) */
    I2Cx->SR1 |= I2C_SR1_BTF;

    if (!(I2Cx->SR1 & I2C_SR1_BTF))
    {
        return I2C_ERROR_TX;
    }

    I2Cx->SR1 &= ~I2C_SR1_BTF;
    return I2C_OK;
}

/* -------------------------------------------------------------------------
 * Function: I2C_ReadByte
 * Description: Reads a single byte from I2C slave.
 *              For last byte: disable ACK before read and generate STOP.
 * ------------------------------------------------------------------------- */
static uint8_t I2C_ReadByte(I2C_Sim_t *I2Cx, bool send_ack)
{
    if (!send_ack)
    {
        /* Disable ACK for last byte (sends NACK to slave → stop sending) */
        I2Cx->CR1 &= ~I2C_CR1_ACK;
    }

    /* Wait for RXNE flag */
    I2Cx->SR1 |= I2C_SR1_RXNE;  /* Simulate received byte */

    /* Simulate received data (from simulated slave) */
    uint8_t data = I2Cx->DR;
    I2Cx->SR1 &= ~I2C_SR1_RXNE;

    if (send_ack)
    {
        I2Cx->CR1 |= I2C_CR1_ACK;  /* Re-enable ACK for next byte */
    }

    return data;
}

/* =========================================================================
 * EEPROM (AT24C256) DRIVER
 * AT24Cxx EEPROM is the classic I2C device used in every embedded textbook.
 * ========================================================================= */

#define EEPROM_PAGE_SIZE    64U   /* AT24C256: 64-byte page write buffer */
#define EEPROM_WRITE_DELAY  5U    /* 5ms write cycle time */

/* -------------------------------------------------------------------------
 * Function: EEPROM_WriteByte
 * Description: Writes one byte to EEPROM at the given address.
 *              Protocol: [START][ADDR+W][ACK][MEM_HIGH][ACK][MEM_LOW][ACK][DATA][ACK][STOP]
 * Parameters : I2Cx     - I2C peripheral
 *              dev_addr - EEPROM I2C device address (7-bit)
 *              mem_addr - Memory address within EEPROM (16-bit for >256 byte EEPROMs)
 *              data     - byte to write
 * ------------------------------------------------------------------------- */
I2C_Status_t EEPROM_WriteByte(I2C_Sim_t *I2Cx, uint8_t dev_addr,
                               uint16_t mem_addr, uint8_t data)
{
    I2C_Status_t status;

    printf("  EEPROM Write: addr=0x%04X, data=0x%02X\n", mem_addr, data);

    /* Generate START */
    status = I2C_Start(I2Cx);
    if (status != I2C_OK) return status;

    /* Send device address + WRITE */
    status = I2C_SendAddress(I2Cx, dev_addr, 0U);
    if (status != I2C_OK) { I2C_Stop(I2Cx); return status; }

    /* Send memory address (2 bytes for 16-bit addressing) */
    I2C_WriteByte(I2Cx, (uint8_t)(mem_addr >> 8U));   /* High byte */
    I2C_WriteByte(I2Cx, (uint8_t)(mem_addr & 0xFFU)); /* Low byte */

    /* Send data byte */
    I2C_WriteByte(I2Cx, data);

    /* Generate STOP */
    I2C_Stop(I2Cx);

    /* Update simulation */
    if (mem_addr < sizeof(sim_eeprom))
    {
        sim_eeprom[mem_addr] = data;
    }

    /* EEPROM needs time to complete internal write (5ms typical) */
    printf("  EEPROM: internal write cycle (5ms)...\n");

    return I2C_OK;
}

/* -------------------------------------------------------------------------
 * Function: EEPROM_ReadByte
 * Description: Reads one byte from EEPROM at the given address.
 *              Protocol: [START][ADDR+W][ACK][MEM_HI][ACK][MEM_LO][ACK]
 *                        [RESTART][ADDR+R][ACK][DATA][NACK][STOP]
 * ------------------------------------------------------------------------- */
I2C_Status_t EEPROM_ReadByte(I2C_Sim_t *I2Cx, uint8_t dev_addr,
                              uint16_t mem_addr, uint8_t *data)
{
    I2C_Status_t status;

    /* Phase 1: Set memory address (dummy write) */
    status = I2C_Start(I2Cx);
    if (status != I2C_OK) return status;

    status = I2C_SendAddress(I2Cx, dev_addr, 0U);  /* WRITE to set address */
    if (status != I2C_OK) { I2C_Stop(I2Cx); return status; }

    I2C_WriteByte(I2Cx, (uint8_t)(mem_addr >> 8U));
    I2C_WriteByte(I2Cx, (uint8_t)(mem_addr & 0xFFU));

    /* Phase 2: Repeated START + read */
    status = I2C_Start(I2Cx);  /* RESTART */
    if (status != I2C_OK) return status;

    status = I2C_SendAddress(I2Cx, dev_addr, 1U);  /* READ */
    if (status != I2C_OK) { I2C_Stop(I2Cx); return status; }

    /* Read one byte with NACK (last byte) */
    I2Cx->DR = (mem_addr < sizeof(sim_eeprom)) ? sim_eeprom[mem_addr] : 0xFFU;
    *data = I2C_ReadByte(I2Cx, false);  /* false = send NACK for last byte */
    *data = sim_eeprom[mem_addr];       /* Use simulated value directly */

    I2C_Stop(I2Cx);

    printf("  EEPROM Read : addr=0x%04X, data=0x%02X\n", mem_addr, *data);
    return I2C_OK;
}

/* =========================================================================
 * LM75 TEMPERATURE SENSOR INTERFACE
 * LM75: 9-bit temperature, ±0.5°C accuracy
 * Register 0x00: Temperature (MSB first, 9 bits, LSB=0.5°C)
 * ========================================================================= */

#define LM75_TEMP_REG   0x00U  /* Temperature register */
#define LM75_CONF_REG   0x01U  /* Configuration register */

float LM75_ReadTemperature(I2C_Sim_t *I2Cx, uint8_t dev_addr)
{
    /* Set pointer to temperature register */
    I2C_Start(I2Cx);
    I2C_SendAddress(I2Cx, dev_addr, 0U);  /* Write */
    I2C_WriteByte(I2Cx, LM75_TEMP_REG);   /* Select register 0 */

    /* Read 2 bytes */
    I2C_Start(I2Cx);  /* Restart */
    I2C_SendAddress(I2Cx, dev_addr, 1U);  /* Read */

    /* Simulate reading temperature bytes */
    uint8_t msb = (uint8_t)(sim_temperature_raw >> 8);
    uint8_t lsb = (uint8_t)(sim_temperature_raw & 0xFF);

    I2C_Stop(I2Cx);

    /* Convert to Celsius: temp_raw >> 7 (9-bit, resolution = 0.5°C) */
    int16_t raw = (int16_t)((msb << 8) | lsb);
    raw >>= 7;  /* 9-bit value */

    float temperature = raw * 0.5f;
    printf("  LM75: raw=0x%04X → %.1f°C\n", sim_temperature_raw, temperature);
    return temperature;
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    printf("=== I2C PROGRAMMING DEMONSTRATION ===\n\n");

    /* Initialize I2C */
    printf("--- I2C Initialization ---\n");
    I2C_Init(I2C1, 42000000U, 100000U);  /* PCLK1=42MHz, SCL=100kHz */

    /* EEPROM Operations */
    printf("\n--- EEPROM (AT24C256) Operations ---\n");
    uint8_t write_data[] = {0xDE, 0xAD, 0xBE, 0xEF};
    uint16_t base_addr = 0x0010U;

    printf("Writing 4 bytes starting at address 0x%04X:\n", base_addr);
    for (uint8_t i = 0U; i < 4U; i++)
    {
        EEPROM_WriteByte(I2C1, EEPROM_I2C_ADDR, base_addr + i, write_data[i]);
    }

    printf("\nReading 4 bytes back:\n");
    uint8_t read_data;
    for (uint8_t i = 0U; i < 4U; i++)
    {
        EEPROM_ReadByte(I2C1, EEPROM_I2C_ADDR, base_addr + i, &read_data);
        printf("  Verify: written=0x%02X, read=0x%02X → %s\n",
               write_data[i], read_data,
               (write_data[i] == read_data) ? "MATCH" : "MISMATCH!");
    }

    /* Temperature Sensor */
    printf("\n--- LM75 Temperature Sensor Interface ---\n");
    int16_t temp_values[] = {0x1900, 0xFEC0, 0x1480, 0x3200}; /* 25°C, -25°C, 20.5°C, 50°C */
    float   expected[]    = {25.0f, -25.0f, 20.5f, 50.0f};

    for (uint8_t i = 0U; i < 4U; i++)
    {
        sim_temperature_raw = temp_values[i];
        float temp = LM75_ReadTemperature(I2C1, LM75_I2C_ADDR);
        printf("  Expected: %.1f°C, Got: %.1f°C — %s\n",
               expected[i], temp,
               (temp == expected[i]) ? "OK" : "MISMATCH");
    }

    /* I2C Bus Scan (detect connected devices) */
    printf("\n--- I2C Bus Scan (Simulated) ---\n");
    printf("Scanning 7-bit addresses 0x00–0x77:\n");
    uint8_t known_devices[] = {EEPROM_I2C_ADDR, LM75_I2C_ADDR};
    for (uint8_t addr = 0x08U; addr < 0x78U; addr++)
    {
        bool found = false;
        for (uint8_t d = 0U; d < 2U; d++)
        {
            if (addr == known_devices[d]) { found = true; break; }
        }
        if (found)
        {
            printf("  Found device at 0x%02X\n", addr);
        }
    }

    return 0;
}
