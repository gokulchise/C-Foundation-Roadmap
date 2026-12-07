Day 9 — Exercise 86: Timeout-Driven Communication State

Concepts: State machines, communication timeout, system tick, error handling and nonblocking execution.

1. Objective
Write a C program to transmit a UART request and wait for a response using a nonblocking state machine.

If a response is not received within 100 ms, transition to the timeout state.

2. Input
#define RESPONSE_TIMEOUT_MS    (100U)

typedef enum
{
    COMM_IDLE,
    COMM_WAIT_RESPONSE,
    COMM_SUCCESS,
    COMM_TIMEOUT
} CommState_t;

Simulate the following scenarios:
Scenario	Request time	Response time
1	        0 ms	        60 ms
2	        200 ms	        No response
3	        400 ms	        520 ms

3. State transition diagram

                    COMM_IDLE
                        | 
                        | Send request 
                        |
                COMM_WAIT_RESPONSE 
                       |  |
    Response received  |  | Elapsed time 
    Before 100 ms      |  | >= 100ms
                _______|  |_______
               |                  |
        COMM_SUCCESS            COMM_TIMEOUT 
               |__________________|
                         |
                Reset -> COMM_IDLE 

4. Programming requirements
- Implement the following functions:
void Comm_StartRequest(uint32_t current_tick);

void Comm_Process(uint32_t current_tick,
                  uint8_t response_received);

void Comm_Reset(void);

CommState_t Comm_GetState(void);

Conditions:
- Initialize the communication state to COMM_IDLE.
- Accept a new request only in the IDLE state.
- Store the request transmission tick.
- Accept responses received before 100 ms.
- Give timeout priority when elapsed time is greater than or equal to 100 ms.
- Ignore late responses and retain the terminal state until reset.
- Handle tick rollover using unsigned subtraction.
- Do not use blocking delays or dynamic memory allocation.

5. Expected output

Scenario 1:
[0 ms] Request Transmitted
[60 ms] Response Received
Final Status: SUCCESS

Scenario 2:
[200 ms] Request Transmitted
[300 ms] Communication Timeout
Final Status: TIMEOUT

Scenario 3:
[400 ms] Request Transmitted
[500 ms] Communication Timeout
[520 ms] Late Response Ignored
Final Status: TIMEOUT

Total Successful Requests : 1
Total Timed-out Requests  : 2

Communication Status: COMPLETED

- Communication timeline:

    Scenario 1 - Successful response 

        Request                                 Timeout 
        |         Response acceptance window       |       |
        |                   |        |
        0                   50      60            100     120   [Elapsed time (ms)]
                                 Response

    
6. Hints
- Maintain communication state:
static CommState_t current_state = COMM_IDLE;
static uint32_t request_tick = 0U;

- Calculate elapsed time:
uint32_t elapsed_time = current_tick - request_tick;

- Check timeout and response:
if (elapsed_time >= RESPONSE_TIMEOUT_MS)
{
    current_state = COMM_TIMEOUT;
}
else if (response_received != 0U)
{
    current_state = COMM_SUCCESS;
}

Apply this logic only when the state is "COMM_WAIT_RESPONSE".

7. Boundary test cases
Response elapsed time	Expected result
0 ms	                SUCCESS
50 ms	                SUCCESS
99 ms	                SUCCESS
100 ms	                TIMEOUT
120 ms	                TIMEOUT
No response	            TIMEOUT
Timer rollover	        Correct elapsed-time calculation

Time complexity: O(1) per call.
Auxiliary space: O(1).

Practical embedded applications: 
    UART AT commands, I2C communication, Modbus protocols, sensor response monitoring and MCU-to-MCU communication.

Remember: 
    A timeout-driven state machine prevents firmware from waiting indefinitely for a communication response.

For this exercise, assume simulated responses belong to the current request and the state machine is called every millisecond.

Your task: Write the complete C program implementing all four communication functions.
