Exercise 126: Capstone — Memory-Efficient Sensor Data Logger

Concepts: Structure optimization, internal linkage, external linkage, static memory allocation, object lifetime and linker map analysis.

1. Objective
Develop a modular, memory-efficient sensor data logger using optimized structures, private static storage and safe public APIs.

The logger must store, retrieve and clear sensor records without dynamic memory allocation.

2. Project structure
Exercise_126/
├── main.c
├── logger.h
├── logger.c
├── config.h
└── config.c


3. Input
- Optimized sensor record:
typedef struct
{
    uint32_t timestamp;
    uint16_t temperature;
    uint16_t humidity;
    uint8_t  sensor_id;
    uint8_t  status;

} SensorRecord_t;


Temperature and humidity are represented using fixed-point values with a scaling factor of 100.

- Configuration:
#define LOGGER_CAPACITY 5U

extern const uint16_t temperature_limit;
extern const uint16_t humidity_limit;


- Private logger variables:
static SensorRecord_t records[LOGGER_CAPACITY];

static size_t record_count = 0U;


- Sensor input data:
Timestamp (ms)	    Temperature	    Humidity	Sensor ID
    1000	        25.50°C	        60.00%	        1
    2000	        27.00°C	        65.00%	        2
    3000	        42.00°C	        70.00%	        1
    4000	        28.50°C	        85.00%	        2
    5000	        26.00°C	        62.00%	        1
    6000	        29.00°C	        64.00%	        2

4. Programming requirements
- Status codes:
typedef enum
{
    LOGGER_SUCCESS,
    LOGGER_FULL,
    LOGGER_EMPTY,
    LOGGER_INVALID_INDEX,
    LOGGER_INVALID_VALUE,
    LOGGER_NULL_POINTER

} LoggerStatus_t;


- Public APIs — logger.h:
void Logger_Init(void);

LoggerStatus_t Logger_Add(
    const SensorRecord_t *record);

LoggerStatus_t Logger_Get(
    size_t index, SensorRecord_t *record);

LoggerStatus_t Logger_GetLatest(
    SensorRecord_t *record);

size_t Logger_GetCount(void);

size_t Logger_GetCapacity(void);

size_t Logger_GetMemoryUsage(void);

void Logger_Clear(void);


- Private functions — logger.c:
static bool Logger_IsValid(
    const SensorRecord_t *record);

static uint8_t Logger_EvaluateStatus(
    const SensorRecord_t *record);


Conditions:
- Accept temperatures from 0°C to 100°C and humidity from 0% to 100%.
- Accept sensor IDs from 1 to 4.
- Temperature limit: 40°C.
- Humidity limit: 80%.
- Status 0: NORMAL.
- Status 1: HIGH_TEMPERATURE.
- Status 2: HIGH_HUMIDITY.
- Status 3: Both limits reached or exceeded.
- Calculate status internally instead of trusting the input status.
- Reject new records when the logger is full.
- Validate pointers and array indices.
- Return records by copying into caller-owned memory.
- Preserve existing records and output parameters on failure.
- Clear the logger by resetting its record count.

5. Module architecture

                                    main.c 
                                Application and verification 
                                        |
                                    Public API calls 

                                    logger.h 
                                Public interfaces and status codes 
                                        |
            logger.c                                        config.c 
            Private static storage                          Shared read-only configuration 

                        Record[0]                           Temperature limit   = 40 C 
                        Record[1]                           Humidity limit      = 80%
                        Record[2]                           
                        Record[3]                           Access through extern declrations in "config.h"
                        Record[4]
            5 records x 12 bytes


6. Expected output
--- Memory-Efficient Sensor Data Logger ---

Logger Initialized

Capacity          : 5 records
Record Size       : 12 bytes
Record Buffer     : 60 bytes

--- Adding Sensor Records ---

Record 1 : SUCCESS
Record 2 : SUCCESS
Record 3 : SUCCESS
Record 4 : SUCCESS
Record 5 : SUCCESS
Record 6 : LOGGER_FULL

--- Stored Sensor Records ---

Time   ID   Temp    Humidity  Status
1000   1    25.50   60.00     NORMAL
2000   2    27.00   65.00     NORMAL
3000   1    42.00   70.00     HIGH_TEMPERATURE
4000   2    28.50   85.00     HIGH_HUMIDITY
5000   1    26.00   62.00     NORMAL

--- Memory Analysis ---

Original Record Size : 16 bytes
Optimized Record Size: 12 bytes
Original Buffer Size : 80 bytes
Optimized Buffer Size: 60 bytes
Memory Saved         : 20 bytes
Memory Reduction     : 25.00%

--- Verification ---

Initialization Test     : PASSED
Record Storage Test     : PASSED
Record Retrieval Test   : PASSED
Latest Record Test      : PASSED
Full Buffer Test        : PASSED
Empty Buffer Test       : PASSED
Invalid Value Test      : PASSED
Invalid Index Test      : PASSED
NULL Pointer Test       : PASSED
Combined Status Test    : PASSED
State Preservation Test : PASSED
Memory Optimization Test: PASSED
Clear Logger Test       : PASSED

Capstone Status: COMPLETED


7. Memory optimization
- Use the following structure for comparison:
typedef struct
{
    uint8_t  sensor_id;
    uint32_t timestamp;
    uint8_t  status;
    uint16_t temperature;
    uint16_t humidity;

} SensorRecordOriginal_t;

    Original record buffer      = 80 bytes 
    Optimized record buffer     = 60 bytes

    Memory saved                = 20 bytes 
    Memory reduction            = 25% 
    Records stored              = 5 
    Heap allocation             = 0 bytes 

 Expected sizes under conventional 4-byte structure alignment. Buffer sizes exclude the record counter and other module overhead.

8. Test cases
Operation	                                Expected result
Initialize logger	                        Count = 0
Add valid record	                        SUCCESS
Add sixth record	                        LOGGER_FULL
Temperature = 42°C	                        Status = 1
Humidity = 85%	                            Status = 2
Temperature = 45°C, humidity = 90%	        Status = 3
Humidity = 110%	                            LOGGER_INVALID_VALUE
Retrieve index 0	                        First record
Retrieve index 5	                        LOGGER_INVALID_INDEX
Retrieve latest record	                    Last stored record
Retrieve from empty logger	                LOGGER_EMPTY
NULL record pointer	                        LOGGER_NULL_POINTER
Clear logger	                            Count = 0

9. Hints
- Copy a record into private storage:
records[record_count] = *record;

records[record_count].status =
    Logger_EvaluateStatus(record);

++record_count;


- Safe record retrieval:
*record = records[index];


- Generate linker map and stack usage reports:
gcc -std=c11 -O0 -Wall -Wextra -Wpedantic \
    -fstack-usage -Wl,-Map=ex126.map \
    main.c logger.c config.c -o ex126

./ex126


- Analyze memory placement:
size -A ex126

nm -S --size-sort ex126

objdump -h ex126

Time complexity: 
    O(1) per logger API operation.
Storage complexity: 
    O(N), where N is the configured logger capacity.
Dynamic memory allocation: 
    None.

Implementation assumptions: 
    Fixed-capacity, single-threaded logger with simulated sensor inputs. Clearing the logger logically removes records but does not erase their underlying memory. Actual structure sizes must be verified on the target compiler.

Practical application: 
    Industrial sensor monitoring, environmental monitoring, STM32 data acquisition and diagnostic event logging.