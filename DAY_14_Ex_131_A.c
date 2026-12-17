
/*! File 1: config.h
Contains board selection, build configuration and compile-time validation. */

#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

/* Supported boards */
#define BOARD_STM32F407 1
#define BOARD_MSP430    2

/* Default board selection */
#ifndef BOARD_TYPE
#define BOARD_TYPE BOARD_STM32F407
#endif

/* Default build mode */
#ifndef DEBUG_MODE
#define DEBUG_MODE 0
#endif

/* Validate build mode */
#if DEBUG_MODE != 0 && DEBUG_MODE != 1
#error "DEBUG_MODE must be 0 or 1"
#endif

/* Board-specific configuration */
#if BOARD_TYPE == BOARD_STM32F407

#define BOARD_NAME           "STM32F407"
#define CPU_CLOCK_HZ         UINT32_C(168000000)
#define ADC_RESOLUTION_BITS  12U
#define UART_BAUD_RATE       UINT32_C(115200)
#define SAMPLE_INTERVAL_MS   10U
#define ADC_TEST_INPUT       1024U

#elif BOARD_TYPE == BOARD_MSP430

#define BOARD_NAME           "MSP430G2553"
#define CPU_CLOCK_HZ         UINT32_C(16000000)
#define ADC_RESOLUTION_BITS  10U
#define UART_BAUD_RATE       UINT32_C(9600)
#define SAMPLE_INTERVAL_MS   100U
#define ADC_TEST_INPUT       512U

#else

#error "Unsupported board type"

#endif

/* Common configuration */
#define ADC_REFERENCE_MV UINT32_C(3300)

#define ADC_MAX_VALUE \
    ((UINT32_C(1) << ADC_RESOLUTION_BITS) - UINT32_C(1))

/* Build mode configuration */
#if DEBUG_MODE == 1

#define BUILD_NAME "DEBUG"

#else

#define BUILD_NAME "RELEASE"

#endif

#endif


/*! File 2: main.c
Contains common application logic for both hardware configurations.*/

#include "config.h"
#include <stdio.h>
#include <inttypes.h>

/* Display system configuration */
void System_PrintConfiguration(void)
{
    printf("Board             : %s\n", BOARD_NAME);

    printf("Build Mode        : %s\n", BUILD_NAME);

    printf("CPU Clock         : %" PRIu32 " Hz\n",
           CPU_CLOCK_HZ);

    printf("ADC Resolution    : %u bits\n",
           ADC_RESOLUTION_BITS);

    printf("ADC Maximum Value : %" PRIu32 "\n",
           ADC_MAX_VALUE);

    printf("ADC Reference     : %" PRIu32 " mV\n",
           ADC_REFERENCE_MV);

    printf("UART Baud Rate    : %" PRIu32 "\n",
           UART_BAUD_RATE);

    printf("Sampling Interval : %u ms\n\n",
           SAMPLE_INTERVAL_MS);
}

/* Initialize system */
void System_Init(void)
{
#if DEBUG_MODE == 1

    puts("[DEBUG] System initialized");

#endif
}

/* Process ADC measurement */
void Sensor_Process(uint16_t raw)
{
#if DEBUG_MODE == 1

    printf("[DEBUG] Processing ADC input: %u\n",
           (unsigned)raw);

#endif

    /* Validate ADC input */
    if (raw > ADC_MAX_VALUE)
    {
        puts("ADC Status        : INVALID_INPUT");

        return;
    }

    /* Convert ADC value to millivolts with rounding */
    uint32_t mv = ((uint32_t)raw * ADC_REFERENCE_MV +
                   ADC_MAX_VALUE / 2U) / ADC_MAX_VALUE;

    printf("ADC Voltage       : %" PRIu32 " mV\n", mv);

#if DEBUG_MODE == 1

    puts("[DEBUG] Sensor processing completed");

#endif
}

/* Run application */
void System_Run(void)
{
    Sensor_Process(ADC_TEST_INPUT);

    /* Deliberately invalid ADC sample */
    Sensor_Process((uint16_t)(ADC_MAX_VALUE + 1U));
}

/* Main function */
int main(void)
{
    puts("--- Conditional Compilation ---\n");

    System_PrintConfiguration();

    System_Init();

    System_Run();

    puts("\nSystem Status     : COMPLETED");

    return 0;
}
