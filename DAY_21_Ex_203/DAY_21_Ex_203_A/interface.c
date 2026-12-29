#include "interface.h"
bool Interface_Check(const Ops *ops,uint32_t required)
{
    if(!ops || ops->version!=ABI_VERSION || (required & ~(CAP_READ|CAP_WRITE))!=0U || (ops->caps & required)!=required) return false;
    if((ops->caps & CAP_READ) && !ops->read) return false;
    if((ops->caps & CAP_WRITE) && !ops->write) return false;
    return true;
}
