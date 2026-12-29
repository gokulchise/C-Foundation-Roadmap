#ifndef PARSER_H
#define PARSER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { uint8_t type,len,data[8]; } Frame;
bool Parse(const uint8_t *,size_t,Frame *);
#endif
