
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define RX_BUFFER_SIZE    (32U)

#define LED_OFF           (0U)
#define LED_ON            (1U)

/* UART receive buffer */
static char rx_buffer[RX_BUFFER_SIZE];
static uint16_t rx_index = 0U;
static uint8_t overflow_flag = 0U;

/* LED state */
static uint8_t led_state = LED_OFF;

/* Process received command */
void ProcessCommand(const char *command)
{
    printf("Received Command: %s\n", command);

    if (strcmp(command, "LED_ON") == 0)
    {
        led_state = LED_ON;
        printf("LED turned ON\n");
    }
    else if (strcmp(command, "LED_OFF") == 0)
    {
        led_state = LED_OFF;
        printf("LED turned OFF\n");
    }
    else if (strcmp(command, "STATUS") == 0)
    {
        printf("LED Status: %s\n",
               (led_state == LED_ON) ? "ON" : "OFF");
    }
    else
    {
        printf("Invalid Command\n");
    }

    printf("\n");
}

/* Receive UART data byte by byte */
void UART_ReceiveByte(char received_byte)
{
    /* Ignore carriage return */
    if (received_byte == '\r')
    {
        return;
    }

    /* Detect command completion */
    if (received_byte == '\n')
    {
        if (overflow_flag != 0U)
        {
            printf("Invalid or Oversized Command\n\n");
        }
        else if (rx_index > 0U)
        {
            /* Terminate the string */
            rx_buffer[rx_index] = '\0';

            /* Process complete command */
            ProcessCommand(rx_buffer);
        }

        /* Reset receiver for next command */
        rx_index = 0U;
        overflow_flag = 0U;

        return;
    }

    /* Discard remaining bytes of an invalid command */
    if (overflow_flag != 0U)
    {
        return;
    }

    /* Reject embedded NULL characters */
    if (received_byte == '\0')
    {
        overflow_flag = 1U;
        return;
    }

    /* Store received byte safely */
    if (rx_index < (RX_BUFFER_SIZE - 1U))
    {
        rx_buffer[rx_index++] = received_byte;
    }
    else
    {
        overflow_flag = 1U;
    }
}

/* Main function */
int main(void)
{
    const char uart_data[] =
        "LED_ON\nLED_OFF\nSTATUS\nUNKNOWN\n";

    /* Simulate UART reception */
    for (uint16_t i = 0U; uart_data[i] != '\0'; i++)
    {
        UART_ReceiveByte(uart_data[i]);
    }

    printf("UART Parser Status: COMPLETED\n");

    return 0;
}

