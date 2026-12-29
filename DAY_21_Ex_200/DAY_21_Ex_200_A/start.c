#include "start.h"
bool Start_Device(Execute execute, void *ctx)
{ return execute && execute(ctx,RESET) && execute(ctx,CONFIGURE) && execute(ctx,ENABLE); }
