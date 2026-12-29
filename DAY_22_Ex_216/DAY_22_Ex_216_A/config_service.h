#ifndef CONFIG_SERVICE_H
#define CONFIG_SERVICE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { uint8_t channel,enabled; uint16_t interval; uint32_t revision; } Config;
typedef enum { CFG_OK,CFG_BAD_ARG,CFG_LENGTH,CFG_CHECKSUM,CFG_VERSION,CFG_RANGE,CFG_REVISION } ConfigStatus;
ConfigStatus Config_Apply(Config *,const uint8_t *,size_t);
#endif
