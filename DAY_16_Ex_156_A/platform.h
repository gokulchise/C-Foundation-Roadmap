#ifndef PLATFORM_H
#define PLATFORM_H
#include "common.h"
Status_t UART_Send(const uint8_t *buffer, size_t length);
Status_t Flash_Save(const uint8_t *buffer, size_t length);
Status_t Flash_Load(uint8_t *buffer, size_t capacity, size_t *length);
#endif
