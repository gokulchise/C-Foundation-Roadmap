/*
Exercise 142: Matrix Operations

Concepts: Matrix addition, subtraction, transpose, multiplication, nested loops and pointer-to-array parameters.


1. Objective
Develop a C program to perform matrix addition, subtraction, transpose and multiplication using fixed-size two-dimensional arrays with safe arithmetic and input validation.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#define MATRIX_SIZE      3U
#define MATRIX_MAX_VALUE INT32_C(1000)

/* Compile-time arithmetic safety */
_Static_assert((int64_t)MATRIX_SIZE * MATRIX_MAX_VALUE *
               MATRIX_MAX_VALUE <= INT32_MAX,
               "Matrix multiplication may overflow");

_Static_assert(INT64_C(2) * MATRIX_MAX_VALUE <= INT32_MAX,
               "Addition or subtraction may overflow");

/* Matrix operation status codes */
typedef enum
{
    MATRIX_SUCCESS,
    MATRIX_NULL_POINTER,
    MATRIX_INVALID_VALUE

} MatrixStatus_t;

/* Validate every input element */
static MatrixStatus_t Matrix_Validate(
    int32_t (*m)[MATRIX_SIZE])
{
    if (m == NULL)
        return MATRIX_NULL_POINTER;

    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
            if (m[i][j] < -MATRIX_MAX_VALUE ||
                m[i][j] > MATRIX_MAX_VALUE)
                return MATRIX_INVALID_VALUE;

    return MATRIX_SUCCESS;
}

/* Validate binary-operation arguments */
static MatrixStatus_t Matrix_ValidatePair(
    int32_t (*a)[MATRIX_SIZE],
    int32_t (*b)[MATRIX_SIZE],
    int32_t (*result)[MATRIX_SIZE])
{
    if (a == NULL || b == NULL || result == NULL)
        return MATRIX_NULL_POINTER;

    MatrixStatus_t status = Matrix_Validate(a);

    if (status != MATRIX_SUCCESS)
        return status;

    return Matrix_Validate(b);
}

/* Matrix addition */
MatrixStatus_t Matrix_Add(
    int32_t (*a)[MATRIX_SIZE],
    int32_t (*b)[MATRIX_SIZE],
    int32_t (*result)[MATRIX_SIZE])
{
    MatrixStatus_t status = Matrix_ValidatePair(a, b, result);

    if (status != MATRIX_SUCCESS)
        return status;

    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
            result[i][j] = a[i][j] + b[i][j];

    return MATRIX_SUCCESS;
}

/* Matrix subtraction */
MatrixStatus_t Matrix_Subtract(
    int32_t (*a)[MATRIX_SIZE],
    int32_t (*b)[MATRIX_SIZE],
    int32_t (*result)[MATRIX_SIZE])
{
    MatrixStatus_t status = Matrix_ValidatePair(a, b, result);

    if (status != MATRIX_SUCCESS)
        return status;

    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
            result[i][j] = a[i][j] - b[i][j];

    return MATRIX_SUCCESS;
}

/* Matrix transpose */
MatrixStatus_t Matrix_Transpose(
    int32_t (*matrix)[MATRIX_SIZE],
    int32_t (*result)[MATRIX_SIZE])
{
    if (result == NULL)
        return MATRIX_NULL_POINTER;

    MatrixStatus_t status = Matrix_Validate(matrix);

    if (status != MATRIX_SUCCESS)
        return status;

    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
            result[j][i] = matrix[i][j];

    return MATRIX_SUCCESS;
}

/* Matrix multiplication */
MatrixStatus_t Matrix_Multiply(
    int32_t (*a)[MATRIX_SIZE],
    int32_t (*b)[MATRIX_SIZE],
    int32_t (*result)[MATRIX_SIZE])
{
    MatrixStatus_t status = Matrix_ValidatePair(a, b, result);

    if (status != MATRIX_SUCCESS)
        return status;

    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
    {
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
        {
            int32_t sum = 0;

            for (size_t k = 0U; k < MATRIX_SIZE; ++k)
                sum += a[i][k] * b[k][j];

            result[i][j] = sum;
        }
    }

    return MATRIX_SUCCESS;
}

/* Print results without restricting numeric range */
MatrixStatus_t Matrix_Print(
    int32_t (*matrix)[MATRIX_SIZE])
{
    if (matrix == NULL)
        return MATRIX_NULL_POINTER;

    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
    {
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
            printf("%5" PRId32, matrix[i][j]);

        putchar('\n');
    }

    return MATRIX_SUCCESS;
}

/* Always-active verification macro */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", \
                __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Additional verification tests */
static void Matrix_Test(int32_t (*a)[MATRIX_SIZE])
{
    int32_t identity[3][3] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    };

    int32_t zero[3][3] = {0};
    int32_t high[3][3];
    int32_t low[3][3];
    int32_t result[3][3];
    int32_t temp[3][3];

    /* Subtraction and identity matrix tests */
    CHECK(Matrix_Subtract(a, a, result) == MATRIX_SUCCESS);

    CHECK(memcmp(result, zero, sizeof(result)) == 0);

    CHECK(Matrix_Multiply(a, identity, result)
          == MATRIX_SUCCESS);

    CHECK(memcmp(result, a, sizeof(result)) == 0);

    puts("Identity Matrix Test      : PASSED");

    /* Zero matrix test */
    CHECK(Matrix_Multiply(a, zero, result) == MATRIX_SUCCESS);

    CHECK(memcmp(result, zero, sizeof(result)) == 0);

    puts("Zero Matrix Test          : PASSED");

    /* Double transpose test */
    CHECK(Matrix_Transpose(a, temp) == MATRIX_SUCCESS);

    CHECK(Matrix_Transpose(temp, result) == MATRIX_SUCCESS);

    CHECK(memcmp(result, a, sizeof(result)) == 0);

    /* Prepare arithmetic boundary matrices */
    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
    {
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
        {
            high[i][j] = MATRIX_MAX_VALUE;
            low[i][j] = -MATRIX_MAX_VALUE;
        }
    }

    /* Negative multiplication test */
    CHECK(Matrix_Multiply(high, low, result)
          == MATRIX_SUCCESS);

    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
            CHECK(result[i][j] == -INT32_C(3000000));

    puts("Negative Value Test       : PASSED");

    /* Arithmetic boundary tests */
    CHECK(Matrix_Add(high, high, result) == MATRIX_SUCCESS);

    CHECK(result[2][2] == 2000);

    CHECK(Matrix_Subtract(low, high, result) == MATRIX_SUCCESS);

    CHECK(result[2][2] == -2000);

    CHECK(Matrix_Multiply(high, high, result)
          == MATRIX_SUCCESS);

    for (size_t i = 0U; i < MATRIX_SIZE; ++i)
        for (size_t j = 0U; j < MATRIX_SIZE; ++j)
            CHECK(result[i][j] == INT32_C(3000000));

    puts("Arithmetic Boundary Test  : PASSED");

    /* Save result before failure tests */
    memcpy(temp, result, sizeof(temp));

    /* Invalid input value tests */
    high[2][2] = 1001;
    low[2][2] = -1001;

    CHECK(Matrix_Add(a, high, result) == MATRIX_INVALID_VALUE);

    CHECK(Matrix_Subtract(low, a, result)
          == MATRIX_INVALID_VALUE);

    CHECK(Matrix_Transpose(high, result)
          == MATRIX_INVALID_VALUE);

    CHECK(Matrix_Multiply(a, low, result)
          == MATRIX_INVALID_VALUE);

    puts("Invalid Value Test        : PASSED");

    /* NULL pointer tests */
    CHECK(Matrix_Add(NULL, a, result) == MATRIX_NULL_POINTER);

    CHECK(Matrix_Subtract(a, NULL, result)
          == MATRIX_NULL_POINTER);

    CHECK(Matrix_Multiply(a, a, NULL) == MATRIX_NULL_POINTER);

    CHECK(Matrix_Transpose(NULL, result) == MATRIX_NULL_POINTER);

    CHECK(Matrix_Transpose(a, NULL) == MATRIX_NULL_POINTER);

    CHECK(Matrix_Print(NULL) == MATRIX_NULL_POINTER);

    puts("NULL Pointer Test         : PASSED");

    /* Verify output preservation */
    CHECK(memcmp(temp, result, sizeof(result)) == 0);

    puts("Output Preservation Test  : PASSED");
}

/* Main application */
int main(void)
{
    int32_t a[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int32_t b[3][3] = {
        {9, 8, 7},
        {6, 5, 4},
        {3, 2, 1}
    };

    int32_t result[3][3];

    /* Expected results */
    const int32_t add[3][3] = {
        {10, 10, 10}, {10, 10, 10}, {10, 10, 10}
    };

    const int32_t sub[3][3] = {
        {-8, -6, -4}, {-2, 0, 2}, {4, 6, 8}
    };

    const int32_t trans[3][3] = {
        {1, 4, 7}, {2, 5, 8}, {3, 6, 9}
    };

    const int32_t mul[3][3] = {
        {30, 24, 18}, {84, 69, 54}, {138, 114, 90}
    };

    puts("--- Matrix Operations ---\n");

    puts("Matrix A:");
    CHECK(Matrix_Print(a) == MATRIX_SUCCESS);

    puts("\nMatrix B:");
    CHECK(Matrix_Print(b) == MATRIX_SUCCESS);

    /* 1. Matrix addition */
    puts("\n--- Matrix Addition (A + B) ---\n");

    CHECK(Matrix_Add(a, b, result) == MATRIX_SUCCESS);

    CHECK(memcmp(result, add, sizeof(result)) == 0);

    CHECK(Matrix_Print(result) == MATRIX_SUCCESS);

    /* 2. Matrix subtraction */
    puts("\n--- Matrix Subtraction (A - B) ---\n");

    CHECK(Matrix_Subtract(a, b, result) == MATRIX_SUCCESS);

    CHECK(memcmp(result, sub, sizeof(result)) == 0);

    CHECK(Matrix_Print(result) == MATRIX_SUCCESS);

    /* 3. Matrix transpose */
    puts("\n--- Matrix Transpose (A^T) ---\n");

    CHECK(Matrix_Transpose(a, result) == MATRIX_SUCCESS);

    CHECK(memcmp(result, trans, sizeof(result)) == 0);

    CHECK(Matrix_Print(result) == MATRIX_SUCCESS);

    /* 4. Matrix multiplication */
    puts("\n--- Matrix Multiplication (A x B) ---\n");

    CHECK(Matrix_Multiply(a, b, result) == MATRIX_SUCCESS);

    CHECK(memcmp(result, mul, sizeof(result)) == 0);

    CHECK(Matrix_Print(result) == MATRIX_SUCCESS);

    /* 5. Verification */
    puts("\n--- Verification ---\n");

    puts("Matrix Addition Test      : PASSED");
    puts("Matrix Subtraction Test   : PASSED");
    puts("Matrix Transpose Test     : PASSED");
    puts("Matrix Multiplication Test: PASSED");

    Matrix_Test(a);

    puts("\nMatrix Operation Status: COMPLETED");

    return EXIT_SUCCESS;
}