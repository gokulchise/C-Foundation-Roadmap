/*! File 1: config.h
Contains external variable declarations and configuration APIs. */
#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <stdbool.h>

/* External variable declarations */
extern uint16_t system_voltage;
extern uint16_t voltage_threshold;
extern uint8_t system_status;

/* Public APIs */
void Config_Init(void);

bool Config_SetVoltage(uint16_t voltage);

bool Config_SetThreshold(uint16_t threshold);

#endif

/*! File 2: config.c
Contains the actual variable definitions and configuration management. */
#include "config.h"

#define MAX_VOLTAGE_MV 5000U

/* Shared variable definitions */
uint16_t system_voltage = 3300U;
uint16_t voltage_threshold = 3000U;
uint8_t system_status = 0U;

/* Initialize default configuration */
void Config_Init(void)
{
    system_voltage = 3300U;
    voltage_threshold = 3000U;
    system_status = 0U;
}

/* Update system voltage */
bool Config_SetVoltage(uint16_t voltage)
{
    if (voltage > MAX_VOLTAGE_MV)
        return false;

    system_voltage = voltage;

    return true;
}

/* Update voltage threshold */
bool Config_SetThreshold(uint16_t threshold)
{
    if (threshold > MAX_VOLTAGE_MV)
        return false;

    voltage_threshold = threshold;

    return true;
}

/*! File 3: controller.h
Contains public controller API declarations. */
#ifndef CONTROLLER_H
#define CONTROLLER_H

void Controller_Process(void);

void Controller_Display(void);

#endif

/*! File 4: controller.c
Accesses and processes the shared configuration variables. */
#include "controller.h"
#include "config.h"
#include <stdio.h>

/* Process system voltage */
void Controller_Process(void)
{
    system_status = (system_voltage >= voltage_threshold)
                    ? 1U : 0U;
}

/* Display current system information */
void Controller_Display(void)
{
    printf("System Voltage    : %u mV\n",
           (unsigned int)system_voltage);

    printf("Voltage Threshold : %u mV\n",
           (unsigned int)voltage_threshold);

    printf("System Status     : %s\n",
           system_status ? "NORMAL" : "LOW_VOLTAGE");
}

/*! File 5: main.c
Contains application logic and verification tests. */
#include "config.h"
#include "controller.h"
#include <stdio.h>
#include <assert.h>

int main(void)
{
    const uint16_t samples[] = {
        3300U, 2800U, 3000U, 4200U, 6000U
    };

    const uint8_t expected[] = {
        1U, 0U, 1U, 1U
    };

    bool success;

    puts("--- External Linkage Using extern ---\n");

    /* 1. Initialize configuration */
    Config_Init();
    Controller_Process();

    assert(system_voltage == 3300U &&
           voltage_threshold == 3000U &&
           system_status == 1U);

    puts("Initial Configuration:\n");

    Controller_Display();

    /* 2. Voltage monitoring */
    puts("\n--- Voltage Monitoring ---\n");

    for (size_t i = 0U;
         i < sizeof(samples) / sizeof(samples[0]); ++i)
    {
        success = Config_SetVoltage(samples[i]);

        printf("Voltage: %u mV | ",
               (unsigned int)samples[i]);

        if (success)
        {
            Controller_Process();

            assert(i < sizeof(expected) / sizeof(expected[0]));
            assert(system_voltage == samples[i]);
            assert(system_status == expected[i]);

            puts(system_status ? "NORMAL" : "LOW_VOLTAGE");
        }
        else
        {
            assert(samples[i] == 6000U);

            assert(system_voltage == 4200U &&
                   system_status == 1U);

            puts("INVALID_VALUE");
        }
    }

    /* 3. Update voltage threshold */
    puts("\n--- Threshold Update ---\n");

    success = Config_SetThreshold(4500U);

    assert(success);

    Controller_Process();

    assert(voltage_threshold == 4500U &&
           system_status == 0U);

    Controller_Display();

    /* 4. Verification */
    puts("\n--- Verification ---\n");

    puts("Shared Variable Test      : PASSED");
    puts("Voltage Validation Test   : PASSED");

    /* Invalid threshold test */
    success = Config_SetThreshold(6000U);

    assert(!success);

    puts("Threshold Validation Test : PASSED");

    /* State preservation test */
    assert(system_voltage == 4200U &&
           voltage_threshold == 4500U &&
           system_status == 0U);

    puts("State Preservation Test   : PASSED");

    /* Configuration reset test */
    Config_Init();

    assert(system_voltage == 3300U &&
           voltage_threshold == 3000U &&
           system_status == 0U);

    Controller_Process();

    assert(system_status == 1U);

    puts("Configuration Reset Test  : PASSED");

    puts("\nExternal Linkage Status: COMPLETED");

    return 0;
}


