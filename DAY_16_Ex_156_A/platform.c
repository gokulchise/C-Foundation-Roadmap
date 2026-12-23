#include "platform.h"
#include "config.h"
#include <stdio.h>
#include <string.h>
/* RAM-backed single-frame storage; no hardware or persistence. */
static uint8_t flash[FRAME_SIZE];
static bool flash_ready;
Status_t UART_Send(const uint8_t *buffer, size_t length)
{
    if (!buffer) return STATUS_NULL_POINTER;
    if (length != FRAME_SIZE) return STATUS_INVALID_LENGTH;
    puts("UART TX:");
    for (size_t i = 0; i < length; ++i)
        printf("%02X%s", (unsigned)buffer[i], i == 7U || i == length - 1U ? "\n" : " ");
    return STATUS_SUCCESS;
}
Status_t Flash_Save(const uint8_t *buffer, size_t length)
{
    if (!buffer) return STATUS_NULL_POINTER;
    if (length != FRAME_SIZE) return STATUS_INVALID_LENGTH;
    memcpy(flash, buffer, FRAME_SIZE);
    flash_ready = true;
    return STATUS_SUCCESS;
}
Status_t Flash_Load(uint8_t *buffer, size_t capacity, size_t *length)
{
    if (!buffer || !length) return STATUS_NULL_POINTER;
    if (capacity < FRAME_SIZE) return STATUS_BUFFER_TOO_SMALL;
    if (!flash_ready) return STATUS_NOT_READY;
    memcpy(buffer, flash, FRAME_SIZE);
    *length = FRAME_SIZE;
    return STATUS_SUCCESS;
}
