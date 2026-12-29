#include "receiver.h"
#include <assert.h>
#include <stdio.h>
static void send(Receiver *r,uint16_t seq,const uint8_t *p,size_t n,bool corrupt){uint8_t raw[32],wire[70];size_t k=frame_write(seq,p,n,raw,sizeof raw),m=0;assert(k);if(corrupt)raw[k-1]^=1U;assert(encode(raw,k,wire,sizeof wire,&m));receiver_feed(r,wire,m/2);receiver_feed(r,wire+m/2,m-m/2);}
int main(void){Receiver r={.config={100,0}};const uint8_t good[]={1,2,0,200,2,1,1},bad[]={1,2,0,50,2,1,2},next[]={1,2,1,44,2,1,0};
    send(&r,65535,good,sizeof good,false);assert(r.config.interval==200&&r.accepted==1);
    send(&r,65535,next,sizeof next,false);send(&r,0,bad,sizeof bad,false);send(&r,0,next,sizeof next,true);
    assert(r.config.interval==200&&r.last==65535&&r.rejected==3);
    send(&r,0,next,sizeof next,false);assert(r.config.interval==300&&r.last==0&&r.accepted==2);
    printf("Accepted=%u Rejected=%u Last=%u Interval=%u Enabled=%u\n",r.accepted,r.rejected,(unsigned)r.last,(unsigned)r.config.interval,(unsigned)r.config.enabled);
    puts("Transactional commit, CRC, duplicates, rollover: PASS");return 0;}
