#include "fault.h"
#include <stdint.h>
#define STRING(n,s) [n] = s,
static const char *const names[] = { FAULT_LIST(STRING) };
#undef STRING
_Static_assert(sizeof names / sizeof names[0] == FAULT_COUNT, "Fault table mismatch");
const char *Fault_Name(Fault_t fault) { return (uintmax_t)fault < FAULT_COUNT ? names[fault] : "Unknown fault"; }
