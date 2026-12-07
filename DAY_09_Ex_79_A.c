
#include <stdio.h>
#include <stdint.h>

/* System states */
typedef enum
{
    STATE_IDLE,
    STATE_RUNNING,
    STATE_FAULT
} SystemState_t;

/* System events */
typedef enum
{
    EVENT_START,
    EVENT_STOP,
    EVENT_FAULT,
    EVENT_RESET
} SystemEvent_t;

/* Initialize system state */
static SystemState_t current_state = STATE_IDLE;

/* Process incoming event */
void FSM_ProcessEvent(SystemEvent_t event)
{
    switch (current_state)
    {
        case STATE_IDLE:

            if (event == EVENT_START)
            {
                current_state = STATE_RUNNING;
            }
            else if (event == EVENT_FAULT)
            {
                current_state = STATE_FAULT;
            }
            break;

        case STATE_RUNNING:

            if (event == EVENT_STOP)
            {
                current_state = STATE_IDLE;
            }
            else if (event == EVENT_FAULT)
            {
                current_state = STATE_FAULT;
            }
            break;

        case STATE_FAULT:

            if (event == EVENT_RESET)
            {
                current_state = STATE_IDLE;
            }
            break;

        default:

            current_state = STATE_FAULT;
            break;
    }
}

/* Return current state name */
const char *FSM_GetStateName(void)
{
    switch (current_state)
    {
        case STATE_IDLE:
            return "IDLE";

        case STATE_RUNNING:
            return "RUNNING";

        case STATE_FAULT:
            return "FAULT";

        default:
            return "UNKNOWN";
    }
}

/* Return event name */
const char *FSM_GetEventName(SystemEvent_t event)
{
    switch (event)
    {
        case EVENT_START:
            return "START";

        case EVENT_STOP:
            return "STOP";

        case EVENT_FAULT:
            return "FAULT";

        case EVENT_RESET:
            return "RESET";

        default:
            return "UNKNOWN";
    }
}

/* Main function */
int main(void)
{
    SystemEvent_t events[] = {
        EVENT_START,
        EVENT_STOP,
        EVENT_START,
        EVENT_FAULT,
        EVENT_START,
        EVENT_RESET,
        EVENT_START,
        EVENT_STOP
    };

    uint16_t length = sizeof(events) /
                      sizeof(events[0]);

    const char *previous_state;

    printf("Initial State : %s\n\n",
           FSM_GetStateName());

    for (uint16_t i = 0U; i < length; i++)
    {
        /* Store previous state name */
        previous_state = FSM_GetStateName();

        /* Process received event */
        FSM_ProcessEvent(events[i]);

        /* Display state transition */
        printf("%-5s : %-7s -> %s\n",
               FSM_GetEventName(events[i]),
               previous_state,
               FSM_GetStateName());
    }

    printf("\nFinal State : %s\n",
           FSM_GetStateName());

    printf("\nFSM Status: COMPLETED\n");

    return 0;
}

