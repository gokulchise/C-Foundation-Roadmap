
Day 10 — Exercise 92: Watchdog Health Supervision

Concepts: Watchdog timers, task health monitoring, bit manipulation, bitmasks and fault detection.

1. Objective
Write a C program to supervise three firmware tasks using a watchdog health-monitoring mechanism.

Refresh the watchdog only when all required tasks have reported successful execution within a 100 ms monitoring window.

2. Input
#define TASK_SENSOR     (1U << 0U)
#define TASK_CONTROL    (1U << 1U)
#define TASK_UART       (1U << 2U)

#define REQUIRED_TASKS  (TASK_SENSOR  | \
                         TASK_CONTROL | \
                         TASK_UART)

#define HEALTH_WINDOW_MS    (100U)

Simulate the following monitoring windows:
Window	    Sensor	    Control	    UART
1	        Healthy	    Healthy	    Healthy
2	        Healthy	    Healthy	    Failed
3	        Healthy	    Healthy	    Healthy
4	        Failed	    Healthy	    Failed
5	        Healthy	    Healthy	    Healthy

3. Watchdog supervision mechanism

    Sensor Task         Control Task        UART Task 
        Bit 0               Bit 1           Bit 2 
        0x01                0x02            0x04 
                            |
                    Health Bitmask 
    B7      B6      B5      B4      B3      B2      B1      B0 
    0       0       0       0       0       1       1       1 
                    Required mask = 0x07 
                            |
                    All required tasks healthy?
                            |
                ____________|____________
               |                         |
             YES                        NO 
               |                         |
        Refresh Watchdog            Withhold Refresh

4. Programming requirements
- Define the watchdog structure:
typedef struct
{
    uint8_t health_mask;
    uint32_t previous_tick;
    uint32_t refresh_count;
    uint32_t failure_count;

} Watchdog_t;

- Implement the following functions:
void Watchdog_Init(Watchdog_t *watchdog,
                   uint32_t current_tick);

void Watchdog_ReportHealth(Watchdog_t *watchdog,
                           uint8_t task_mask);

void Watchdog_Refresh(void);

void Watchdog_Process(Watchdog_t *watchdog,
                      uint32_t current_tick);

Conditions:
- Initialize the health mask and counters to zero.
- Report task health using bitwise OR.
- Check task health every 100 ms.
- Refresh only when all required task bits are set.
- Count successful refreshes and failed monitoring windows.
- Clear the health mask after every completed window.
- Validate NULL pointers and ignore unknown task bits.
- Handle tick rollover using unsigned subtraction.
- Do not use blocking delays or dynamic memory allocation.

5. Expected output
[100 ms] Health Mask: 0x07
Watchdog Refreshed

[200 ms] Health Mask: 0x03
Watchdog Refresh Withheld

[300 ms] Health Mask: 0x07
Watchdog Refreshed

[400 ms] Health Mask: 0x02
Watchdog Refresh Withheld

[500 ms] Health Mask: 0x07
Watchdog Refreshed

Total Watchdog Refreshes : 3
Total Health Failures    : 2

Watchdog Supervision Status: COMPLETED

6. Hints
- Report task health:
watchdog->health_mask |=
    (task_mask & REQUIRED_TASKS);

- Check the monitoring interval:
if ((uint32_t)(current_tick -
    watchdog->previous_tick) >= HEALTH_WINDOW_MS)

- Verify all required tasks:
if ((watchdog->health_mask & REQUIRED_TASKS)
    == REQUIRED_TASKS)
{
    Watchdog_Refresh();
    watchdog->refresh_count++;
}
else
{
    watchdog->failure_count++;
}

- Prepare for the next monitoring window:
watchdog->health_mask = 0U;
watchdog->previous_tick = current_tick;

7. Test cases
Health mask	    Healthy tasks	            Expected action
0x07	        All tasks	                Refresh
0x03	        Sensor, Control	            Withhold
0x05	        Sensor, UART	            Withhold
0x02	        Control only	            Withhold
0x00	        None	                    Withhold
0xFF	        All required bits set	    Refresh
NULL pointer	Invalid input	            Return safely

Time complexity: O(1) per operation.
Auxiliary space: O(1).

Practical embedded applications: 
    Bare-metal firmware, RTOS task monitoring, motor controllers, industrial automation and system hang detection.

Remember: 
    A watchdog should be refreshed based on verified system health, not simply because the main loop is executing.

Implementation assumption: 
    This exercise simulates watchdog refreshes using printf(). Health reports are processed before each window evaluation. 
    Actual hardware watchdog expiration and MCU reset behaviour are not simulated.
