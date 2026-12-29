#include "lifecycle.h"
void Lifecycle_Stop(Lifecycle *l)
{ if(!l || !l->release || l->count>3U) return; while(l->count) { --l->count; l->release(l->ctx,l->count); } }
bool Lifecycle_Start(Lifecycle *l)
{
    if(!l || !l->acquire || !l->release || l->count!=0U) return false;
    while(l->count<3U){ if(!l->acquire(l->ctx,l->count)){ Lifecycle_Stop(l); return false; } ++l->count; }
    return true;
}
