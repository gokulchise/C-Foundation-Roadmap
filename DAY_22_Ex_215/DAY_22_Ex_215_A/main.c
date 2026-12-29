#include "classify.h"
#include "check.h"
int main(void)
{
    CHECK(Classify(-1)==LOW);
    CHECK(Classify(0)==NORMAL);
    CHECK(Classify(99)==NORMAL);
    CHECK(Classify(100)==NORMAL);
    CHECK(Classify(101)==HIGH);
    puts("All classifier boundaries: PASS"); return 0;
}
