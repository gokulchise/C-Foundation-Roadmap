#ifndef MODULES_H
#define MODULES_H
#include "config.h"

#if FEATURE_UART
void UART_Init(void);
#endif
#if FEATURE_I2C
void I2C_Init(void);
#endif
#if FEATURE_ADC
void ADC_Init(void);
#endif
#if FEATURE_SENSOR
void Sensor_Init(void);
void Sensor_Acquire(void);
#endif
#if FEATURE_LOGGING
void Logger_Init(void);
void Logger_Run(void);
#endif
#if FEATURE_TELEMETRY
void Telemetry_Init(void);
void Telemetry_Send(void);
#endif
#if FEATURE_WATCHDOG
void Watchdog_Init(void);
void Watchdog_Refresh(void);
#endif
#endif
