/*! File 1: config.h
Contains configurable parameters, derived constants and compile-time assertions. */

#ifndef EX135_CONFIG_H
#define EX135_CONFIG_H

#include <stdint.h>
#include <limits.h>

/* Default firmware configuration */

#ifndef ADC_RESOLUTION_BITS
#define ADC_RESOLUTION_BITS 12U
#endif

#ifndef ADC_REFERENCE_MV
#define ADC_REFERENCE_MV 3300U
#endif

#ifndef UART_BAUD_RATE
#define UART_BAUD_RATE 115200UL
#endif

#ifndef UART_RX_BUFFER_SIZE
#define UART_RX_BUFFER_SIZE 128U
#endif

#ifndef UART_TX_BUFFER_SIZE
#define UART_TX_BUFFER_SIZE 256U
#endif

#ifndef SENSOR_COUNT
#define SENSOR_COUNT 4U
#endif

#ifndef SAMPLE_INTERVAL_MS
#define SAMPLE_INTERVAL_MS 10U
#endif

#ifndef STATIC_RAM_BUDGET
#define STATIC_RAM_BUDGET 512U
#endif

/* Power-of-two validation macro */
#define IS_POWER_OF_TWO(x) \
    (((x) != 0U) && (((x) & ((x) - 1U)) == 0U))

/* 1. Data type validation */

_Static_assert(CHAR_BIT == 8,
               "Requires 8-bit bytes");

_Static_assert(sizeof(uint8_t) == 1U,
               "Invalid uint8_t size");

_Static_assert(sizeof(uint16_t) == 2U,
               "Invalid uint16_t size");

_Static_assert(sizeof(uint32_t) == 4U,
               "Invalid uint32_t size");

/* 2. ADC configuration validation */

_Static_assert(ADC_RESOLUTION_BITS >= 8U &&
               ADC_RESOLUTION_BITS <= 16U,
               "ADC resolution must be 8-16 bits");

_Static_assert(ADC_REFERENCE_MV >= 1000U &&
               ADC_REFERENCE_MV <= 5000U,
               "ADC reference must be 1000-5000 mV");

/* 3. UART configuration validation */

_Static_assert(UART_BAUD_RATE >= 9600UL &&
               UART_BAUD_RATE <= 921600UL,
               "UART baud rate out of range");

/* 4. Buffer size validation */

_Static_assert(UART_RX_BUFFER_SIZE >= 16U &&
               UART_RX_BUFFER_SIZE <= 256U,
               "RX buffer must be 16-256 bytes");

_Static_assert(UART_TX_BUFFER_SIZE >= 16U &&
               UART_TX_BUFFER_SIZE <= 512U,
               "TX buffer must be 16-512 bytes");

/* 5. Power-of-two validation */

_Static_assert(IS_POWER_OF_TWO(UART_RX_BUFFER_SIZE),
               "RX buffer must be a power of two");

_Static_assert(IS_POWER_OF_TWO(UART_TX_BUFFER_SIZE),
               "TX buffer must be a power of two");

/* 6. Sensor configuration validation */

_Static_assert(SENSOR_COUNT >= 1U &&
               SENSOR_COUNT <= 8U,
               "Sensor count must be 1-8");

/* 7. Sampling interval validation */

_Static_assert(SAMPLE_INTERVAL_MS >= 1U &&
               SAMPLE_INTERVAL_MS <= 1000U,
               "Sampling interval must be 1-1000 ms");

/* 8. Memory budget validation */

_Static_assert(STATIC_RAM_BUDGET > 0 &&
               STATIC_RAM_BUDGET <= SIZE_MAX,
               "Invalid RAM budget");

#define TOTAL_BUFFER_SIZE \
    (UART_RX_BUFFER_SIZE + UART_TX_BUFFER_SIZE)

_Static_assert(TOTAL_BUFFER_SIZE <= STATIC_RAM_BUDGET,
               "UART buffers exceed RAM budget");

/* Derived ADC maximum value */

/* Avoid invalid shifts even during a rejected build */
#define ADC_MAX_VALUE \
    ((ADC_RESOLUTION_BITS >= 8U && \
      ADC_RESOLUTION_BITS <= 16U) ? \
     ((UINT32_C(1) << ADC_RESOLUTION_BITS) - UINT32_C(1)) : \
     UINT32_C(0))

#endif


/*! File 2: main.c
Contains static buffer allocation, configuration reporting and system initialization. */

#include "config.h"
#include <stdio.h>
#include <inttypes.h>
#include <string.h>

/* Private static UART buffers */
static uint8_t rx_buffer[UART_RX_BUFFER_SIZE];
static uint8_t tx_buffer[UART_TX_BUFFER_SIZE];

/* Verify actual buffer sizes */
_Static_assert(sizeof(rx_buffer) + sizeof(tx_buffer) ==
               TOTAL_BUFFER_SIZE,
               "Buffer size mismatch");

/* Display firmware configuration */
void Config_Print(void)
{
    puts("--- Firmware Configuration ---\n");

    printf("ADC Resolution    : %u bits\n",
           (unsigned)ADC_RESOLUTION_BITS);

