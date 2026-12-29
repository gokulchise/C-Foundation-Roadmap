/*

Exercise 157: 
	Advanced Macro Expansion and Indirection
Difficulty: 
	Advanced
Concepts: 
	Object-like macros, function-like macros, nested expansion, macro indirection, stringification (#) and token concatenation (##).

1. Objective
	Develop a configurable embedded device identification system using advanced macro expansion and multiple levels of macro indirection.

*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DEVICE_NAME    STM32
#define DEVICE_NUMBER  407
#define DEVICE_PORT    A
#define DEVICE_PIN     5

#define VERSION_MAJOR  2
#define VERSION_MINOR  4
#define VERSION_PATCH  1

/* Two-stage stringification and token concatenation */
#define STRINGIFY_RAW(x) #x
#define STRINGIFY(x)     STRINGIFY_RAW(x)
#define CONCAT_RAW(a, b) a##b
#define CONCAT(a, b)     CONCAT_RAW(a, b)

/* Generate identifiers at preprocessing time */
#define DEVICE_IDENTIFIER CONCAT(DEVICE_NAME, DEVICE_NUMBER)
#define GPIO_IDENTIFIER   CONCAT(GPIO, DEVICE_PORT)
#define PIN_IDENTIFIER    CONCAT(PIN, DEVICE_PIN)

/* Adjacent string literals are combined by the compiler */
#define VERSION_STRING STRINGIFY(VERSION_MAJOR) "." \
                       STRINGIFY(VERSION_MINOR) "." \
                       STRINGIFY(VERSION_PATCH)

#define DECLARE_VARIABLE(name, number) int CONCAT(name, number)

int main(void)
{
    DECLARE_VARIABLE(sensor, 1);
    DECLARE_VARIABLE(sensor, 2);
    DECLARE_VARIABLE(sensor, 3);

    sensor1 = 100;
    sensor2 = 200;
    sensor3 = 300;

    int total = sensor1 + sensor2 + sensor3;

    puts("--- Advanced Macro Expansion and Indirection ---");

    puts("\n--- Stringification ---");
    printf("Direct Expansion   : %s\n", STRINGIFY_RAW(DEVICE_NAME));
    printf("Indirect Expansion : %s\n", STRINGIFY(DEVICE_NAME));

    puts("\n--- Token Concatenation ---");
    printf("Device Identifier : %s\n", STRINGIFY(DEVICE_IDENTIFIER));
    printf("GPIO Identifier   : %s\n", STRINGIFY(GPIO_IDENTIFIER));
    printf("Pin Identifier    : %s\n", STRINGIFY(PIN_IDENTIFIER));

    puts("\n--- Firmware Configuration ---");
    printf("Firmware Version : %s\n", VERSION_STRING);

    puts("\n--- Macro-Generated Variables ---");
    printf("sensor1 : %d\n", sensor1);
    printf("sensor2 : %d\n", sensor2);
    printf("sensor3 : %d\n", sensor3);
    printf("\nTotal   : %d\n", total);

    /* Verify the generated strings and variable values */
    if (strcmp(STRINGIFY_RAW(DEVICE_NAME), "DEVICE_NAME") != 0 ||
        strcmp(STRINGIFY(DEVICE_NAME), "STM32") != 0 ||
        strcmp(STRINGIFY(CONCAT_RAW(DEVICE_NAME, DEVICE_NUMBER)),
               "DEVICE_NAMEDEVICE_NUMBER") != 0 ||
        strcmp(STRINGIFY(DEVICE_IDENTIFIER), "STM32407") != 0 ||
        strcmp(STRINGIFY(GPIO_IDENTIFIER), "GPIOA") != 0 ||
        strcmp(STRINGIFY(PIN_IDENTIFIER), "PIN5") != 0 ||
        strcmp(VERSION_STRING, "2.4.1") != 0 || total != 600)
    {
        fputs("Macro verification failed\n", stderr);
        return EXIT_FAILURE;
    }

    puts("\nMacro Expansion Status: COMPLETED");
    return EXIT_SUCCESS;
}
