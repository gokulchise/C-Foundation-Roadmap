Day 10 — Exercise 96: Capstone — Sensor-to-Actuator Firmware Simulation

Concepts: Modular drivers, cooperative scheduling, hysteresis, fault latching, watchdog supervision and diagnostic logging.

1. Objective
Write a complete C program to simulate an embedded temperature monitoring and cooling fan control system.

Integrate the major concepts from the previous exercises into a single firmware application.

2. System architecture

                        Mock Temperature Sensor 
                    Temperature + Communication status 
                                |
                        Sensor Driver Interface 
                      Context + Function Pointer 
                                |
                        Application Controller 
            Hysteresis Control          Fault Controller 
               30 C / 35 C               Latch + Reset 
            
            Task Scheduler                 Watchdog 
                100 ms                  Health supervision 
                                |
            Cooling Fan                 Diagnostic Log 
            GPIO actuator               UART status output 

3. Input

#define FAN_ON_THRESHOLD       (35)
#define FAN_OFF_THRESHOLD      (30)

#define SAMPLE_INTERVAL_MS     (100U)
#define HEALTH_WINDOW_MS       (100U)
#define LOG_CAPACITY           (10U)

#define FAN_PIN                (3U)

#define FAN_ON                 (1U)
#define FAN_OFF                (0U)

Simulate the following sensor readings:
Time	    Temperature	    Sensor status	Reset request
100 ms	    25°C	        SUCCESS	        No
200 ms	    32°C	        SUCCESS	        No
300 ms	    36°C	        SUCCESS	        No
400 ms	    38°C	        SUCCESS	        No
500 ms	    33°C	        SUCCESS	        No
600 ms	    —	            ERROR	        No
700 ms	    37°C	        SUCCESS	        No
800 ms	    37°C	        SUCCESS	        Yes
900 ms	    34°C	        SUCCESS	        No
1000 ms	    29°C	        SUCCESS	        No

Initial fan state: OFF.
Initial GPIO register: 0x00.

4. Control requirements
Condition	                            Action
Temperature ≥ 35°C	                    Fan ON
Temperature ≤ 30°C	                    Fan OFF
Temperature between thresholds	        Retain previous state
Sensor communication error	            Fan ON and latch fault
Sensor recovers without reset	        Retain fault latch and fan ON
Reset while sensor error exists	        Reject reset
Reset after sensor recovery	            Clear latch and resume hysteresis control
All monitored tasks healthy	            Refresh watchdog
Sensor communication failure	        Withhold watchdog refresh

For this simulated cooling system, the fault response is to turn the fan ON as a protective action.

5. Programming requirements
- Implement the following functional modules:
// Sensor driver 
SensorStatus_t Sensor_Read(
    const SensorDriver_t *driver,
    int16_t *temperature);

// GPIO driver 
uint8_t GPIO_WritePin(
    const GPIO_Driver_t *driver,
    uint8_t pin,
    uint8_t value);

// Application controller 
void System_Init(void);

void SensorTask(void);
void ControlTask(void);
void DiagnosticTask(void);

void System_ResetFault(void);

// Scheduler 
void Scheduler_Run(Task_t *tasks,
                   uint16_t task_count,
                   uint32_t current_tick);

// Watchdog 
void Watchdog_ReportHealth(uint8_t task_mask);

void Watchdog_Process(uint32_t current_tick);

// Diagnostic event log 
void Log_Add(uint32_t timestamp,
             EventType_t event);

void Log_Print(void);

Conditions:
- Use structures and function pointers for sensor and GPIO drivers.
- Schedule all three tasks every 100 ms in the order Sensor → Control → Diagnostic.
- Evaluate watchdog health after scheduled tasks execute.
- Use a circular buffer for diagnostic events.
- Log system startup, fan transitions, fault detection, watchdog failure and successful fault recovery.
- Preserve the last valid temperature during sensor failure.
- Validate pointer parameters and use rollover-safe tick arithmetic.
- Do not use blocking delays or dynamic memory allocation.

6. Expected output

[100 ms] Temp: 25 C | Fan: OFF | Latch: 0
[200 ms] Temp: 32 C | Fan: OFF | Latch: 0
[300 ms] Temp: 36 C | Fan: ON  | Latch: 0
[400 ms] Temp: 38 C | Fan: ON  | Latch: 0
[500 ms] Temp: 33 C | Fan: ON  | Latch: 0
[600 ms] Sensor Error | Fan: ON | Latch: 1
[600 ms] Watchdog Refresh Withheld
[700 ms] Temp: 37 C | Fan: ON  | Latch: 1
[800 ms] Fault Reset Successful
[800 ms] Temp: 37 C | Fan: ON  | Latch: 0
[900 ms] Temp: 34 C | Fan: ON  | Latch: 0
[1000 ms] Temp: 29 C | Fan: OFF | Latch: 0

Diagnostic Event Log:
[0 ms] SYSTEM_START
[300 ms] FAN_ON
[600 ms] SENSOR_ERROR
[600 ms] FAULT_LATCHED
[600 ms] WATCHDOG_FAILURE
[800 ms] FAULT_RESET
[1000 ms] FAN_OFF

System Summary:
Successful Sensor Reads : 9
Failed Sensor Reads     : 1
Fan ON Transitions      : 1
Fan OFF Transitions     : 1
Fault Events            : 1
Successful Fault Resets : 1
Watchdog Refreshes      : 9
Watchdog Failures       : 1
Final GPIO Register     : 0x00
Final Fan State         : OFF
Final Fault Latch       : 0

Firmware Simulation Status: COMPLETED

7. Hints
- Fault and hysteresis control:
if (fault_latched != 0U)
{
    fan_state = FAN_ON;
}
else if (temperature >= FAN_ON_THRESHOLD)
{
    fan_state = FAN_ON;
}
else if (temperature <= FAN_OFF_THRESHOLD)
{
    fan_state = FAN_OFF;
}

- Task lookup table:
Task_t tasks[] = {
    {SensorTask,     100U, 0U, 1U},
    {ControlTask,    100U, 0U, 1U},
    {DiagnosticTask, 100U, 0U, 1U}
};

- Watchdog health validation:
#define TASK_SENSOR       (1U << 0U)
#define TASK_CONTROL      (1U << 1U)
#define TASK_DIAGNOSTIC   (1U << 2U)

#define REQUIRED_TASKS    (0x07U)

Report sensor health only after a successful read. Report control and diagnostic health after their successful execution.

8. Expected system behaviour

                                  ________________________________________________________
        Fan ON      _____________|                                                        |_____
                                                          _______________
        Fault latch _____________________________________|               |______________________
                                                                          _______
        Reset       _____________________________________________________|       |______________

        Watchdog     ✔      ✔       ✔       ✔      ✔       X      ✔       ✔       ✔       ✔ 
                                                    
                    100     200     300     400     500     600     700     800     900     1000
                                                System tick (ms)

The fault remains latched from 600 ms until the explicit reset at 800 ms. The fan turns OFF at 1000 ms.

9. Integrated concepts
Previous exercise	Concept reused
87	                Modular GPIO driver
88	                Mock sensor driver
89	                Cooperative task scheduler
90	                Hysteresis controller
91	                Fault latch and recovery
92	                Watchdog supervision
93	                Validated configuration parameters
94	                Diagnostic event log
95	                UART diagnostic output

10. Short explanation

- Module	                    Purpose
Sensor driver	            Read temperature through a function pointer
GPIO driver	                Set or clear the fan control bit
Event log	                Store recent diagnostic events
Watchdog	                Verify successful task execution
System initialization	    Initialize variables and counters
Fault recovery	            Clear latched faults after sensor recovery
Sensor task	                Read temperature and detect communication errors
Control task	            Apply hysteresis and fault protection
Diagnostic task	            Display current system status
Scheduler	                Execute periodic tasks every 100 ms
Main application	        Integrate all firmware modules

Time complexity: O(n) per scheduler call, excluding task execution and log printing.

Practical application: 
    Embedded thermal management firmware for industrial controllers, power electronics and motor drives.

Implementation assumptions: 
    The hardware, sensor readings, UART output and watchdog refreshes are simulated. Hardware watchdog expiration is not simulated. The fan-ON fault response is an exercise-specific design decision, not a universal hardware safety strategy.

Your task: 
    Write the complete integrated C program implementing the sensor-to-actuator firmware simulation.
