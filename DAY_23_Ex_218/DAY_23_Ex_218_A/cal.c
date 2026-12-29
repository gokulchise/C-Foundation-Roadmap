#include "cal.h"
const int cal_offset=5;
static int offset(void)
{
    return cal_offset;
}
int Cal_Apply(int raw)
{
    return raw+offset();
}
