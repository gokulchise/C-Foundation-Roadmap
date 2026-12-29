#ifndef ENCODER_H
#define ENCODER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool Encode(uint16_t value,uint8_t *out,size_t cap,size_t *written);
#endif
