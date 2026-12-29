#include "check.h"
unsigned Used(unsigned x)
{
    return x+1U;
}
unsigned Unused(unsigned x)
{
    return x*99U;
}
const unsigned unused_table[32]=
{
    42U
};
int main(void)
{
    CHECK(Used(41U)==42U);
    printf("Used result=%u\n",Used(41U));
}
