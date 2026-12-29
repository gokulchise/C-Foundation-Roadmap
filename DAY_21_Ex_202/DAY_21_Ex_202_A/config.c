#include "config.h"
bool Config_Commit(Config *active,const Config *candidate)
{
    if(!active || !candidate) return false;
    Config c=*candidate;
    if(c.interval_ms<10U || c.interval_ms>1000U || c.channel>=4U || c.low>=c.high) return false;
    *active=c; return true;
}
