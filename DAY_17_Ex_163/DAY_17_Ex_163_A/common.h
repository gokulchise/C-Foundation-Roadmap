#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum {
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_LED,
    STATUS_NOT_INITIALIZED
} Status_t;

typedef enum {
    LED_GREEN,
    LED_ORANGE,
    LED_RED,
    LED_BLUE,
    LED_COUNT
} LedId_t;

#endif
