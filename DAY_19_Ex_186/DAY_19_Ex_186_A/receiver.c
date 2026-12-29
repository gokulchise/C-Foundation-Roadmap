#include "receiver.h"
static void receive(const uint8_t *body,size_t n,void *ctx){
    Receiver *r=ctx;uint8_t decoded[COLLECT_CAP];size_t len=0;Frame f;Config tmp;
    if(!decode_body(body,n,decoded,sizeof decoded,&len)||!frame_read(decoded,len,&f)||
       (r->has_last&&seq_compare(f.seq,r->last)!=SEQ_NEWER)||!config_decode(f.payload,f.len,&tmp)){
        r->rejected++;return;
    }
    r->config=tmp;r->last=f.seq;r->has_last=true;r->accepted++;
}
void receiver_feed(Receiver *r,const uint8_t *bytes,size_t n){if(!r||(!bytes&&n))return;for(size_t i=0;i<n;i++)collect(&r->collector,bytes[i],receive,r);}
