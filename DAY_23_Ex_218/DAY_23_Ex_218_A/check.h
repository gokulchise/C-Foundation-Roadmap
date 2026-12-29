#ifndef CHECK_H
#define CHECK_H
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%s:%d: FAIL: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
#endif
