/*

Exercise 155: 
	Structure Serialization and Deserialization
Difficulty: 
	Advanced
Concepts: 
	Binary data encoding, decoding, endianness, byte manipulation, buffer validation, checksum and portable data representation.


1. Objective
	Develop a sensor telemetry system that converts structure data into a portable binary byte stream (serialization) and reconstructs the original structure from that byte stream (deserialization).

*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#define FRAME_SIZE    10U
#define FRAME_HEADER  0xAAU
#define ADC_MAX_VALUE 4095U

typedef struct {
    uint8_t sensor_id;
    uint32_t timestamp;
    uint16_t adc_value;
    uint8_t status;
} SensorData_t;

typedef enum {
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_ID,
    STATUS_INVALID_VALUE,
    STATUS_BUFFER_TOO_SMALL,
    STATUS_INVALID_LENGTH,
    STATUS_INVALID_HEADER,
    STATUS_CHECKSUM_ERROR
} Status_t;

Status_t Sensor_Validate(const SensorData_t *sensor)
{
    if (sensor == NULL)
        return STATUS_NULL_POINTER;
    if (sensor->sensor_id == 0U)
        return STATUS_INVALID_ID;
    if (sensor->adc_value > ADC_MAX_VALUE || sensor->status > 1U)
        return STATUS_INVALID_VALUE;
    return STATUS_SUCCESS;
}

Status_t CalculateChecksum(const uint8_t *buffer,
                           size_t length, uint8_t *checksum)
{
    if (buffer == NULL || checksum == NULL)
        return STATUS_NULL_POINTER;
    uint8_t sum = 0U;
    for (size_t i = 0U; i < length; ++i)
        sum = (uint8_t)(((uint32_t)sum + buffer[i]) & 0xFFU);
    *checksum = sum;
    return STATUS_SUCCESS;
}

Status_t Sensor_Serialize(const SensorData_t *sensor,
                         uint8_t *buffer, size_t capacity,
                         size_t *written)
{
    if (sensor == NULL || buffer == NULL || written == NULL)
        return STATUS_NULL_POINTER;
    if (capacity < FRAME_SIZE)
        return STATUS_BUFFER_TOO_SMALL;
    Status_t result = Sensor_Validate(sensor);
    if (result != STATUS_SUCCESS)
        return result;

    uint32_t ts = sensor->timestamp;
    uint16_t adc = sensor->adc_value;
    uint8_t frame[FRAME_SIZE] = {
        FRAME_HEADER, sensor->sensor_id,
        (uint8_t)(ts >> 24U), (uint8_t)(ts >> 16U),
        (uint8_t)(ts >> 8U),  (uint8_t)ts,
        (uint8_t)(adc >> 8U), (uint8_t)adc,
        sensor->status, 0U
    };
    result = CalculateChecksum(frame, FRAME_SIZE - 1U, &frame[9]);
    if (result != STATUS_SUCCESS)
        return result;

    /* Commit only after validation and encoding. */
    for (size_t i = 0U; i < FRAME_SIZE; ++i)
        buffer[i] = frame[i];
    *written = FRAME_SIZE;
    return STATUS_SUCCESS;
}

Status_t Sensor_Deserialize(const uint8_t *buffer,
                           size_t length, SensorData_t *sensor)
{
    if (buffer == NULL || sensor == NULL)
        return STATUS_NULL_POINTER;
    if (length != FRAME_SIZE)
        return STATUS_INVALID_LENGTH;
    if (buffer[0] != FRAME_HEADER)
        return STATUS_INVALID_HEADER;

    uint8_t checksum;
    Status_t result = CalculateChecksum(buffer, FRAME_SIZE - 1U,
                                        &checksum);
    if (result != STATUS_SUCCESS)
        return result;
    if (checksum != buffer[9])
        return STATUS_CHECKSUM_ERROR;

    SensorData_t temp = {
        .sensor_id = buffer[1],
        .timestamp = ((uint32_t)buffer[2] << 24U) |
                     ((uint32_t)buffer[3] << 16U) |
                     ((uint32_t)buffer[4] << 8U) |
                     (uint32_t)buffer[5],
        .adc_value = (uint16_t)(((uint32_t)buffer[6] << 8U) |
                               (uint32_t)buffer[7]),
        .status = buffer[8]
    };
    result = Sensor_Validate(&temp);
    if (result != STATUS_SUCCESS)
        return result;
    *sensor = temp;
    return STATUS_SUCCESS;
}

Status_t Sensor_Compare(const SensorData_t *a,
                       const SensorData_t *b, bool *equal)
{
    if (a == NULL || b == NULL || equal == NULL)
        return STATUS_NULL_POINTER;
    Status_t result = Sensor_Validate(a);
    if (result != STATUS_SUCCESS)
        return result;
    result = Sensor_Validate(b);
    if (result != STATUS_SUCCESS)
        return result;
    *equal = a->sensor_id == b->sensor_id &&
             a->timestamp == b->timestamp &&
             a->adc_value == b->adc_value &&
             a->status == b->status;
    return STATUS_SUCCESS;
}

void Sensor_Print(const SensorData_t *sensor)
{
    if (Sensor_Validate(sensor) != STATUS_SUCCESS)
        return;
    printf("Sensor ID : %u\n", (unsigned)sensor->sensor_id);
    printf("Timestamp : %" PRIu32 "\n", sensor->timestamp);
    printf("ADC Value : %u\n", (unsigned)sensor->adc_value);
    printf("Status    : %u\n", (unsigned)sensor->status);
}

void Frame_Print(const uint8_t *buffer, size_t length)
{
    if (buffer == NULL)
        return;
    for (size_t i = 0U; i < length; ++i)
        printf("%s%02X", i == 0U ? "" : " ", (unsigned)buffer[i]);
    putchar('\n');
}

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Check failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

int main(void)
{
    const SensorData_t sensor = {1U, 1000U, 2500U, 1U};
    SensorData_t received = {0};
    uint8_t buffer[FRAME_SIZE] = {0};
    size_t written = 0U;
    bool equal = false;
    const uint8_t expected[FRAME_SIZE] = {
        0xAA, 0x01, 0x00, 0x00, 0x03, 0xE8, 0x09, 0xC4, 0x01, 0x64
    };

    puts("--- Original Sensor Data ---");
    Sensor_Print(&sensor);
    CHECK(Sensor_Serialize(&sensor, buffer, sizeof(buffer), &written)
          == STATUS_SUCCESS);
    CHECK(written == FRAME_SIZE && memcmp(buffer, expected, FRAME_SIZE) == 0);
    printf("\n--- Serialization ---\nBytes Written: %zu\n", written);
    Frame_Print(buffer, written);
    printf("Checksum: 0x%02X\n", (unsigned)buffer[9]);

    CHECK(Sensor_Deserialize(buffer, written, &received) == STATUS_SUCCESS);
    puts("\n--- Deserialization ---");
    Sensor_Print(&received);
    CHECK(Sensor_Compare(&sensor, &received, &equal) == STATUS_SUCCESS && equal);
    puts("Original and Received Data: EQUAL");

    puts("\n--- Error Simulation ---");
    buffer[0] = 0xBBU;
    CHECK(Sensor_Deserialize(buffer, written, &received) == STATUS_INVALID_HEADER);
    puts("Invalid Header    : INVALID_HEADER");
    buffer[0] = FRAME_HEADER;
    buffer[7] ^= 1U;
    CHECK(Sensor_Deserialize(buffer, written, &received) == STATUS_CHECKSUM_ERROR);
    puts("Corrupted Frame   : CHECKSUM_ERROR");
    buffer[7] ^= 1U;
    CHECK(Sensor_Serialize(&sensor, buffer, FRAME_SIZE - 1U, &written)
          == STATUS_BUFFER_TOO_SMALL);
    puts("Insufficient Size : BUFFER_TOO_SMALL");
    CHECK(Sensor_Deserialize(buffer, FRAME_SIZE - 1U, &received)
          == STATUS_INVALID_LENGTH);
    puts("Invalid Length    : INVALID_LENGTH");
    SensorData_t invalid = sensor;
    invalid.adc_value = 4096U;
    CHECK(Sensor_Serialize(&invalid, buffer, sizeof(buffer), &written)
          == STATUS_INVALID_VALUE);
    puts("Invalid ADC Value : INVALID_VALUE");
    CHECK(written == FRAME_SIZE && memcmp(buffer, expected, FRAME_SIZE) == 0);
    CHECK(Sensor_Compare(&sensor, &received, &equal) == STATUS_SUCCESS && equal);

    /* Valid checksum but invalid payload must still be rejected. */
    buffer[6] = 0x10U;
    buffer[7] = 0U;
    CHECK(CalculateChecksum(buffer, 9U, &buffer[9]) == STATUS_SUCCESS);
    CHECK(Sensor_Deserialize(buffer, FRAME_SIZE, &received) == STATUS_INVALID_VALUE);
    CHECK(Sensor_Compare(&sensor, &received, &equal) == STATUS_SUCCESS && equal);

    /* Boundary round trip and NULL checks. */
    const SensorData_t maximum = {UINT8_MAX, UINT32_MAX, ADC_MAX_VALUE, 1U};
    CHECK(Sensor_Serialize(&maximum, buffer, sizeof(buffer), &written) == STATUS_SUCCESS);
    CHECK(Sensor_Deserialize(buffer, written, &received) == STATUS_SUCCESS);
    CHECK(Sensor_Compare(&maximum, &received, &equal) == STATUS_SUCCESS && equal);
    CHECK(Sensor_Serialize(NULL, buffer, sizeof(buffer), &written) == STATUS_NULL_POINTER);
    CHECK(Sensor_Deserialize(NULL, FRAME_SIZE, &received) == STATUS_NULL_POINTER);
    CHECK(CalculateChecksum(NULL, 0U, &buffer[9]) == STATUS_NULL_POINTER);
    CHECK(Sensor_Compare(&sensor, &received, NULL) == STATUS_NULL_POINTER);
    puts("\nAll included checks: PASSED");
    puts("Serialization Status: COMPLETED");
    return EXIT_SUCCESS;
}
