#ifndef SEQUENCE_H
#define SEQUENCE_H
#include <stdint.h>
typedef enum {SEQ_EQUAL,SEQ_NEWER,SEQ_OLDER,SEQ_AMBIGUOUS} SeqOrder;
static inline SeqOrder seq_compare(uint16_t a,uint16_t b){uint16_t d=(uint16_t)(a-b);if(d==0)return SEQ_EQUAL;if(d==0x8000U)return SEQ_AMBIGUOUS;return d<0x8000U?SEQ_NEWER:SEQ_OLDER;}
#endif
