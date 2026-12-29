#include "check.h"
#include <stdint.h>
uint32_t initialized=123U;
uint32_t zero_buffer[64];
const uint32_t lookup[4]=
{
    1,2,3,4
};
int main(void)
{
    CHECK(initialized==123U&&zero_buffer[63]==0U&&lookup[3]==4U);
    zero_buffer[0]=lookup[2];
    CHECK(zero_buffer[0]==3U);
    puts("Initialized, zero and const storage PASS");
}
