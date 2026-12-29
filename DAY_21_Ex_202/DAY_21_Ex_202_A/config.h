#ifndef CONFIG_H
#define CONFIG_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint16_t interval_ms; uint8_t channel; int16_t low,high; } Config;
bool Config_Commit(Config *active,const Config *candidate);
#endif
