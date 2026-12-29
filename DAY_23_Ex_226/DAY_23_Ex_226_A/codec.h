#ifndef CODEC_H
#define CODEC_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool Encode(uint8_t id,uint16_t value,uint8_t *out,size_t cap);
bool Decode(const uint8_t *in,size_t n,uint8_t *id,uint16_t *value);
#endif
