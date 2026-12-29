Exercise 207 — Always-On Test Harness and Failure Reporting

Objective: 
	Develop a reusable test framework that remains active even when NDEBUG is defined.


#define CHECK(expr) do {                                  \
    if (!(expr)) {                                        \
        fprintf(stderr, "%s:%d: FAIL: %s\n",              \
                __FILE__, __LINE__, #expr);                \
        exit(EXIT_FAILURE);                               \
    }                                                     \
} while (0)


Explanation: 
	Unlike standard assert(), this test macro remains active in release builds.