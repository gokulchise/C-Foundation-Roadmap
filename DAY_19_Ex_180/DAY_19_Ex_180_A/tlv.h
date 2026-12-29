#ifndef TLV_H
#define TLV_H
#include <stdint.h>
#include <stddef.h>
typedef struct {const uint8_t *buf; size_t len,pos;} Iter;
typedef struct {uint8_t type,len; const uint8_t *value;} Item;
typedef enum {TLV_OK,TLV_END,TLV_BAD} TlvResult;
/* Format: type (1 byte), length (1 byte), value. Failure preserves iterator and output. */
static inline TlvResult tlv_next(Iter *i,Item *out){
    if(!i||!out||i->pos>i->len||(!i->buf&&i->len)) return TLV_BAD;
    size_t left=i->len-i->pos; if(!left) return TLV_END; if(left<2) return TLV_BAD;
    const uint8_t *p=i->buf+i->pos; size_t n=p[1]; if(n>left-2) return TLV_BAD;
    *out=(Item){p[0],p[1],p+2}; i->pos+=n+2; return TLV_OK;
}
#endif
