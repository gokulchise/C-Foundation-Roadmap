/*
File 1: config.h
Board selection, configuration constants and compile-time validation.

*/

#ifndef EX136_CONFIG_H
#define EX136_CONFIG_H

#include <stdint.h>
#include <limits.h>

/* Supported boards */
#define BOARD_STM32F407 1
#define BOARD_MSP430    2

/* Default configuration */
#ifndef BOARD_TYPE
#define BOARD_TYPE BOARD_STM32F407
#endif

#ifndef DEBUG_ENABLE
#define DEBUG_ENABLE 1
#endif

#if DEBUG_ENABLE != 0 && DEBUG_ENABLE != 1
#error "Invalid DEBUG_ENABLE"
#endif

/* Board-specific configuration */
#if BOARD_TYPE == BOARD_STM32F407

#define BOARD_NAME          "STM32F407"
#define ADC_RESOLUTION_BITS 12U
#define UART_BAUD_RATE      UINT32_C(115200)

#elif BOARD_TYPE == BOARD_MSP430

#define BOARD_NAME          "MS430G2553"
#define ADC_RESOLUTION_BITS 10U
#define UART_BAUD_RATE      UINT32_C(9600)

#undef BOARD_NAME
#define BOARD_NAME          "MSP430G2553"

#else

#error "Unsupported board type"

#endif

/* Common configuration */
#define ADC_REFERENCE_MV UINT32_C(3300)

#define ADC_MAX_VALUE \
    ((UINT32_C(1) << ADC_RESOLUTION_BITS) - UINT32_C(1))

#define TELEMETRY_SYNC 0xA5U

#ifndef FRAME_SIZE
#define FRAME_SIZE 4U
#endif

/* Compile-time configuration validation */
_Static_assert(CHAR_BIT == 8,
               "Requires 8-bit bytes");

_Static_assert(sizeof(uint8_t) == 1U &&
               sizeof(uint16_t) == 2U &&
               sizeof(uint32_t) == 4U,
               "Invalid integer sizes");

_Static_assert(ADC_RESOLUTION_BITS >= 8U &&
               ADC_RESOLUTION_BITS <= 16U,
               "Invalid ADC resolution");

_Static_assert(ADC_REFERENCE_MV >= 1000U &&
               ADC_REFERENCE_MV <= 5000U,
               "Invalid ADC reference");

_Static_assert(FRAME_SIZE == 4U,
               "Invalid telemetry frame size");

#endif

/*  
File 2: common.h
Common status codes and reusable macros.

*/
#ifndef EX136_COMMON_H
#define EX136_COMMON_H

#include <stdint.h>
#include <stddef.h>

/* Telemetry status codes */
typedef enum
{
    TELEMETRY_SUCCESS,
    TELEMETRY_NULL_POINTER,
    TELEMETRY_INVALID_ADC,
    TELEMETRY_BUFFER_TOO_SMALL,
    TELEMETRY_INVALID_FRAME,
    TELEMETRY_CHECKSUM_ERROR

} TelemetryStatus_t;

/* Stringification */
#define STRINGIFY_RAW(x) #x
#define STRINGIFY(x) STRINGIFY_RAW(x)

/* Token pasting */
#define CONCAT_RAW(a, b) a##b
#define CONCAT(a, b) CONCAT_RAW(a, b)

/* Byte extraction macros */
#define HIGH_BYTE(x) \
    ((uint8_t)(((uint32_t)(x) >> 8U) & 0xFFU))

#define LOW_BYTE(x) \
    ((uint8_t)((uint32_t)(x) & 0xFFU))

#endif

/*
File 3: diagnostic.h
Configurable variadic diagnostic macros.


*/
#ifndef EX136_DIAGNOSTIC_H
#define EX136_DIAGNOSTIC_H

#include "config.h"

#if DEBUG_ENABLE

#include <stdio.h>

/* Information logging */
#define LOG_INFO(...) do { \
    printf("[INFO] "); \
    printf(__VA_ARGS__); \
    putchar('\n'); \
} while (0)

/* Error logging */
#define LOG_ERROR(...) do { \
    printf("[ERROR] %s:%d: ", __FILE__, __LINE__); \
    printf(__VA_ARGS__); \
    putchar('\n'); \
} while (0)

#else

/* Disable diagnostic argument evaluation */
#define LOG_INFO(...)  do { } while (0)
#define LOG_ERROR(...) do { } while (0)

#endif

#endif

/*

File 4: adc.h
Type-checked ADC conversion using a static inline function.

*/
#ifndef EX136_ADC_H
#define EX136_ADC_H

#include "common.h"
#include "config.h"

/* Convert ADC raw value to millivolts */
static inline TelemetryStatus_t ADC_ConvertToMillivolts(
    uint16_t raw,
    uint16_t *millivolts)
{
    if (millivolts == NULL)
        return TELEMETRY_NULL_POINTER;

    if (raw > ADC_MAX_VALUE)
        return TELEMETRY_INVALID_ADC;

    /* Integer conversion with rounding */
    uint32_t mv =
        ((uint32_t)raw * ADC_REFERENCE_MV +
         ADC_MAX_VALUE / 2U) / ADC_MAX_VALUE;

    *millivolts = (uint16_t)mv;

    return TELEMETRY_SUCCESS;
}

#endif

/*
File 5: telemetry.h
Public telemetry module interfaces.

*/

#ifndef EX136_TELEMETRY_H
#define EX136_TELEMETRY_H

#include "common.h"

/* Encode ADC measurement */
TelemetryStatus_t Telemetry_Encode(
    uint16_t raw,
    uint8_t *frame,
    size_t capacity);

/* Decode telemetry frame */
TelemetryStatus_t Telemetry_Decode(
    const uint8_t *frame,
    size_t length,
    uint16_t *millivolts);

/* Calculate additive checksum */
uint8_t Telemetry_Checksum(
    const uint8_t *data,
    size_t length);

/* Display binary frame */
void Telemetry_PrintFrame(
    const uint8_t *frame,
    size_t length);

#endif

/*
File 6: telemetry.c
Complete telemetry encoding, decoding and checksum implementation.

*/

#include "telemetry.h"
#include "adc.h"
#include <stdio.h>

/* Calculate 8-bit additive checksum */
uint8_t Telemetry_Checksum(const uint8_t *data,
                           size_t length)
{
    uint8_t sum = 0U;

    if (data == NULL)
        return 0U;

    for (size_t i = 0U; i < length; ++i)
        sum = (uint8_t)(sum + data[i]);

    return sum;
}

/* Encode ADC measurement into binary frame */
TelemetryStatus_t Telemetry_Encode(
    uint16_t raw,
    uint8_t *frame,
    size_t capacity)
{
    if (frame == NULL)
        return TELEMETRY_NULL_POINTER;

    if (capacity < FRAME_SIZE)
        return TELEMETRY_BUFFER_TOO_SMALL;

    uint16_t mv;

    TelemetryStatus_t result =
        ADC_ConvertToMillivolts(raw, &mv);

    if (result != TELEMETRY_SUCCESS)
        return result;

    /* Construct frame after successful validation */
    frame[0] = TELEMETRY_SYNC;
    frame[1] = HIGH_BYTE(mv);
    frame[2] = LOW_BYTE(mv);

    frame[3] =
        Telemetry_Checksum(frame, FRAME_SIZE - 1U);

    return TELEMETRY_SUCCESS;
}

/* Decode and validate received frame */
TelemetryStatus_t Telemetry_Decode(
    const uint8_t *frame,
    size_t length,
    uint16_t *millivolts)
{
    if (frame == NULL || millivolts == NULL)
        return TELEMETRY_NULL_POINTER;

    /* Validate frame length and sync byte */
    if (length != FRAME_SIZE ||
        frame[0] != TELEMETRY_SYNC)
    {
        return TELEMETRY_INVALID_FRAME;
    }

    /* Validate checksum */
    if (Telemetry_Checksum(frame, FRAME_SIZE - 1U)
        != frame[3])
    {
        return TELEMETRY_CHECKSUM_ERROR;
    }

    /* Reconstruct voltage */
    uint16_t mv =
        (uint16_t)(((uint32_t)frame[1] << 8U) |
                   frame[2]);

    /* Validate decoded voltage */
    if (mv > ADC_REFERENCE_MV)
        return TELEMETRY_INVALID_FRAME;

    *millivolts = mv;

    return TELEMETRY_SUCCESS;
}

/* Display frame in hexadecimal format */
void Telemetry_PrintFrame(const uint8_t *frame,
                           size_t length)
{
    if (frame == NULL)
        return;

    for (size_t i = 0U; i < length; ++i)
    {
        printf("%02X%s",
               (unsigned)frame[i],
               i + 1U == length ? "" : " ");
    }

    putchar('\n');
}

/*
File 7: main.c
Application logic, board-specific samples and verification tests.

*/
#include "config.h"
#include "common.h"
#include "diagnostic.h"
#include "adc.h"
#include "telemetry.h"

#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>

/* Test macro remains active with NDEBUG */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, \
                "Test failed: %s (line %d)\n", \
                #c, __LINE__); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Board-specific ADC samples */
#if BOARD_TYPE == BOARD_STM32F407

static const uint16_t CONCAT(samples_, BOARD_TYPE)[] = {
    0U, 1024U, 2048U, 3072U, 4095U, 5000U
};

static const uint16_t expected_mv[] = {
    0U, 825U, 1650U, 2476U, 3300U
};

#else

static const uint16_t CONCAT(samples_, BOARD_TYPE)[] = {
    0U, 256U, 512U, 768U, 1023U, 5000U
};

static const uint16_t expected_mv[] = {
    0U, 826U, 1652U, 2477U, 3300U
};

#endif

/* Select generated sample array */
#define SAMPLES CONCAT(samples_, BOARD_TYPE)

/* Telemetry verification */
static void Test_Telemetry(void)
{
    uint8_t frame[FRAME_SIZE + 1U] = {0};

    /* Sentinel for buffer boundary verification */
    frame[FRAME_SIZE] = 0xCCU;

    uint16_t mv = 0U;

    const uint8_t full[] = {
        0xA5U, 0x0CU, 0xE4U, 0x95U
    };

    const uint8_t zero[] = {
        0xA5U, 0U, 0U, 0xA5U
    };

    /* 1. ADC conversion and round-trip tests */
    for (size_t i = 0U;
         i < sizeof(expected_mv) /
             sizeof(expected_mv[0]); ++i)
    {
        CHECK(ADC_ConvertToMillivolts(SAMPLES[i], &mv)
              == TELEMETRY_SUCCESS);

        CHECK(mv == expected_mv[i]);

        CHECK(Telemetry_Encode(SAMPLES[i], frame,
                              sizeof(frame))
              == TELEMETRY_SUCCESS);

        CHECK(frame[0] == TELEMETRY_SYNC &&
              frame[1] == HIGH_BYTE(mv) &&
              frame[2] == LOW_BYTE(mv));

        CHECK(frame[FRAME_SIZE] == 0xCCU);

        CHECK(Telemetry_Decode(frame, FRAME_SIZE, &mv)
              == TELEMETRY_SUCCESS);

        CHECK(mv == expected_mv[i]);
    }

    /* 2. Known frame verification */
    CHECK(memcmp(frame, full, FRAME_SIZE) == 0);

    CHECK(Telemetry_Encode(0U, frame, FRAME_SIZE)
          == TELEMETRY_SUCCESS);

    CHECK(memcmp(frame, zero, FRAME_SIZE) == 0);

    /* 3. Invalid ADC and NULL pointer tests */
    mv = 1234U;

    CHECK(ADC_ConvertToMillivolts(
              (uint16_t)(ADC_MAX_VALUE + 1U), &mv)
          == TELEMETRY_INVALID_ADC && mv == 1234U);

    CHECK(ADC_ConvertToMillivolts(0U, NULL)
          == TELEMETRY_NULL_POINTER);

    CHECK(Telemetry_Encode(5000U, frame, FRAME_SIZE)
          == TELEMETRY_INVALID_ADC);

    /* 4. Buffer capacity test */
    CHECK(Telemetry_Encode(0U, frame, FRAME_SIZE - 1U)
          == TELEMETRY_BUFFER_TOO_SMALL);

    CHECK(Telemetry_Encode(0U, NULL, FRAME_SIZE)
          == TELEMETRY_NULL_POINTER);

    /* Verify destination buffer preservation */
    CHECK(memcmp(frame, zero, FRAME_SIZE) == 0 &&
          frame[FRAME_SIZE] == 0xCCU);

    /* 5. Decoder NULL pointer tests */
    CHECK(Telemetry_Decode(NULL, FRAME_SIZE, &mv)
          == TELEMETRY_NULL_POINTER);

    CHECK(Telemetry_Decode(frame, FRAME_SIZE, NULL)
          == TELEMETRY_NULL_POINTER);

    /* 6. Invalid frame length tests */
    CHECK(Telemetry_Decode(frame, FRAME_SIZE - 1U, &mv)
          == TELEMETRY_INVALID_FRAME);

    CHECK(Telemetry_Decode(frame, FRAME_SIZE + 1U, &mv)
          == TELEMETRY_INVALID_FRAME);

    /* 7. Invalid sync byte test */
    frame[0] = 0U;

    CHECK(Telemetry_Decode(frame, FRAME_SIZE, &mv)
          == TELEMETRY_INVALID_FRAME);

    frame[0] = TELEMETRY_SYNC;

    /* 8. Corrupted checksum test */
    frame[3] ^= 1U;

    CHECK(Telemetry_Decode(frame, FRAME_SIZE, &mv)
          == TELEMETRY_CHECKSUM_ERROR);

    /* 9. Invalid voltage with valid checksum */
    frame[1] = 0xFFU;
    frame[2] = 0xFFU;

    frame[3] =
        Telemetry_Checksum(frame, FRAME_SIZE - 1U);

    CHECK(Telemetry_Decode(frame, FRAME_SIZE, &mv)
          == TELEMETRY_INVALID_FRAME);

    /* Verify output preservation */
    CHECK(mv == 1234U);

    /* 10. Macro expansion tests */
    CHECK(strcmp(STRINGIFY(SAMPLES),
                 BOARD_TYPE == BOARD_STM32F407 ?
                 "samples_1" : "samples_2") == 0);

    CHECK(HIGH_BYTE(0x1234U) == 0x12U &&
          LOW_BYTE(0x1234U) == 0x34U);

    /* 11. Diagnostic argument evaluation test */
    unsigned count = 0U;

    LOG_INFO("Diagnostic argument evaluations: %u",
             ++count);

    CHECK(count == (unsigned)DEBUG_ENABLE);

    puts("All telemetry tests: PASSED");
}

/* Main application */
int main(void)
{
    uint8_t frame[FRAME_SIZE];

    uint16_t mv = 0U;

    puts("--- Configurable Telemetry Module ---\n");

    /* Display board configuration */
    printf("Board             : %s\n", BOARD_NAME);

    printf("ADC Resolution    : %u bits\n",
           ADC_RESOLUTION_BITS);

    printf("ADC Maximum Value : %" PRIu32 "\n",
           ADC_MAX_VALUE);

    printf("Reference Voltage : %" PRIu32 " mV\n",
           ADC_REFERENCE_MV);

    printf("UART Baud Rate    : %" PRIu32 "\n",
           UART_BAUD_RATE);

    printf("Frame Size        : %zu bytes\n",
           sizeof(frame));

    printf("Debug Mode        : %s\n",
           DEBUG_ENABLE ? "ENABLED" : "DISABLED");

    LOG_INFO("Selected sample array: %s",
             STRINGIFY(SAMPLES));

    /* 1. Telemetry encoding */
    puts("\n--- Telemetry Encoding ---");

    puts("ADC     Voltage     Frame");

    for (size_t i = 0U;
         i < sizeof(SAMPLES) / sizeof(SAMPLES[0]); ++i)
    {
        printf("%-8u", (unsigned)SAMPLES[i]);

        if (Telemetry_Encode(SAMPLES[i],
                             frame, sizeof(frame))
            != TELEMETRY_SUCCESS)
        {
            puts("INVALID_ADC");

            LOG_ERROR("ADC input out of range");

            continue;
        }

        CHECK(Telemetry_Decode(frame, sizeof(frame), &mv)
              == TELEMETRY_SUCCESS);

        printf("%-6u mV   ", (unsigned)mv);

        Telemetry_PrintFrame(frame, sizeof(frame));
    }

    /* 2. Telemetry decoding */
    puts("\n--- Telemetry Decoding ---\n");

    CHECK(Telemetry_Encode(SAMPLES[2],
                           frame, sizeof(frame))
          == TELEMETRY_SUCCESS);

    printf("Received Frame : ");

    Telemetry_PrintFrame(frame, sizeof(frame));

    CHECK(Telemetry_Decode(frame, sizeof(frame), &mv)
          == TELEMETRY_SUCCESS);

    printf("Decoded Voltage: %u mV\n", (unsigned)mv);

    /* 3. Verification */
    puts("\n--- Verification ---\n");

    Test_Telemetry();

    puts("\nCapstone Status: COMPLETED");

    return EXIT_SUCCESS;
}