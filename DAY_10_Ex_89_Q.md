Day 10 — Exercise 89: Cooperative Task Scheduler

Concepts: Structures, function pointers, task scheduling, system tick and nonblocking execution.

1. Objective
Write a C program to implement a reusable cooperative task scheduler using an array of structures and function pointers.

Unlike Exercise 77, the scheduler should manage tasks through a common task table instead of separate scheduling conditions for each task.

2. Input
Task	        Execution interval
LED Task	    100 ms
Sensor Task	    250 ms
UART Task	    500 ms

Simulation duration: 1000 ms.
System tick resolution: 1 ms.

3. Scheduler architecture

                                Main Loop [ Scheduler_Run(current_tick) ]
                                    |
                            Task Lookup Table 
                    Task        Interval        Callback
                    LED         100 ms          LEDTask() 
                    Sensor      250 ms          SensorTask() 
                    UART        500 ms          UARTTask()
                                    |
                        Check each task's elapsed time 
                                    |
                    ________________|__________________
                   |                |                  |
                LED Task        Sensor Task         UART Task
                 100 ms           250 ms             500 ms 

Each task executes when its interval expires and returns control to the scheduler.

4. Programming requirements
- Define the task structure:
typedef struct
{
    void (*handler)(void);

    uint32_t interval;
    uint32_t previous_tick;
    uint8_t enabled;

} Task_t;

- Implement the following functions:
void LEDTask(void);

void SensorTask(void);

void UARTTask(void);

void Scheduler_Run(Task_t *tasks,
                   uint16_t task_count,
                   uint32_t current_tick);

Conditions:
- Use an array of task structures.
- Execute tasks through function pointers.
- Skip disabled tasks, NULL handlers and zero intervals.
- Validate the task table pointer.
- Handle timer rollover using unsigned subtraction.
- Initialize all previous ticks to zero.
- Do not use blocking delays or dynamic memory allocation.

5. Expected output

[100 ms] LED Task Executed
[200 ms] LED Task Executed
[250 ms] Sensor Task Executed
[300 ms] LED Task Executed
[400 ms] LED Task Executed
[500 ms] LED Task Executed
[500 ms] Sensor Task Executed
[500 ms] UART Task Executed
[600 ms] LED Task Executed
[700 ms] LED Task Executed
[750 ms] Sensor Task Executed
[800 ms] LED Task Executed
[900 ms] LED Task Executed
[1000 ms] LED Task Executed
[1000 ms] Sensor Task Executed
[1000 ms] UART Task Executed

Total LED Executions    : 10
Total Sensor Executions : 4
Total UART Executions   : 2

Scheduler Status: COMPLETED

6. Hints
- Initialize the task table:
Task_t tasks[] = {
    {LEDTask,    100U, 0U, 1U},
    {SensorTask, 250U, 0U, 1U},
    {UARTTask,   500U, 0U, 1U}
};

- Check the elapsed time:
if ((uint32_t)(current_tick - tasks[i].previous_tick)
    >= tasks[i].interval)
{
    tasks[i].previous_tick = current_tick;

    tasks[i].handler();
}

- Validate each task before execution:
if ((tasks[i].enabled == 0U) ||
    (tasks[i].handler == NULL) ||
    (tasks[i].interval == 0U))
{
    continue;
}

7. Test cases
Condition	                Expected result
Task interval expired	    Execute task
Task interval not expired	Skip task
Disabled task	            Skip task
NULL function pointer	    Skip task
Zero interval	            Skip task
Multiple tasks due	        Execute sequentially
NULL task table	            Return safely
Timer rollover	            Continue correctly

Time complexity: O(n) per scheduler call, excluding task execution.
Task table storage: O(n).
Additional auxiliary space: O(1).

Practical embedded applications: 
    Bare-metal firmware, periodic sensor monitoring, communication management and industrial control systems.

Remember: 
    Cooperative scheduling requires every task to return promptly so that other tasks can execute without unnecessary delays.

For this exercise, tasks execute in table order, and missed execution periods are skipped rather than replayed.
