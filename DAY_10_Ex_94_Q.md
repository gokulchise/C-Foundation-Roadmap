Day 10 — Exercise 94: Diagnostic Event Log

Concepts: Structures, enumerations, circular buffers, event logging and timestamps.

1. Objective
Write a C program to store firmware diagnostic events along with their timestamps in a fixed-size circular buffer.

When the buffer becomes full, overwrite the oldest event with the newest event.

2. Input
#define LOG_CAPACITY    (5U)

typedef enum
{
    EVENT_SYSTEM_START,
    EVENT_SENSOR_ERROR,
    EVENT_MOTOR_FAULT,
    EVENT_UART_TIMEOUT,
    EVENT_FAULT_RESET,
    EVENT_WATCHDOG_REFRESH,
    EVENT_SYSTEM_STOP

} EventType_t;

Simulate the following events:
Timestamp	    Event
0 ms	        SYSTEM_START
100 ms	        SENSOR_ERROR
200 ms	        MOTOR_FAULT
300 ms	        UART_TIMEOUT
400 ms	        FAULT_RESET
500 ms	        WATCHDOG_REFRESH
600 ms	        SYSTEM_STOP

3. Circular buffer operation

    Initially empty 
        Index 0     Index 1     Index 2     Index 3     Index 4 
          _           _            _          _           _   
          |
        Next write 

    After five events - Buffer full 
        Index 0     Index 1     Index 2     Index 3     Index 4 
          E1          E2          E3          E4          E5 
           |
        Next write 

    After sixth event - E1 overwritten 
        Index 0     Index 1     Index 2     Index 3     Index 4 
         (E6)         E2          E3          E4          E5 
                      |
                    Next write 

    After seventh event - E2 overwritten 
        Index 0    Index 1      Index 2     Index 3     Index 4 
          E6         (E7)          E3          E4         E5 
                                    |
                                Next write 

    Final chronological reading order:
        E3 -> E4 -> E5 -> E6 -> E7 

E1 and E2 are overwritten. Only the five most recent events are retained.


4. Programming requirements
- Define the event and log structures:
typedef struct
{
    uint32_t timestamp;
    EventType_t event;

} LogEntry_t;

typedef struct
{
    LogEntry_t entries[LOG_CAPACITY];

    uint8_t write_index;
    uint8_t count;
    uint32_t overwrite_count;

} EventLog_t;

- Implement the following functions:
void Log_Init(EventLog_t *log);

uint8_t Log_Add(EventLog_t *log,
                uint32_t timestamp,
                EventType_t event);

void Log_Print(const EventLog_t *log);

void Log_Clear(EventLog_t *log);

const char *Log_GetEventName(EventType_t event);

Conditions:
- Store a maximum of five events.
- Overwrite the oldest event when the buffer is full.
- Display events from oldest to newest.
- Count overwritten events.
- Validate "NULL" pointers and invalid event types.
- Return "1U" for successful insertion and "0U" for failure.
- Reset indices and counters when clearing the log.
- Do not use dynamic memory allocation.

5. Expected output

Diagnostic Event Log:
[200 ms] MOTOR_FAULT
[300 ms] UART_TIMEOUT
[400 ms] FAULT_RESET
[500 ms] WATCHDOG_REFRESH
[600 ms] SYSTEM_STOP

Total Events Stored : 5
Overwritten Events  : 2

Event Log Cleared
Total Events Stored : 0

Diagnostic Event Log Status: COMPLETED

6. Hints
- Store an event:
log->entries[log->write_index].timestamp = timestamp;
log->entries[log->write_index].event = event;

- Wrap the write index:
log->write_index =
    (log->write_index + 1U) % LOG_CAPACITY;

- Update the event count:
if (log->count < LOG_CAPACITY)
{
    log->count++;
}
else
{
    log->overwrite_count++;
}

- Calculate the oldest event index:
uint8_t oldest_index =
    (log->write_index + LOG_CAPACITY -
     log->count) % LOG_CAPACITY;

7. Test cases
Condition	            Expected result
Initialize log	        Count = 0
Add three events	    Count = 3
Add five events	        Buffer full
Add sixth event	        Oldest event overwritten
Add seventh event	    Overwrite count = 2
Invalid event type	    Insertion rejected
NULL log pointer	    Handled safely
Clear log	            All indices and counters reset

Time complexity: O(1) for insertion, O(n) for displaying events.
Memory complexity: O(n) for buffer storage, O(1) additional space.

Practical embedded applications: 
    Motor fault history, IGBT diagnostics, communication error tracking, watchdog monitoring and firmware debugging.

Remember: 
    A circular event log preserves recent diagnostic history without continuously increasing memory usage.

Implementation assumption: 
    Events are stored in RAM and displayed in insertion order. 
    Persistent storage and concurrent interrupt access are not included in this exercise.

