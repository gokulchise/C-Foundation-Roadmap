#include "sequence.h"
#include <assert.h>
#include <stdio.h>
int main(void){assert(seq_compare(0,65535)==SEQ_NEWER);assert(seq_compare(65535,0)==SEQ_OLDER);
    assert(seq_compare(10,10)==SEQ_EQUAL);assert(seq_compare(32768,0)==SEQ_AMBIGUOUS);
    puts("0 after 65535: NEWER\n65535 after 0: OLDER\nHalf-range difference: AMBIGUOUS\nAll checks: PASS");return 0;}
