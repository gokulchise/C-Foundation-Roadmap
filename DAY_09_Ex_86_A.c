
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define RESPONSE_TIMEOUT_MS    (100U)

/* Communication states */
typedef enum
{
    COMM_IDLE,
    COMM_WAIT_RESPONSE,
    COMM_SUCCESS,
    COMM_TIMEOUT
} CommState_t;

/* Communication variables */
static CommState_t current_state = COMM_IDLE;
static uint32_t request_tick = 0U;

/* Start communication request */
void Comm_StartRequest(uint32_t current_tick)
{
    if (current_state == COMM_IDLE)
    {
        request_tick = current_tick;
        current_state = COMM_WAIT_RESPONSE;

        printf("[%" PRIu32 " ms] Request Transmitted\n",
               current_tick);
    }
}

/* Process communication state */
void Comm_Process(uint32_t current_tick,
                  uint8_t response_received)
{
    uint32_t elapsed_time;

    if (current_state == COMM_WAIT_RESPONSE)
    {
        elapsed_time = current_tick - request_tick;

        /* Give timeout higher priority */
        if (elapsed_time >= RESPONSE_TIMEOUT_MS)
        {
            current_state = COMM_TIMEOUT;

            printf("[%" PRIu32 " ms] Communication Timeout\n",
                   current_tick);
        }
        else if (response_received != 0U)
        {
            current_state = COMM_SUCCESS;

            printf("[%" PRIu32 " ms] Response Received\n",
                   current_tick);
        }
    }

    /* Ignore late responses */
    if ((current_state == COMM_TIMEOUT) &&
        (response_received != 0U))
    {
        printf("[%" PRIu32 " ms] Late Response Ignored\n",
               current_tick);
    }
}

/* Reset communication state */
void Comm_Reset(void)
{
    current_state = COMM_IDLE;
    request_tick = 0U;
}

/* Return current communication state */
CommState_t Comm_GetState(void)
{
    return current_state;
}

/* Main function */
int main(void)
{
    uint16_t success_count = 0U;
    uint16_t timeout_count = 0U;

    /* Scenario 1: Response received within timeout */
    printf("Scenario 1:\n");

    Comm_StartRequest(0U);

    for (uint32_t tick = 0U; tick <= 60U; tick++)
    {
        Comm_Process(tick, (tick == 60U) ? 1U : 0U);
    }

    if (Comm_GetState() == COMM_SUCCESS)
    {
        success_count++;
        printf("Final Status: SUCCESS\n\n");
    }

    Comm_Reset();

    /* Scenario 2: No response received */
    printf("Scenario 2:\n");

    Comm_StartRequest(200U);

    for (uint32_t tick = 200U; tick <= 300U; tick++)
    {
        Comm_Process(tick, 0U);
    }

    if (Comm_GetState() == COMM_TIMEOUT)
    {
        timeout_count++;
        printf("Final Status: TIMEOUT\n\n");
    }

    Comm_Reset();

    /* Scenario 3: Response received after timeout */
    printf("Scenario 3:\n");

    Comm_StartRequest(400U);

    for (uint32_t tick = 400U; tick <= 520U; tick++)
    {
        Comm_Process(tick, (tick == 520U) ? 1U : 0U);
    }

    if (Comm_GetState() == COMM_TIMEOUT)
    {
        timeout_count++;
        printf("Final Status: TIMEOUT\n\n");
    }

    Comm_Reset();

    /* Display communication statistics */
    printf("Total Successful Requests : %u\n",
           (unsigned int)success_count);

    printf("Total Timed-out Requests  : %u\n",
           (unsigned int)timeout_count);

    printf("\nCommunication Status: COMPLETED\n");

    return 0;
}

