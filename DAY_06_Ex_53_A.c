
#include <stdio.h>
#include <stdint.h>

/* Command IDs */
#define CMD_INVALID        (0U)
#define CMD_MOTOR_START    (1U)
#define CMD_MOTOR_STOP     (2U)
#define CMD_GET_STATUS     (3U)
#define CMD_CLEAR_FAULT    (4U)

/* Compare two strings */
uint8_t CompareStrings(const char *str1,
                       const char *str2)
{
    if ((str1 == NULL) || (str2 == NULL))
    {
        return 0U;
    }

    while ((*str1 != '\0') && (*str2 != '\0'))
    {
        if (*str1 != *str2)
        {
            return 0U;
        }

        str1++;
        str2++;
    }

    /* Ensure both strings end together */
    return ((*str1 == '\0') &&
            (*str2 == '\0')) ? 1U : 0U;
}

/* Identify the received command */
uint8_t IdentifyCommand(const char *command)
{
    if (CompareStrings(command, "MOTOR_START") == 1U)
    {
        return CMD_MOTOR_START;
    }
    else if (CompareStrings(command, "MOTOR_STOP") == 1U)
    {
        return CMD_MOTOR_STOP;
    }
    else if (CompareStrings(command, "GET_STATUS") == 1U)
    {
        return CMD_GET_STATUS;
    }
    else if (CompareStrings(command, "CLEAR_FAULT") == 1U)
    {
        return CMD_CLEAR_FAULT;
    }

    return CMD_INVALID;
}

/* Main function */
int main(void)
{
    char rx_command[] = "MOTOR_START";

    uint8_t command_id = IdentifyCommand(rx_command);

    printf("Received Command : %s\n", rx_command);

    printf("Command ID       : %u\n",
           (unsigned int)command_id);

    printf("Command Status   : %s\n",
           (command_id != CMD_INVALID) ? "VALID" : "INVALID");

    /* Process identified command */
    switch (command_id)
    {
        case CMD_MOTOR_START:
            printf("Operation        : Start Motor\n");
            break;

        case CMD_MOTOR_STOP:
            printf("Operation        : Stop Motor\n");
            break;

        case CMD_GET_STATUS:
            printf("Operation        : Read Motor Status\n");
            break;

        case CMD_CLEAR_FAULT:
            printf("Operation        : Clear Motor Fault\n");
            break;

        default:
            printf("Operation        : No Action\n");
            break;
    }

    return 0;
}

