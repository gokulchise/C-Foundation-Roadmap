
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define UART_BUFFER_SIZE    (32U)

#define MOTOR_ON            (1U)
#define MOTOR_OFF           (0U)

#define FAULT_ACTIVE        (1U)
#define FAULT_INACTIVE      (0U)

/* Motor controller structure */
typedef struct
{
    uint8_t motor_state;
    uint8_t fault_active;
    uint8_t fault_latched;

} Controller_t;

/* Command lookup table structure */
typedef struct
{
    const char *command;
    void (*handler)(Controller_t *controller);

} Command_t;

/* UART parser variables */
static char uart_buffer[UART_BUFFER_SIZE];
static uint8_t buffer_index = 0U;
static uint8_t discard_line = 0U;

/* Command counters */
static uint32_t recognized_count = 0U;
static uint32_t unknown_count = 0U;

/* Initialize motor controller */
void Controller_Init(Controller_t *controller)
{
    if (controller == NULL)
    {
        return;
    }

    controller->motor_state = MOTOR_OFF;
    controller->fault_active = FAULT_INACTIVE;
    controller->fault_latched = 0U;

    buffer_index = 0U;
    discard_line = 0U;
    recognized_count = 0U;
    unknown_count = 0U;
}

/* START command */
void Cmd_Start(Controller_t *controller)
{
    if (controller == NULL)
    {
        return;
    }

    if ((controller->fault_active != FAULT_INACTIVE) ||
        (controller->fault_latched != 0U))
    {
        printf("Start Rejected - Fault Present\n");
        return;
    }

    controller->motor_state = MOTOR_ON;

    printf("Motor Started\n");
}

/* STOP command */
void Cmd_Stop(Controller_t *controller)
{
    if (controller == NULL)
    {
        return;
    }

    controller->motor_state = MOTOR_OFF;

    printf("Motor Stopped\n");
}

/* STATUS command */
void Cmd_Status(Controller_t *controller)
{
    if (controller == NULL)
    {
        return;
    }

    printf("Motor: %s | Fault: %u | Latch: %u\n",
           (controller->motor_state == MOTOR_ON)
           ? "ON" : "OFF",
           (unsigned int)controller->fault_active,
           (unsigned int)controller->fault_latched);
}

/* FAULT command */
void Cmd_Fault(Controller_t *controller)
{
    if (controller == NULL)
    {
        return;
    }

    controller->fault_active = FAULT_ACTIVE;
    controller->fault_latched = 1U;
    controller->motor_state = MOTOR_OFF;

    printf("Fault Detected - Motor Stopped\n");
}

/* CLEAR command */
void Cmd_Clear(Controller_t *controller)
{
    if (controller == NULL)
    {
        return;
    }

    controller->fault_active = FAULT_INACTIVE;

    printf("Active Fault Cleared\n");
}

/* RESET command */
void Cmd_Reset(Controller_t *controller)
{
    if (controller == NULL)
    {
        return;
    }

    if (controller->fault_active != FAULT_INACTIVE)
    {
        printf("Reset Rejected - Fault Active\n");
        return;
    }

    controller->fault_latched = 0U;
    controller->motor_state = MOTOR_OFF;

    printf("Fault Latch Cleared\n");
}

/* Command lookup table */
static const Command_t commands[] = {
    {"START",  Cmd_Start},
    {"STOP",   Cmd_Stop},
    {"STATUS", Cmd_Status},
    {"FAULT",  Cmd_Fault},
    {"CLEAR",  Cmd_Clear},
    {"RESET",  Cmd_Reset}
};

/* Execute received UART command */
void Command_Execute(Controller_t *controller,
                     const char *command)
{
    if ((controller == NULL) ||
        (command == NULL) ||
        (command[0] == '\0'))
    {
        return;
    }

    printf("Command: %s\n", command);

    for (uint16_t i = 0U;
         i < sizeof(commands) / sizeof(commands[0]);
         i++)
    {
        if (strcmp(command, commands[i].command) == 0)
        {
            recognized_count++;

            /* Execute command using function pointer */
            commands[i].handler(controller);

            printf("\n");
            return;
        }
    }

    unknown_count++;

    printf("Unknown Command\n\n");
}

/* Process individual UART bytes */
void UART_ProcessByte(Controller_t *controller,
                      uint8_t byte)
{
    if (controller == NULL)
    {
        return;
    }

    /* End of command */
    if (byte == '\n')
    {
        if (discard_line != 0U)
        {
            printf("Invalid or Oversized Command Discarded\n\n");
        }
        else if (buffer_index > 0U)
        {
            /* Null-terminate the command */
            uart_buffer[buffer_index] = '\0';

            Command_Execute(controller, uart_buffer);
        }

        /* Prepare for next command */
        buffer_index = 0U;
        discard_line = 0U;

        return;
    }

    /* Ignore remaining bytes of invalid commands */
    if (discard_line != 0U)
    {
        return;
    }

    /* Reject embedded NULL bytes and buffer overflow */
    if ((byte == '\0') ||
        (buffer_index >= (UART_BUFFER_SIZE - 1U)))
    {
        discard_line = 1U;
        return;
    }

    /* Store received byte */
    uart_buffer[buffer_index++] = (char)byte;
}

/* Main function */
int main(void)
{
    Controller_t controller;

    const char uart_data[] =
        "START\n"
        "STATUS\n"
        "FAULT\n"
        "START\n"
        "RESET\n"
        "CLEAR\n"
        "RESET\n"
        "START\n"
        "STOP\n"
        "HELLO\n"
        "STATUS\n";

    /* Initialize controller */
    Controller_Init(&controller);

    /* Simulate UART reception byte by byte */
    for (uint16_t i = 0U; uart_data[i] != '\0'; i++)
    {
        UART_ProcessByte(&controller,
                         (uint8_t)uart_data[i]);
    }

    /* Display command statistics */
    printf("Total Recognized Commands : %lu\n",
           (unsigned long)recognized_count);

    printf("Total Unknown Commands    : %lu\n",
           (unsigned long)unknown_count);

    printf("\nUART Command Controller Status: COMPLETED\n");

    return 0;
}
