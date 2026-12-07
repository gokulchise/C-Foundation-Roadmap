Exercise 77 — Nonblocking Tick Scheduler

Concepts: System tick, task scheduling, nonblocking execution and timer rollover.

1. Objective
Write a C program to execute multiple periodic tasks using a millisecond system tick without blocking the main program.

2. Input
Task	                Execution interval
LED Toggle	            100 ms
Sensor Read	            250 ms
UART Transmit	        500 ms

Simulation duration: 1000 ms.
System tick resolution: 1 ms.

3. Visual representation

    Nonblocking task scheduling timeline:

                    0         250         500         750         1000

        LED Toggle      +    +    +    +    +    +   +    +    +    +    
            100 ms 

        Sensor Read 
            250 ms             +            +           +           +

        UART TX 
            500 ms                          +                       +

                                    System tick (ms)
Each marker represents a task execution. All three tasks operate independently using the same system tick.
- LED executions = 10 
- Sensor exeuctions = 4 
- UART executions = 2 

4. Programming requirements
- Implement the following functions:
void LEDTask(void);
void SensorTask(void);
void UARTTask(void);
void SchedulerRun(uint32_t current_tick);

Conditions:
- Use uint32_t for tick variables.
- Maintain a separate previous tick for each task.
- Execute tasks only when their intervals expire.
- Handle system tick rollover using unsigned subtraction.
- Do not use delay(), HAL_Delay() or blocking wait loops.
- Simulate system ticks from 0 to 1000 ms, inclusive.
For this exercise, initialize previous ticks to zero and execute LED, Sensor and UART tasks in that order when multiple tasks are due.

5. Expected output

[100 ms] LED Toggled
[200 ms] LED Toggled
[250 ms] Sensor Read
[300 ms] LED Toggled
[400 ms] LED Toggled
[500 ms] LED Toggled
[500 ms] Sensor Read
[500 ms] UART Transmitted
[600 ms] LED Toggled
[700 ms] LED Toggled
[750 ms] Sensor Read
[800 ms] LED Toggled
[900 ms] LED Toggled
[1000 ms] LED Toggled
[1000 ms] Sensor Read
[1000 ms] UART Transmitted

Total LED Executions    : 10
Total Sensor Executions : 4
Total UART Executions   : 2

Scheduler Status: COMPLETED

6. Hints
- Define task intervals:
#define LED_INTERVAL       (100U)
#define SENSOR_INTERVAL    (250U)
#define UART_INTERVAL      (500U)

- Maintain previous execution ticks:
static uint32_t led_previous_tick = 0U;
static uint32_t sensor_previous_tick = 0U;
static uint32_t uart_previous_tick = 0U;

- Check whether a task is due:
if ((current_tick - led_previous_tick) >= LED_INTERVAL)
{
    led_previous_tick = current_tick;
    LEDTask();
}
Apply the same logic to the remaining tasks.

7. Boundary test cases
Current tick	Expected execution
0 ms	        None
99 ms	        None
100 ms	        LED
250 ms	        Sensor
500 ms	        LED, Sensor, UART
1000 ms	        LED, Sensor, UART

Assume the scheduler runs every millisecond and each task returns promptly.

Time complexity: O(1) per scheduler call for three fixed tasks.
Auxiliary space: O(1).

Practical embedded applications: 
    Periodic sensor sampling, LED status indicators, motor monitoring, display updates and UART communication.

Remember: 
    A nonblocking scheduler checks whether it is time to execute a task instead of waiting for its execution interval.

8. Blocking vs. Nonblocking scheduling
Parameter	            Blocking	                            Nonblocking
Execution method	    Wait until timeout	                    Check elapsed time
Delay function	        Required in delay-based approach	    Not required
CPU availability	    Restricted while waiting	            Available for other tasks
Multiple tasks	        Difficult to coordinate	                Easy to coordinate
Responsiveness	        Lower	                                Higher when tasks return promptly
