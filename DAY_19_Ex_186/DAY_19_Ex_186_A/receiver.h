#ifndef RECEIVER_H
#define RECEIVER_H
#include "collector.h"
#include "frame.h"
#include "config_decode.h"
#include "sequence.h"
typedef struct {Collector collector;Config config;uint16_t last;bool has_last;unsigned accepted,rejected;} Receiver;
void receiver_feed(Receiver *r,const uint8_t *bytes,size_t n);
#endif
