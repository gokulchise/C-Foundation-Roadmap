#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include <pthread.h>
typedef uintptr_t (*Enter)(void *);
typedef void (*Leave)(void *,uintptr_t);
typedef struct {Enter enter;Leave leave;void *ctx;} Critical;
typedef struct {uint32_t count,sum;} Snapshot;
typedef struct {Critical lock;Snapshot data;} Shared;
static void update(Shared *s){uintptr_t token=s->lock.enter(s->lock.ctx);s->data.count++;s->data.sum+=3U;s->lock.leave(s->lock.ctx,token);}
static Snapshot snapshot(Shared *s){uintptr_t token=s->lock.enter(s->lock.ctx);Snapshot copy=s->data;s->lock.leave(s->lock.ctx,token);return copy;}
static uintptr_t host_enter(void *p){assert(pthread_mutex_lock(p)==0);return 0;}
static void host_leave(void *p,uintptr_t token){(void)token;assert(pthread_mutex_unlock(p)==0);}
static void *writer(void *p){Shared *s=p;for(unsigned i=0;i<100000;i++)update(s);return NULL;}
int main(void){pthread_mutex_t mutex=PTHREAD_MUTEX_INITIALIZER;Shared s={{host_enter,host_leave,&mutex},{0,0}};pthread_t t;
    assert(pthread_create(&t,NULL,writer,&s)==0);
    for(unsigned i=0;i<100000;i++){Snapshot c=snapshot(&s);assert(c.sum==3U*c.count);}
    assert(pthread_join(t,NULL)==0);Snapshot c=snapshot(&s);assert(c.count==100000U&&c.sum==300000U);
    assert(pthread_mutex_destroy(&mutex)==0);printf("Count=%u Sum=%u\n",(unsigned)c.count,(unsigned)c.sum);puts("Coherent concurrent snapshots: PASS");return 0;}
