#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include <string.h>
#include <assert.h>

/* Buffer operation status codes */
typedef enum
{
    BUFFER_SUCCESS,
    BUFFER_NULL_POINTER,
    BUFFER_OUT_OF_BOUNDS,
    BUFFER_INVALID_STATE

} BufferStatus_t;

/* Writer structure */
typedef struct
{
    uint8_t *data;
    size_t capacity;
    size_t position;

} BufferWriter_t;

/* Reader structure */
typedef struct
{
    const uint8_t *data;
    size_t length;
    size_t position;

} BufferReader_t;

/* Initialize writer */
BufferStatus_t Writer_Init(BufferWriter_t *writer,
                           uint8_t *data,
                           size_t capacity)
{
    if (writer == NULL || data == NULL)
        return BUFFER_NULL_POINTER;

    *writer = (BufferWriter_t){data, capacity, 0U};

    return BUFFER_SUCCESS;
}

/* Initialize reader */
BufferStatus_t Reader_Init(BufferReader_t *reader,
                           const uint8_t *data,
                           size_t length)
{
    if (reader == NULL || data == NULL)
        return BUFFER_NULL_POINTER;

    *reader = (BufferReader_t){data, length, 0U};

    return BUFFER_SUCCESS;
}

/* Common little-endian writer (width: 1, 2 or 4) */
static BufferStatus_t Writer_WriteLE(
    BufferWriter_t *writer,
    uint32_t value,
    size_t width)
{
    if (writer == NULL || writer->data == NULL)
        return BUFFER_NULL_POINTER;

    if (writer->position > writer->capacity)
        return BUFFER_INVALID_STATE;

    /* Validate available capacity */
    if (width > writer->capacity - writer->position)
        return BUFFER_OUT_OF_BOUNDS;

    /* Write least significant byte first */
    for (size_t i = 0U; i < width; ++i)
    {
        writer->data[writer->position + i] =
            (uint8_t)(value & UINT32_C(0xFF));

        value >>= 8;
    }

    writer->position += width;

    return BUFFER_SUCCESS;
}

/* Write an 8-bit value */
BufferStatus_t Writer_WriteU8(BufferWriter_t *writer,
                              uint8_t value)
{
    return Writer_WriteLE(writer, value, 1U);
}

/* Write a 16-bit little-endian value */
BufferStatus_t Writer_WriteU16LE(BufferWriter_t *writer,
                                 uint16_t value)
{
    return Writer_WriteLE(writer, value, 2U);
}

/* Write a 32-bit little-endian value */
BufferStatus_t Writer_WriteU32LE(BufferWriter_t *writer,
                                 uint32_t value)
{
    return Writer_WriteLE(writer, value, 4U);
}

/* Common little-endian reader (width: 1, 2 or 4) */
static BufferStatus_t Reader_ReadLE(
    BufferReader_t *reader,
    size_t width,
    uint32_t *value)
{
    if (reader == NULL ||
        reader->data == NULL ||
        value == NULL)
    {
        return BUFFER_NULL_POINTER;
    }

    if (reader->position > reader->length)
        return BUFFER_INVALID_STATE;

    /* Validate remaining bytes */
    if (width > reader->length - reader->position)
        return BUFFER_OUT_OF_BOUNDS;

    uint32_t decoded = 0U;

    /* Reconstruct the original integer */
    for (size_t i = 0U; i < width; ++i)
    {
        decoded |=
            (uint32_t)reader->data[reader->position + i]
            << (8U * i);
    }

    *value = decoded;

    reader->position += width;

    return BUFFER_SUCCESS;
}

/* Read an 8-bit value */
BufferStatus_t Reader_ReadU8(BufferReader_t *reader,
                             uint8_t *value)
{
    if (value == NULL)
        return BUFFER_NULL_POINTER;

    uint32_t decoded = 0U;

    BufferStatus_t status =
        Reader_ReadLE(reader, 1U, &decoded);

    if (status == BUFFER_SUCCESS)
        *value = (uint8_t)decoded;

    return status;
}

/* Read a 16-bit little-endian value */
BufferStatus_t Reader_ReadU16LE(BufferReader_t *reader,
                                uint16_t *value)
{
    if (value == NULL)
        return BUFFER_NULL_POINTER;

    uint32_t decoded = 0U;

    BufferStatus_t status =
        Reader_ReadLE(reader, 2U, &decoded);

    if (status == BUFFER_SUCCESS)
        *value = (uint16_t)decoded;

    return status;
}

/* Read a 32-bit little-endian value */
BufferStatus_t Reader_ReadU32LE(BufferReader_t *reader,
                                uint32_t *value)
{
    return Reader_ReadLE(reader, 4U, value);
}

/* Display telemetry information */
static void PrintTelemetry(uint8_t id,
                           uint16_t temp,
                           uint32_t time,
                           uint16_t voltage,
                           uint8_t status)
{
    printf("Device ID   : 0x%02X\n", (unsigned int)id);
    printf("Temperature : %u\n", (unsigned int)temp);
    printf("Timestamp   : %" PRIu32 "\n", time);
    printf("Voltage     : %u\n", (unsigned int)voltage);
    printf("Status      : 0x%02X\n", (unsigned int)status);
}

/* Main function */
int main(void)
{
    uint8_t buffer[16] = {0};

    const uint8_t device_id = 0xA1U, status = 0x01U;
    const uint16_t temperature = 2500U, voltage = 3300U;
    const uint32_t timestamp = 123456U;

    BufferWriter_t writer;
    BufferReader_t reader;

    puts("--- Safe Binary Buffer Reader and Writer ---\n");

    /* 1. Serialization */
    puts("--- Serialization ---\n");

    PrintTelemetry(device_id, temperature,
                   timestamp, voltage, status);

    assert(Writer_Init(&writer, buffer, sizeof(buffer))
           == BUFFER_SUCCESS);

    assert(Writer_WriteU8(&writer, device_id)
           == BUFFER_SUCCESS);

    assert(Writer_WriteU16LE(&writer, temperature)
           == BUFFER_SUCCESS);

    assert(Writer_WriteU32LE(&writer, timestamp)
           == BUFFER_SUCCESS);

    assert(Writer_WriteU16LE(&writer, voltage)
           == BUFFER_SUCCESS);

    assert(Writer_WriteU8(&writer, status)
           == BUFFER_SUCCESS);

    const uint8_t expected[] = {
        0xA1, 0xC4, 0x09, 0x40, 0xE2,
        0x01, 0x00, 0xE4, 0x0C, 0x01
    };

    assert(writer.position == sizeof(expected));

    assert(memcmp(buffer, expected, sizeof(expected)) == 0);

    puts("\nSerialized Buffer:");

    for (size_t i = 0U; i < writer.position; ++i)
    {
        printf("%s%02X",
               i == 0U ? "" : " ",
               (unsigned int)buffer[i]);
    }

    printf("\n\nBytes Written      : %zu\n",
           writer.position);

    printf("Remaining Capacity : %zu\n",
           writer.capacity - writer.position);

    /* 2. Deserialization */
    puts("\n--- Deserialization ---\n");

    uint8_t id = 0U, flags = 0U;
    uint16_t temp = 0U, mv = 0U;
    uint32_t time = 0U;

    assert(Reader_Init(&reader, buffer, writer.position)
           == BUFFER_SUCCESS);

    assert(Reader_ReadU8(&reader, &id)
           == BUFFER_SUCCESS);

    assert(Reader_ReadU16LE(&reader, &temp)
           == BUFFER_SUCCESS);

    assert(Reader_ReadU32LE(&reader, &time)
           == BUFFER_SUCCESS);

    assert(Reader_ReadU16LE(&reader, &mv)
           == BUFFER_SUCCESS);

    assert(Reader_ReadU8(&reader, &flags)
           == BUFFER_SUCCESS);

    PrintTelemetry(id, temp, time, mv, flags);

    printf("\nBytes Read      : %zu\n", reader.position);

    printf("Remaining Bytes : %zu\n",
           reader.length - reader.position);

    /* 3. Boundary tests */
    puts("\n--- Boundary Tests ---\n");

    /* NULL pointer validation */
    assert(Writer_Init(NULL, buffer, sizeof(buffer))
           == BUFFER_NULL_POINTER);

    assert(Writer_Init(&writer, NULL, 0U)
           == BUFFER_NULL_POINTER);

    assert(Reader_Init(NULL, buffer, sizeof(buffer))
           == BUFFER_NULL_POINTER);

    assert(Reader_Init(&reader, NULL, 0U)
           == BUFFER_NULL_POINTER);

    assert(Writer_WriteU8(NULL, 1U)
           == BUFFER_NULL_POINTER);

    assert(Reader_ReadU8(NULL, &id)
           == BUFFER_NULL_POINTER);

    assert(Reader_ReadU8(&reader, NULL)
           == BUFFER_NULL_POINTER);

    assert(Reader_ReadU16LE(&reader, NULL)
           == BUFFER_NULL_POINTER);

    assert(Reader_ReadU32LE(&reader, NULL)
           == BUFFER_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* Writer overflow validation */
    uint8_t small[2] = {0xAA, 0x55};

    BufferWriter_t w;
    BufferReader_t r;

    uint32_t output = 99U;

    assert(Writer_Init(&w, small, sizeof(small))
           == BUFFER_SUCCESS);

    assert(Writer_WriteU32LE(&w, UINT32_MAX)
           == BUFFER_OUT_OF_BOUNDS);

    puts("Writer Overflow Test     : PASSED");

    /* Reader boundary validation */
    assert(Reader_Init(&r, small, sizeof(small))
           == BUFFER_SUCCESS);

    assert(Reader_ReadU32LE(&r, &output)
           == BUFFER_OUT_OF_BOUNDS);

    assert(Reader_ReadU8(&reader, &id)
           == BUFFER_OUT_OF_BOUNDS);

    puts("Reader Boundary Test     : PASSED");

    /* Invalid cursor validation */
    BufferWriter_t bad_writer = {
        small, sizeof(small), SIZE_MAX
    };

    BufferReader_t bad_reader = {
        small, sizeof(small), SIZE_MAX
    };

    assert(Writer_WriteU8(&bad_writer, 1U)
           == BUFFER_INVALID_STATE);

    assert(Reader_ReadU32LE(&bad_reader, &output)
           == BUFFER_INVALID_STATE);

    puts("Invalid Cursor Test      : PASSED");

    /* Zero capacity validation */
    BufferWriter_t empty_writer;
    BufferReader_t empty_reader;

    assert(Writer_Init(&empty_writer, small, 0U)
           == BUFFER_SUCCESS);

    assert(Reader_Init(&empty_reader, small, 0U)
           == BUFFER_SUCCESS);

    assert(Writer_WriteU8(&empty_writer, 1U)
           == BUFFER_OUT_OF_BOUNDS);

    assert(Reader_ReadU32LE(&empty_reader, &output)
           == BUFFER_OUT_OF_BOUNDS);

    puts("Zero Capacity Test       : PASSED");

    /* Maximum value validation */
    uint8_t max_buffer[7] = {0};

    BufferWriter_t max_writer;
    BufferReader_t max_reader;

    uint8_t max8 = 0U;
    uint16_t max16 = 0U;
    uint32_t max32 = 0U;

    assert(Writer_Init(&max_writer, max_buffer,
                       sizeof(max_buffer))
           == BUFFER_SUCCESS);

    assert(Writer_WriteU8(&max_writer, UINT8_MAX)
           == BUFFER_SUCCESS);

    assert(Writer_WriteU16LE(&max_writer, UINT16_MAX)
           == BUFFER_SUCCESS);

    assert(Writer_WriteU32LE(&max_writer, UINT32_MAX)
           == BUFFER_SUCCESS);

    for (size_t i = 0U; i < sizeof(max_buffer); ++i)
        assert(max_buffer[i] == 0xFFU);

    assert(Reader_Init(&max_reader, max_buffer,
                       max_writer.position)
           == BUFFER_SUCCESS);

    assert(Reader_ReadU8(&max_reader, &max8)
           == BUFFER_SUCCESS);

    assert(Reader_ReadU16LE(&max_reader, &max16)
           == BUFFER_SUCCESS);

    assert(Reader_ReadU32LE(&max_reader, &max32)
           == BUFFER_SUCCESS);

    assert(max8 == UINT8_MAX &&
           max16 == UINT16_MAX &&
           max32 == UINT32_MAX);

    assert(max_reader.position == sizeof(max_buffer));

    puts("Maximum Value Test       : PASSED");

    /* State preservation validation */
    assert(w.position == 0U &&
           r.position == 0U &&
           output == 99U);

    assert(small[0] == 0xAAU &&
           small[1] == 0x55U);

    assert(bad_writer.position == SIZE_MAX &&
           bad_reader.position == SIZE_MAX);

    assert(empty_writer.position == 0U &&
           empty_reader.position == 0U);

    assert(writer.position == 10U &&
           reader.position == 10U);

    assert(writer.data == buffer &&
           reader.data == buffer);

    assert(writer.capacity == sizeof(buffer) &&
           reader.length == 10U);

    assert(memcmp(buffer, expected, sizeof(expected)) == 0);

    puts("State Preservation Test  : PASSED");

    /* Round-trip validation */
    assert(id == device_id &&
           temp == temperature &&
           time == timestamp &&
           mv == voltage &&
           flags == status);

    puts("Round Trip Test          : PASSED");

    puts("\nBinary Buffer Status: COMPLETED");

    return 0;
}