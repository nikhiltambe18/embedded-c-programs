/*
 * ===========================================================================
 * File        : uart_programming.c
 * Description : Complete UART (Universal Asynchronous Receiver-Transmitter)
 *               programming reference for Embedded C interviews.
 *               Covers: Initialization, TX, RX, String send/receive, Echo,
 *               ring buffer implementation, and protocol framing.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * Protocol    :
 *   UART Frame: [START|DATA_8|PARITY|STOP]
 *   - START bit: 1 bit, always LOW
 *   - DATA: 5–9 bits (typically 8)
 *   - PARITY: optional (NONE/ODD/EVEN)
 *   - STOP: 1 or 2 bits, always HIGH
 *
 *   Baud Rate = 9600, 115200, 230400, 921600 bps
 *   BRR (Baud Rate Register) = fCK / BaudRate
 *
 * Register Configuration (STM32 USART):
 *   CR1: UE | M | PCE | PS | TXEIE | RXNEIE | TE | RE
 *   CR2: STOP[1:0] | CLKEN | CPOL | CPHA | LBCL
 *   BRR: DIV_Mantissa[11:4] | DIV_Fraction[3:0]
 *
 * Time  Complexity: O(n) for string operations (n = string length)
 * Space Complexity: O(1) for single-char ops, O(n) for ring buffer
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

/* =========================================================================
 * UART SIMULATION LAYER
 * On real MCU: these are volatile registers at fixed memory addresses.
 * ========================================================================= */

/* UART Status Register bits */
#define UART_SR_PE      (1U << 0)   /* Parity Error */
#define UART_SR_FE      (1U << 1)   /* Framing Error */
#define UART_SR_ORE     (1U << 3)   /* Overrun Error */
#define UART_SR_RXNE    (1U << 5)   /* RX Not Empty — data ready to read */
#define UART_SR_TC      (1U << 6)   /* Transmission Complete */
#define UART_SR_TXE     (1U << 7)   /* TX Register Empty — ready for next byte */

/* UART Control Register 1 bits */
#define UART_CR1_RE     (1U << 2)   /* Receiver Enable */
#define UART_CR1_TE     (1U << 3)   /* Transmitter Enable */
#define UART_CR1_RXNEIE (1U << 5)   /* RXNE Interrupt Enable */
#define UART_CR1_TXEIE  (1U << 7)   /* TXE Interrupt Enable */
#define UART_CR1_PCE    (1U << 10)  /* Parity Control Enable */
#define UART_CR1_PS     (1U << 9)   /* Parity Selection: 0=Even, 1=Odd */
#define UART_CR1_M      (1U << 12)  /* Word Length: 0=8bit, 1=9bit */
#define UART_CR1_UE     (1U << 13)  /* UART Enable */

typedef struct {
    volatile uint32_t SR;   /* Status Register  */
    volatile uint8_t  DR;   /* Data Register    */
    uint8_t           pad[3];
    volatile uint32_t BRR;  /* Baud Rate Register */
    volatile uint32_t CR1;  /* Control Register 1 */
    volatile uint32_t CR2;  /* Control Register 2 */
    volatile uint32_t CR3;  /* Control Register 3 */
} UART_Sim_t;

static UART_Sim_t UART1_sim;
static UART_Sim_t *const UART1 = &UART1_sim;

/* =========================================================================
 * RING BUFFER (Circular Buffer) for UART RX
 * Critical in embedded UART: bytes arrive faster than they're processed.
 * Ring buffer prevents data loss without blocking the ISR.
 * ========================================================================= */

#define RING_BUF_SIZE   64U   /* Must be power of 2! */

typedef struct {
    uint8_t  buffer[RING_BUF_SIZE];
    uint8_t  head;   /* Write pointer (ISR writes here) */
    uint8_t  tail;   /* Read pointer (main code reads here) */
    uint8_t  count;  /* Number of bytes in buffer */
} RingBuffer_t;

static RingBuffer_t uart_rx_buf = {0};

/* -------------------------------------------------------------------------
 * Function: ring_buf_push
 * Description: Adds a byte to the ring buffer (called from UART ISR).
 *              MUST be ISR-safe — avoid disabling interrupts here for speed.
 * Returns    : true if pushed successfully, false if buffer full (overflow)
 * ------------------------------------------------------------------------- */
bool ring_buf_push(RingBuffer_t *rb, uint8_t data)
{
    if (rb->count >= RING_BUF_SIZE)
    {
        return false;  /* Buffer full — data lost (overrun) */
    }
    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1U) % RING_BUF_SIZE;  /* Wrap around */
    rb->count++;
    return true;
}

/* -------------------------------------------------------------------------
 * Function: ring_buf_pop
 * Description: Removes and returns a byte from the ring buffer (main loop).
 * Returns    : true if data available, false if buffer empty
 * ------------------------------------------------------------------------- */
bool ring_buf_pop(RingBuffer_t *rb, uint8_t *data)
{
    if (rb->count == 0U)
    {
        return false;  /* Buffer empty */
    }
    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1U) % RING_BUF_SIZE;
    rb->count--;
    return true;
}

bool ring_buf_is_empty(const RingBuffer_t *rb) { return (rb->count == 0U); }
bool ring_buf_is_full(const RingBuffer_t *rb)  { return (rb->count >= RING_BUF_SIZE); }

/* =========================================================================
 * UART DRIVER API
 * ========================================================================= */

typedef struct {
    uint32_t baud_rate;     /* e.g., 9600, 115200 */
    uint8_t  word_length;   /* 8 or 9 bits */
    uint8_t  stop_bits;     /* 1 or 2 */
    uint8_t  parity;        /* 0=None, 1=Even, 2=Odd */
    uint8_t  rx_int_enable; /* 1=Enable RX interrupt */
} UART_Config_t;

/* -------------------------------------------------------------------------
 * Function: UART_Init
 * Description: Initializes UART peripheral with given configuration.
 *              This is the exact pattern used in bare-metal embedded firmware.
 * Parameters : UARTx   - pointer to UART peripheral
 *              cfg     - configuration structure
 *              pclk_hz - peripheral clock frequency in Hz
 * ------------------------------------------------------------------------- */
void UART_Init(UART_Sim_t *UARTx, const UART_Config_t *cfg, uint32_t pclk_hz)
{
    /* Step 1: Disable UART during configuration */
    UARTx->CR1 &= ~UART_CR1_UE;

    /* Step 2: Configure Baud Rate Register */
    UARTx->BRR = pclk_hz / cfg->baud_rate;

    /* Step 3: Configure CR1 */
    uint32_t cr1 = 0U;

    /* Enable TX and RX */
    cr1 |= UART_CR1_TE | UART_CR1_RE;

    /* Configure word length */
    if (cfg->word_length == 9U)
    {
        cr1 |= UART_CR1_M;  /* 9-bit data (includes parity bit if enabled) */
    }

    /* Configure parity */
    if (cfg->parity != 0U)
    {
        cr1 |= UART_CR1_PCE;  /* Enable parity */
        if (cfg->parity == 2U)
        {
            cr1 |= UART_CR1_PS;  /* Odd parity */
        }
    }

    /* Enable RX interrupt */
    if (cfg->rx_int_enable)
    {
        cr1 |= UART_CR1_RXNEIE;
    }

    UARTx->CR1 = cr1;

    /* Step 4: Configure stop bits in CR2 bits [13:12] */
    UARTx->CR2 &= ~(0x3U << 12U);  /* Clear STOP bits */
    if (cfg->stop_bits == 2U)
    {
        UARTx->CR2 |= (0x2U << 12U);  /* 2 stop bits */
    }

    /* Step 5: Enable UART — last step! */
    UARTx->CR1 |= UART_CR1_UE;

    printf("UART initialized:\n");
    printf("  Baud Rate : %u bps\n",    cfg->baud_rate);
    printf("  Word Length: %u bits\n",  cfg->word_length);
    printf("  Stop Bits  : %u\n",       cfg->stop_bits);
    printf("  Parity     : %s\n",       cfg->parity == 0U ? "NONE" :
                                        cfg->parity == 1U ? "EVEN" : "ODD");
    printf("  BRR        : %u\n",       UARTx->BRR);
    printf("  CR1        : 0x%08X\n",   UARTx->CR1);
}

/* -------------------------------------------------------------------------
 * Function: UART_TransmitByte
 * Description: Transmits a single byte by polling TXE flag.
 *              Polling (busy-wait) — use interrupt-driven TX in production.
 * Parameters : UARTx - UART peripheral
 *              data  - byte to transmit
 * Returns    : true on success, false on timeout
 * ------------------------------------------------------------------------- */
bool UART_TransmitByte(UART_Sim_t *UARTx, uint8_t data)
{
    uint32_t timeout = 10000U;

    /* Wait until TX register is empty */
    while (!(UARTx->SR & UART_SR_TXE) && timeout > 0U)
    {
        timeout--;
    }

    if (timeout == 0U)
    {
        printf("[UART TX TIMEOUT]\n");
        return false;
    }

    /* Simulate: set TXE first, then write data */
    UARTx->SR |= UART_SR_TXE;
    UARTx->DR  = data;

    /* Simulate transmission complete */
    UARTx->SR |= UART_SR_TC;

    return true;
}

/* -------------------------------------------------------------------------
 * Function: UART_TransmitString
 * Description: Transmits a null-terminated string via UART.
 *              Loops until all characters sent.
 * Returns    : number of bytes transmitted
 * ------------------------------------------------------------------------- */
uint16_t UART_TransmitString(UART_Sim_t *UARTx, const char *str)
{
    uint16_t count = 0U;

    if (str == NULL) return 0U;

    while (*str != '\0')
    {
        if (UART_TransmitByte(UARTx, (uint8_t)*str))
        {
            count++;
        }
        str++;
    }
    return count;
}

/* -------------------------------------------------------------------------
 * Function: UART_ReceiveByte (Polling)
 * Description: Receives a single byte by polling RXNE flag.
 * Returns    : true if byte received, false on timeout
 * ------------------------------------------------------------------------- */
bool UART_ReceiveByte(UART_Sim_t *UARTx, uint8_t *data)
{
    uint32_t timeout = 10000U;

    while (!(UARTx->SR & UART_SR_RXNE) && timeout > 0U)
    {
        timeout--;
    }

    if (timeout == 0U) return false;

    *data = UARTx->DR;
    UARTx->SR &= ~UART_SR_RXNE;  /* Clear RXNE flag */
    return true;
}

/* -------------------------------------------------------------------------
 * Function: UART_IRQHandler (Interrupt-driven RX)
 * Description: Called by hardware when byte received. Pushes to ring buffer.
 *              This is the production-grade pattern for UART RX.
 * ------------------------------------------------------------------------- */
void UART_IRQHandler_Sim(UART_Sim_t *UARTx)
{
    if (UARTx->SR & UART_SR_RXNE)
    {
        uint8_t data = UARTx->DR;
        UARTx->SR &= ~UART_SR_RXNE;

        if (!ring_buf_push(&uart_rx_buf, data))
        {
            /* Buffer full — handle overrun */
            printf("[UART RX BUFFER OVERFLOW!]\n");
        }
    }

    /* Check for errors */
    if (UARTx->SR & UART_SR_ORE)
    {
        UARTx->SR &= ~UART_SR_ORE;
        printf("[UART OVERRUN ERROR]\n");
    }

    if (UARTx->SR & UART_SR_PE)
    {
        UARTx->SR &= ~UART_SR_PE;
        printf("[UART PARITY ERROR]\n");
    }
}

/* =========================================================================
 * UART PROTOCOL FRAME — Custom packet framing
 * Used in automotive: LIN, custom serial protocols
 * Frame format: [SOF | LEN | CMD | DATA... | CRC]
 * ========================================================================= */

#define FRAME_SOF    0xAAU   /* Start of Frame */
#define FRAME_EOF    0x55U   /* End of Frame */
#define MAX_PAYLOAD  16U

typedef struct {
    uint8_t sof;             /* Start of Frame: 0xAA */
    uint8_t length;          /* Payload length */
    uint8_t command;         /* Command ID */
    uint8_t payload[MAX_PAYLOAD];
    uint8_t crc;             /* Simple XOR checksum */
    uint8_t eof;             /* End of Frame: 0x55 */
} UART_Frame_t;

uint8_t compute_xor_crc(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0U;
    for (uint8_t i = 0U; i < len; i++)
    {
        crc ^= data[i];
    }
    return crc;
}

void build_uart_frame(UART_Frame_t *frame, uint8_t cmd,
                      const uint8_t *payload, uint8_t payload_len)
{
    frame->sof     = FRAME_SOF;
    frame->length  = payload_len;
    frame->command = cmd;

    if (payload_len > MAX_PAYLOAD) payload_len = MAX_PAYLOAD;
    memcpy(frame->payload, payload, payload_len);

    /* CRC over length + command + payload */
    uint8_t crc_buf[MAX_PAYLOAD + 2U];
    crc_buf[0] = frame->length;
    crc_buf[1] = frame->command;
    memcpy(&crc_buf[2], frame->payload, frame->length);
    frame->crc = compute_xor_crc(crc_buf, frame->length + 2U);

    frame->eof = FRAME_EOF;
}

/* =========================================================================
 * MAIN DEMONSTRATION
 * ========================================================================= */
int main(void)
{
    printf("=== UART PROGRAMMING DEMONSTRATION ===\n\n");

    /* --- UART Initialization --- */
    printf("--- UART Initialization ---\n");
    UART_Config_t uart_cfg = {
        .baud_rate     = 115200U,
        .word_length   = 8U,
        .stop_bits     = 1U,
        .parity        = 0U,       /* No parity */
        .rx_int_enable = 1U
    };

    /* Simulate PCLK2 = 84 MHz (STM32F4 APB2) */
    UART_Init(UART1, &uart_cfg, 84000000U);

    /* Simulate TXE ready */
    UART1->SR |= UART_SR_TXE;

    /* --- Transmit Characters --- */
    printf("\n--- Transmit Characters ---\n");
    uint8_t hello[] = {'H', 'e', 'l', 'l', 'o', '\r', '\n'};
    for (uint8_t i = 0U; i < sizeof(hello); i++)
    {
        printf("TX byte: 0x%02X = '%c'\n", hello[i],
               hello[i] >= 32U ? hello[i] : '.');
        UART_TransmitByte(UART1, hello[i]);
    }

    /* --- Transmit String --- */
    printf("\n--- Transmit String ---\n");
    const char *msg = "Embedded UART Demo\r\n";
    printf("Sending: \"%s\"", msg);
    uint16_t bytes_sent = UART_TransmitString(UART1, msg);
    printf("Bytes sent: %u\n", bytes_sent);

    /* --- Ring Buffer Demo --- */
    printf("\n--- Ring Buffer (Interrupt-driven RX) ---\n");
    const char *sim_rx = "HELLO";
    for (uint8_t i = 0U; i < 5U; i++)
    {
        /* Simulate hardware putting byte in DR and setting RXNE */
        UART1->DR = (uint8_t)sim_rx[i];
        UART1->SR |= UART_SR_RXNE;
        UART_IRQHandler_Sim(UART1);  /* ISR pushes to ring buffer */
    }

    printf("Ring buffer count: %u\n", uart_rx_buf.count);
    printf("Reading from ring buffer: ");
    uint8_t ch;
    while (ring_buf_pop(&uart_rx_buf, &ch))
    {
        printf("%c", ch);
    }
    printf("\n");

    /* --- Echo Program --- */
    printf("\n--- UART Echo Logic ---\n");
    printf("Echo: read byte from RX → transmit same byte to TX\n");
    const char *echo_data = "Test123";
    for (uint8_t i = 0U; i < 7U; i++)
    {
        uint8_t rx_byte = (uint8_t)echo_data[i];
        printf("RX: 0x%02X '%c' → Echo TX: 0x%02X '%c'\n",
               rx_byte, rx_byte, rx_byte, rx_byte);
    }

    /* --- Protocol Frame --- */
    printf("\n--- Custom UART Protocol Frame ---\n");
    UART_Frame_t frame;
    uint8_t payload[] = {0x01, 0x02, 0x03, 0x04};
    build_uart_frame(&frame, 0x10U, payload, 4U);

    printf("Frame built:\n");
    printf("  SOF     : 0x%02X\n", frame.sof);
    printf("  Length  : %u bytes\n", frame.length);
    printf("  Command : 0x%02X\n", frame.command);
    printf("  Payload : ");
    for (uint8_t i = 0U; i < frame.length; i++) printf("0x%02X ", frame.payload[i]);
    printf("\n");
    printf("  CRC     : 0x%02X\n", frame.crc);
    printf("  EOF     : 0x%02X\n", frame.eof);

    return 0;
}
