/*
 * ===========================================================================
 * File        : structures_unions_complete.c
 * Description : Complete Structures, Unions, Enums, Typedefs, and Bit Fields
 *               reference for embedded systems. Includes hardware register
 *               modeling using bit fields and unions — critical for driver dev.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Concepts    : struct, union, enum, typedef, bit fields, struct padding,
 *               packed attribute, union for endian conversion, state machines
 *
 * Critical Embedded Note:
 *   In embedded firmware, every peripheral register is modeled as a struct/union
 *   with bit fields. This eliminates error-prone magic numbers and makes code
 *   self-documenting. AUTOSAR mandates this pattern.
 *
 * Time  Complexity: N/A (data structure definitions)
 * Space Complexity: O(1) per instance, O(n) for arrays
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

/* =========================================================================
 * SECTION 1: STUDENT RECORD (Basic Struct)
 * ========================================================================= */

typedef struct {
    uint8_t  roll_number;
    char     name[30];
    uint8_t  age;
    float    gpa;
    char     department[20];
} Student_t;

void print_student(const Student_t *s)
{
    printf("Roll: %-3u | Name: %-20s | Age: %2u | GPA: %.2f | Dept: %s\n",
           s->roll_number, s->name, s->age, s->gpa, s->department);
}

void section_student_record(void)
{
    printf("=== SECTION 1: STUDENT RECORD ===\n\n");

    /* Initialize using designated initializers (C99) — preferred in embedded */
    Student_t students[] = {
        {.roll_number = 1,  .name = "Arjun Sharma",  .age = 20, .gpa = 8.9f, .department = "ECE"},
        {.roll_number = 2,  .name = "Priya Patel",   .age = 21, .gpa = 9.1f, .department = "EEE"},
        {.roll_number = 3,  .name = "Rahul Gupta",   .age = 19, .gpa = 7.5f, .department = "ECE"},
    };

    uint8_t count = (uint8_t)(sizeof(students) / sizeof(students[0]));

    printf("Total students: %u\n", count);
    printf("Size of Student_t struct: %zu bytes\n\n", sizeof(Student_t));

    for (uint8_t i = 0U; i < count; i++)
    {
        print_student(&students[i]);
    }

    /* Find student with highest GPA */
    uint8_t top = 0U;
    for (uint8_t i = 1U; i < count; i++)
    {
        if (students[i].gpa > students[top].gpa) top = i;
    }
    printf("\nTop student: %s (GPA: %.2f)\n", students[top].name, students[top].gpa);
}

/* =========================================================================
 * SECTION 2: NESTED STRUCTURES
 * CAN Bus Message Frame — used in automotive ECU communication
 * ========================================================================= */

typedef struct {
    uint8_t  second;
    uint8_t  minute;
    uint8_t  hour;
} Time_t;

typedef struct {
    uint8_t  day;
    uint8_t  month;
    uint16_t year;
} Date_t;

typedef struct {
    uint32_t id;         /* CAN message ID (11-bit standard / 29-bit extended) */
    uint8_t  dlc;        /* Data Length Code: 0–8 bytes */
    uint8_t  data[8];    /* Payload */
    Time_t   timestamp;  /* Nested: timestamp of reception */
    Date_t   date;       /* Nested: date of reception */
    uint8_t  is_remote;  /* RTR frame flag */
} CAN_Frame_t;

void print_can_frame(const CAN_Frame_t *frame)
{
    printf("CAN ID : 0x%03X | DLC: %u | Data: ", frame->id, frame->dlc);
    for (uint8_t i = 0U; i < frame->dlc; i++)
    {
        printf("0x%02X ", frame->data[i]);
    }
    printf("| Time: %02u:%02u:%02u %02u/%02u/%u\n",
           frame->timestamp.hour, frame->timestamp.minute, frame->timestamp.second,
           frame->date.day, frame->date.month, frame->date.year);
}

void section_nested_structures(void)
{
    printf("\n=== SECTION 2: NESTED STRUCTURES (CAN Frame) ===\n\n");

    CAN_Frame_t engine_data = {
        .id          = 0x7DFU,  /* OBD-II standard request ID */
        .dlc         = 8U,
        .data        = {0x02, 0x01, 0x0C, 0x55, 0x55, 0x55, 0x55, 0x55},
        .timestamp   = {.hour = 14, .minute = 30, .second = 45},
        .date        = {.day = 1, .month = 7, .year = 2026},
        .is_remote   = 0U
    };

    printf("Engine RPM CAN frame:\n");
    print_can_frame(&engine_data);

    printf("sizeof(CAN_Frame_t) = %zu bytes\n", sizeof(CAN_Frame_t));
}

/* =========================================================================
 * SECTION 3: UNION
 * A union uses the SAME memory for different data types.
 * Size of union = size of its largest member.
 *
 * Embedded Use Case 1: Register overlay (access register as raw int or bit fields)
 * Embedded Use Case 2: Endianness conversion (split 4-byte value into bytes)
 * ========================================================================= */

/* Use Case 1: Register Overlay — UART Status Register */
typedef union {
    uint32_t raw;          /* Access full 32-bit register at once */
    struct {               /* Access individual bit fields */
        uint32_t PE   : 1;  /* Bit 0:  Parity Error */
        uint32_t FE   : 1;  /* Bit 1:  Framing Error */
        uint32_t NF   : 1;  /* Bit 2:  Noise Flag */
        uint32_t ORE  : 1;  /* Bit 3:  Overrun Error */
        uint32_t IDLE : 1;  /* Bit 4:  Idle Line Detected */
        uint32_t RXNE : 1;  /* Bit 5:  RX Not Empty */
        uint32_t TC   : 1;  /* Bit 6:  Transmission Complete */
        uint32_t TXE  : 1;  /* Bit 7:  TX Data Register Empty */
        uint32_t LBD  : 1;  /* Bit 8:  LIN Break Detected */
        uint32_t CTS  : 1;  /* Bit 9:  CTS Flag */
        uint32_t res  : 22; /* Reserved */
    } bits;
} UART_SR_t;

/* Use Case 2: Endian Conversion — 4-byte int to bytes */
typedef union {
    uint32_t word;          /* Full 32-bit value */
    uint16_t half[2];       /* Two 16-bit halves */
    uint8_t  byte[4];       /* Four individual bytes */
} Endian_t;

void section_union(void)
{
    printf("\n=== SECTION 3: UNION ===\n\n");

    printf("--- Union Size ---\n");
    printf("sizeof(UART_SR_t) = %zu bytes (same as uint32_t)\n", sizeof(UART_SR_t));

    /* Register Overlay Demo */
    printf("\n--- Register Overlay (UART Status) ---\n");
    UART_SR_t uart_sr;
    uart_sr.raw = 0x00000060U;  /* TXE=1, TC=1: TX empty and complete */

    printf("SR.raw  = 0x%08X\n", uart_sr.raw);
    printf("SR.TXE  = %u (TX Empty: %s)\n", uart_sr.bits.TXE, uart_sr.bits.TXE ? "YES" : "NO");
    printf("SR.TC   = %u (TX Complete: %s)\n", uart_sr.bits.TC, uart_sr.bits.TC ? "YES" : "NO");
    printf("SR.RXNE = %u (RX Not Empty: %s)\n", uart_sr.bits.RXNE, uart_sr.bits.RXNE ? "YES" : "NO");
    printf("SR.PE   = %u (Parity Error: %s)\n", uart_sr.bits.PE, uart_sr.bits.PE ? "YES" : "NO");

    /* Simulate receiving data */
    uart_sr.bits.RXNE = 1U;
    printf("\nAfter RX received: SR.raw = 0x%08X\n", uart_sr.raw);

    /* Endian Conversion Demo */
    printf("\n--- Endian Conversion Using Union ---\n");
    Endian_t sensor_value;
    sensor_value.word = 0x12345678U;

    printf("Word    = 0x%08X\n", sensor_value.word);
    printf("Byte[0] = 0x%02X (LSB on little-endian)\n", sensor_value.byte[0]);
    printf("Byte[1] = 0x%02X\n", sensor_value.byte[1]);
    printf("Byte[2] = 0x%02X\n", sensor_value.byte[2]);
    printf("Byte[3] = 0x%02X (MSB)\n", sensor_value.byte[3]);
    printf("Half[0] = 0x%04X\n", sensor_value.half[0]);
    printf("Half[1] = 0x%04X\n", sensor_value.half[1]);
    printf("This system is %s-endian\n",
           (sensor_value.byte[0] == 0x78U) ? "LITTLE" : "BIG");
}

/* =========================================================================
 * SECTION 4: ENUM — State Machine for ECU
 * Enums assign meaningful names to integer constants.
 * ========================================================================= */

typedef enum {
    ECU_STATE_POWER_OFF  = 0U,
    ECU_STATE_INIT       = 1U,
    ECU_STATE_STANDBY    = 2U,
    ECU_STATE_RUNNING    = 3U,
    ECU_STATE_FAULT      = 4U,
    ECU_STATE_SHUTDOWN   = 5U
} ECU_State_t;

typedef enum {
    ERROR_NONE           = 0x00U,
    ERROR_UART_TIMEOUT   = 0x01U,
    ERROR_SPI_BUS_ERROR  = 0x02U,
    ERROR_I2C_NAK        = 0x03U,
    ERROR_ADC_OVERFLOW   = 0x04U,
    ERROR_WATCHDOG_RESET = 0x05U
} Error_Code_t;

static const char *get_state_name(ECU_State_t state)
{
    static const char *state_names[] = {
        "POWER_OFF", "INIT", "STANDBY", "RUNNING", "FAULT", "SHUTDOWN"
    };
    if (state >= ECU_STATE_POWER_OFF && state <= ECU_STATE_SHUTDOWN)
    {
        return state_names[state];
    }
    return "UNKNOWN";
}

static const char *get_error_name(Error_Code_t err)
{
    static const char *error_names[] = {
        "NONE", "UART_TIMEOUT", "SPI_BUS_ERROR", "I2C_NAK",
        "ADC_OVERFLOW", "WATCHDOG_RESET"
    };
    if (err <= ERROR_WATCHDOG_RESET)
    {
        return error_names[err];
    }
    return "UNKNOWN_ERROR";
}

void section_enum(void)
{
    printf("\n=== SECTION 4: ENUM (State Machine) ===\n\n");

    ECU_State_t  current_state = ECU_STATE_POWER_OFF;
    Error_Code_t last_error    = ERROR_NONE;

    /* State transition sequence */
    ECU_State_t sequence[] = {
        ECU_STATE_INIT,
        ECU_STATE_STANDBY,
        ECU_STATE_RUNNING,
        ECU_STATE_FAULT,
        ECU_STATE_SHUTDOWN
    };

    printf("ECU State Machine:\n");
    printf("Initial: %s\n", get_state_name(current_state));

    for (uint8_t i = 0U; i < 5U; i++)
    {
        current_state = sequence[i];
        printf("→ State: %s\n", get_state_name(current_state));

        if (current_state == ECU_STATE_FAULT)
        {
            last_error = ERROR_UART_TIMEOUT;
            printf("  ERROR: %s (code=0x%02X)\n",
                   get_error_name(last_error), last_error);
        }
    }

    printf("\nEnum values: POWER_OFF=%d, INIT=%d, RUNNING=%d, FAULT=%d\n",
           ECU_STATE_POWER_OFF, ECU_STATE_INIT,
           ECU_STATE_RUNNING, ECU_STATE_FAULT);
}

/* =========================================================================
 * SECTION 5: BIT FIELDS
 * Bit fields declare struct members with explicit bit widths.
 * Used to model hardware registers with sub-byte fields.
 * ========================================================================= */

/* SPI Control Register modeled with bit fields */
typedef struct {
    uint8_t CPHA  : 1;  /* Clock Phase: 0=capture on 1st edge, 1=on 2nd */
    uint8_t CPOL  : 1;  /* Clock Polarity: 0=idle LOW, 1=idle HIGH */
    uint8_t MSTR  : 1;  /* Master/Slave: 0=Slave, 1=Master */
    uint8_t BR    : 3;  /* Baud Rate: 000=fPCLK/2 ... 111=fPCLK/256 */
    uint8_t SPE   : 1;  /* SPI Enable */
    uint8_t LSBFIRST : 1; /* 0=MSB first, 1=LSB first */
} SPI_CR1_Bits_t;

typedef union {
    uint8_t          raw;
    SPI_CR1_Bits_t   bits;
} SPI_CR1_t;

/* GPIO Pin Configuration using bit fields */
typedef struct {
    uint8_t pin_mode    : 2;  /* 00=Input, 01=Output, 10=AF, 11=Analog */
    uint8_t pin_speed   : 2;  /* 00=Low, 01=Medium, 10=High, 11=VHigh */
    uint8_t pull_config : 2;  /* 00=None, 01=PullUp, 10=PullDown */
    uint8_t reserved    : 2;  /* Padding */
} GPIO_PinConfig_t;

void section_bit_fields(void)
{
    printf("\n=== SECTION 5: BIT FIELDS ===\n\n");

    printf("sizeof(SPI_CR1_t)      = %zu bytes\n", sizeof(SPI_CR1_t));
    printf("sizeof(GPIO_PinConfig_t)= %zu bytes\n", sizeof(GPIO_PinConfig_t));

    /* SPI configuration using bit fields */
    SPI_CR1_t spi_cr1;
    spi_cr1.raw = 0U;  /* Clear all bits */

    spi_cr1.bits.MSTR    = 1U;  /* Master mode */
    spi_cr1.bits.CPOL    = 0U;  /* Clock polarity: idle LOW (SPI Mode 0) */
    spi_cr1.bits.CPHA    = 0U;  /* Clock phase: capture on 1st edge */
    spi_cr1.bits.BR      = 2U;  /* Baud = fPCLK/8 */
    spi_cr1.bits.LSBFIRST= 0U;  /* MSB first (standard) */
    spi_cr1.bits.SPE     = 1U;  /* Enable SPI */

    printf("\nSPI CR1 Configuration:\n");
    printf("  CR1.raw    = 0x%02X (0b", spi_cr1.raw);
    for (int8_t i = 7; i >= 0; i--) printf("%u", (spi_cr1.raw >> i) & 1U);
    printf(")\n");
    printf("  MSTR       = %u (Master mode)\n", spi_cr1.bits.MSTR);
    printf("  CPOL       = %u (Idle LOW)\n",    spi_cr1.bits.CPOL);
    printf("  CPHA       = %u (1st edge)\n",    spi_cr1.bits.CPHA);
    printf("  BR[2:0]    = %u (fPCLK/%u)\n",   spi_cr1.bits.BR,
           2 << spi_cr1.bits.BR);
    printf("  SPE        = %u (SPI Enabled)\n", spi_cr1.bits.SPE);

    /* GPIO configuration using bit fields */
    GPIO_PinConfig_t led_pin;
    led_pin.pin_mode   = 1U;  /* Output */
    led_pin.pin_speed  = 2U;  /* High speed */
    led_pin.pull_config= 0U;  /* No pull */

    printf("\nGPIO LED pin config (packed into 1 byte):\n");
    printf("  Mode = %u (Output), Speed = %u (High), Pull = %u (None)\n",
           led_pin.pin_mode, led_pin.pin_speed, led_pin.pull_config);
}

/* =========================================================================
 * SECTION 6: STRUCTURE PADDING AND ALIGNMENT
 * ========================================================================= */
void section_struct_padding(void)
{
    printf("\n=== SECTION 6: STRUCT PADDING ===\n\n");

    /* Poorly aligned struct (compiler adds padding) */
    struct Unoptimized {
        char    a;      /* 1 byte + 3 bytes padding */
        int32_t b;      /* 4 bytes */
        char    c;      /* 1 byte + 3 bytes padding */
    };

    /* Well-aligned struct (no padding needed) */
    struct Optimized {
        int32_t b;      /* 4 bytes */
        char    a;      /* 1 byte */
        char    c;      /* 1 byte */
        char    padding[2]; /* Manual padding for clarity */
    };

    printf("sizeof(Unoptimized) = %zu bytes (has padding)\n",
           sizeof(struct Unoptimized));
    printf("sizeof(Optimized)   = %zu bytes (ordered by size)\n",
           sizeof(struct Optimized));

    printf("\nEmbedded Rule: Order struct members from LARGEST to SMALLEST\n");
    printf("to minimize padding and reduce RAM usage on MCUs.\n");

    printf("\nPacked struct (for protocol frames — WARNING: may be slow on ARM):\n");
    printf("Use __attribute__((packed)) to remove padding:\n");
    printf("  struct __attribute__((packed)) ProtocolFrame { ... };\n");
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    section_student_record();
    section_nested_structures();
    section_union();
    section_enum();
    section_bit_fields();
    section_struct_padding();

    printf("\n=== All Structure/Union concepts demonstrated successfully ===\n");
    return 0;
}
