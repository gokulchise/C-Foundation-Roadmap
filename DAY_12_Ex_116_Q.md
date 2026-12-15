Exercise 116: Capstone — Safe Binary Buffer Reader and Writer

Concepts: Pointer safety, buffer management, serialization, deserialization, endianness and defensive programming.

1. Objective
Develop a reusable binary buffer reader and writer module that safely serializes and deserializes 8-bit, 16-bit and 32-bit unsigned integers using little-endian byte ordering.

2. Input
uint8_t buffer[16] = {0};

uint8_t  device_id   = 0xA1;
uint16_t temperature = 2500U;
uint32_t timestamp   = 123456U;
uint16_t voltage     = 3300U;
uint8_t  status      = 0x01;

- Define the buffer structures:
typedef struct
{
    uint8_t *data;
    size_t capacity;
    size_t position;

} BufferWriter_t;

typedef struct
{
    const uint8_t *data;
    size_t length;
    size_t position;

} BufferReader_t;

- Define the status codes:
typedef enum
{
    BUFFER_SUCCESS,
    BUFFER_NULL_POINTER,
    BUFFER_OUT_OF_BOUNDS,
    BUFFER_INVALID_STATE

} BufferStatus_t;

3. Programming requirements
- Writer APIs:
BufferStatus_t Writer_Init(
    BufferWriter_t *writer,
    uint8_t *data,
    size_t capacity);

BufferStatus_t Writer_WriteU8(
    BufferWriter_t *writer, uint8_t value);

BufferStatus_t Writer_WriteU16LE(
    BufferWriter_t *writer, uint16_t value);

BufferStatus_t Writer_WriteU32LE(
    BufferWriter_t *writer, uint32_t value);

- Reader APIs:
BufferStatus_t Reader_Init(
    BufferReader_t *reader,
    const uint8_t *data,
    size_t length);

BufferStatus_t Reader_ReadU8(
    BufferReader_t *reader, uint8_t *value);

BufferStatus_t Reader_ReadU16LE(
    BufferReader_t *reader, uint16_t *value);

BufferStatus_t Reader_ReadU32LE(
    BufferReader_t *reader, uint32_t *value);

Common requirements:
- Validate all pointer parameters and cursor states.
- Prevent buffer overflow and out-of-bounds reading.
- Automatically advance the cursor after successful operations.
- Validate the entire operation before modifying memory.
- Preserve buffer contents, output values and cursor positions on failure.
- Avoid unaligned typed-pointer access and strict aliasing violations.
- Do not use dynamic memory allocation.

4. Binary packet representation

    Serialized sensor telemetry packet — 10 bytes

    0       1       2       3       4       5       6       7       8       9 
    A1      C4      09      40      E2      01      00      E4      0C      01 
   |__|     |_______|       |________________________|      |_______|      |__|
    ID        Temp                 Time stamp                Voltage       Status 
  1 byte     2 bytes                 4 bytes                 2 bytes        1 Byte 

  Buffer capacity:      16 bytes 
  Bytes written:        10 bytes 
  Remaining capacity:   6 bytes 

5. Expected output
--- Safe Binary Buffer Reader and Writer ---

--- Serialization ---

Device ID   : 0xA1
Temperature : 2500
Timestamp   : 123456
Voltage     : 3300
Status      : 0x01

Serialized Buffer:
A1 C4 09 40 E2 01 00 E4 0C 01

Bytes Written      : 10
Remaining Capacity : 6

--- Deserialization ---

Device ID   : 0xA1
Temperature : 2500
Timestamp   : 123456
Voltage     : 3300
Status      : 0x01

Bytes Read      : 10
Remaining Bytes : 0

--- Boundary Tests ---

NULL Pointer Test        : PASSED
Writer Overflow Test     : PASSED
Reader Boundary Test     : PASSED
Invalid Cursor Test      : PASSED
Zero Capacity Test       : PASSED
Maximum Value Test       : PASSED
State Preservation Test  : PASSED
Round Trip Test          : PASSED

Binary Buffer Status: COMPLETED

6. Test cases
Operation	                                    Expected result
Write 0xA1 as U8	                            A1
Write 2500 as U16LE	                            C4 09
Write 123456 as U32LE	                        40 E2 01 00
Write UINT32_MAX	                            FF FF FF FF
Write 4 bytes with 2 bytes available	        OUT_OF_BOUNDS
Read 4 bytes with 2 bytes remaining	            OUT_OF_BOUNDS
Read from an exhausted buffer	                OUT_OF_BOUNDS
Cursor position greater than length/capacity	INVALID_STATE
Read/write with zero capacity or length	        OUT_OF_BOUNDS
NULL pointer	                                NULL_POINTER
Serialize and deserialize	                    Original values restored

7. Hints
- Safe capacity validation:
if (required > writer->capacity - writer->position)
{
    return BUFFER_OUT_OF_BOUNDS;
}

Validate the cursor state before subtraction.

- Write a 16-bit little-endian value:
writer->data[writer->position] =
    (uint8_t)value;

writer->data[writer->position + 1U] =
    (uint8_t)(value >> 8);

writer->position += 2U;

- Read a 16-bit little-endian value:
*value = (uint16_t)(
    (uint32_t)reader->data[reader->position] |
    ((uint32_t)reader->data[reader->position + 1U] << 8)
);

reader->position += 2U;

- Initialize the reader using only the serialized bytes:
Reader_Init(&reader, buffer, writer.position);

8. Practical embedded applications
Application	                Purpose
UART	                    Binary packet encoding and decoding
SPI	                        Peripheral communication
CAN	                        Signal serialization
EEPROM	                    Configuration storage
IoT	                        Sensor telemetry packets
Industrial firmware	        Reusable communication middleware

Time complexity: O(1) per fixed-width read/write operation.
Auxiliary space: O(1).

Implementation assumptions: 
    Use an 8-bit-byte platform, explicit little-endian encoding, valid backing buffers and non-overlapping cursor metadata and output objects. Zero-length buffers are allowed with non-NULL data pointers. Failure preservation applies to each individual API operation, not an entire multi-field packet transaction.

Remember: 
    Validate → Check capacity → Encode/Decode → Update cursor.
