#include <stdio.h>
#include <stdint.h>

#define MOTOR_ENABLED     (1U)
#define MOTOR_DISABLED    (0U)

#define FAULT_ACTIVE      (1U)
#define FAULT_INACTIVE    (0U)

#define RESET_SUCCESS     (1U)
#define RESET_FAILURE     (0U)

/* Fault controller structure */
typedef struct
{
    uint8_t fault_active;
    uint8_t fault_latched;
    uint8_t motor_state;

} FaultController_t;

/* Initialize fault controller */
void Fault_Init(FaultController_t *controller)
{
    if (controller == NULL)
    {
        return;
    }

    controller->fault_active = FAULT_INACTIVE;
    controller->fault_latched = 0U;
    controller->motor_state = MOTOR_ENABLED;
}

/* Update fault status */
void Fault_Update(FaultController_t *controller,
                  uint8_t fault_active)
{
    if (controller == NULL)
    {
        return;
    }

    controller->fault_active = fault_active;

    /* Latch the fault and disable the motor */
    if (fault_active != FAULT_INACTIVE)
    {
        controller->fault_latched = 1U;
        controller->motor_state = MOTOR_DISABLED;
    }

    /* Retain the latch when the fault disappears */
}

/* Explicit fault recovery */
uint8_t Fault_Reset(FaultController_t *controller)
{
    /* Reject reset while fault is active */
    if ((controller == NULL) ||
        (controller->fault_active != FAULT_INACTIVE))
    {
        return RESET_FAILURE;
    }

    /* Clear fault latch */
    controller->fault_latched = 0U;
    controller->motor_state = MOTOR_ENABLED;

    return RESET_SUCCESS;
}

/* Return motor state */
uint8_t Fault_GetMotorState(
    const FaultController_t *controller)
{
    if (controller == NULL)
    {
        return MOTOR_DISABLED;
    }

    return controller->motor_state;
}

/* Main function */
int main(void)
{
    FaultController_t controller;

    uint8_t fault_inputs[] = {
        0U, 1U, 1U, 0U, 0U, 1U, 0U
    };

    uint8_t reset_requests[] = {
        0U, 0U, 1U, 0U, 1U, 0U, 1U
    };

    uint16_t fault_count = 0U;
    uint16_t success_count = 0U;
    uint16_t rejected_count = 0U;

    uint8_t previous_latch;
    uint8_t reset_status;

    const char *message;

    uint16_t count = sizeof(fault_inputs) /
                     sizeof(fault_inputs[0]);

    /* Initialize controller */
    Fault_Init(&controller);

    /* Process simulated inputs */
    for (uint16_t i = 0U; i < count; i++)
    {
        previous_latch = controller.fault_latched;

        /* Update fault input */
        Fault_Update(&controller, fault_inputs[i]);

        /* Count new fault-latching events */
        if ((previous_latch == 0U) &&
            (controller.fault_latched == 1U))
        {
            fault_count++;
        }

        /* Process reset request */
        if (reset_requests[i] != 0U)
        {
            reset_status = Fault_Reset(&controller);

            if (reset_status == RESET_SUCCESS)
            {
                success_count++;
                message = "Reset SUCCESS";
            }
            else
            {
                rejected_count++;
                message = "Reset REJECTED";
            }
        }
        else
        {
            message = (controller.fault_active != FAULT_INACTIVE)
                      ? "Fault ACTIVE"
                      : "Fault INACTIVE";
        }

        /* Display current controller status */
        printf("Step %u: %-14s | Latch: %u | Motor: %s\n",
               (unsigned int)(i + 1U),
               message,
               (unsigned int)controller.fault_latched,
               (Fault_GetMotorState(&controller) == MOTOR_ENABLED)
               ? "ENABLED" : "DISABLED");
    }

    /* Display fault statistics */
    printf("\nTotal Fault Events : %u\n",
           (unsigned int)fault_count);

    printf("Successful Resets  : %u\n",
           (unsigned int)success_count);

    printf("Rejected Resets    : %u\n",
           (unsigned int)rejected_count);

    printf("\nFinal Motor State: %s\n",
           (Fault_GetMotorState(&controller) == MOTOR_ENABLED)
           ? "ENABLED" : "DISABLED");

    printf("\nFault Controller Status: COMPLETED\n");

    return 0;
}
