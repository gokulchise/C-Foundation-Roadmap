#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

#define ADC_MAX_VALUE (UINT32_C(4095))
#define ADC_REF_MV    (UINT32_C(3300))

/* ADC status codes */
typedef enum
{
    ADC_SUCCESS,
    ADC_INVALID_VALUE,
    ADC_INVALID_REFERENCE,
    ADC_OVERFLOW,
    ADC_NULL_POINTER

} ADC_Status_t;

/* Common ADC scaling function */
static ADC_Status_t ADC_Scale(uint16_t raw,
                              uint32_t reference_mv,
                              uint32_t offset,
                              uint32_t *result)
{
    /* Validate parameters */
    if (result == NULL)
        return ADC_NULL_POINTER;

    if (raw > ADC_MAX_VALUE)
        return ADC_INVALID_VALUE;

    if (reference_mv == 0U)
        return ADC_INVALID_REFERENCE;

    /* Protect multiplication */
    if ((raw != 0U) &&
        (reference_mv > UINT32_MAX / raw))
    {
        return ADC_OVERFLOW;
    }

    uint32_t numerator = (uint32_t)raw * reference_mv;

    /* Protect rounding addition */
    if (numerator > UINT32_MAX - offset)
        return ADC_OVERFLOW;

    /* Perform safe ADC scaling */
    *result = (numerator + offset) / ADC_MAX_VALUE;

    return ADC_SUCCESS;
}

/* ADC scaling with truncation */
ADC_Status_t ADC_ScaleTruncated(uint16_t raw,
                                uint32_t reference_mv,
                                uint32_t *result)
{
    return ADC_Scale(raw, reference_mv, 0U, result);
}

/* ADC scaling with rounding */
ADC_Status_t ADC_ScaleRounded(uint16_t raw,
                              uint32_t reference_mv,
                              uint32_t *result)
{
    return ADC_Scale(raw, reference_mv,
                     ADC_MAX_VALUE / 2U, result);
}

/* Main function */
int main(void)
{
    const uint16_t samples[] = {
        0U, 512U, 1024U, 2048U,
        3072U, 4095U, 4096U
    };

    const uint32_t expected_truncated[] = {
        0U, 412U, 825U, 1650U, 2475U, 3300U
    };

    const uint32_t expected_rounded[] = {
        0U, 413U, 825U, 1650U, 2476U, 3300U
    };

    printf("--- Safe ADC Scaling ---\n\n");
    printf("ADC Raw    Truncated(mV)    Rounded(mV)\n");

    /* Process ADC samples */
    for (size_t i = 0U;
         i < sizeof(samples) / sizeof(samples[0]); i++)
    {
        uint32_t truncated = 123U;
        uint32_t rounded = 123U;

        ADC_Status_t s1 = ADC_ScaleTruncated(
            samples[i], ADC_REF_MV, &truncated);

        ADC_Status_t s2 = ADC_ScaleRounded(
            samples[i], ADC_REF_MV, &rounded);

        if (samples[i] <= ADC_MAX_VALUE)
        {
            assert(s1 == ADC_SUCCESS && s2 == ADC_SUCCESS);
            assert(truncated == expected_truncated[i]);
            assert(rounded == expected_rounded[i]);

            printf("%-11u%-17" PRIu32 "%" PRIu32 "\n",
                   (unsigned int)samples[i],
                   truncated, rounded);
        }
        else
        {
            assert(s1 == ADC_INVALID_VALUE);
            assert(s2 == ADC_INVALID_VALUE);
            assert(truncated == 123U && rounded == 123U);

            printf("%-11uINVALID_VALUE\n",
                   (unsigned int)samples[i]);
        }
    }

    uint32_t result = 123U;

    printf("\n--- Boundary Tests ---\n\n");

    /* Zero reference voltage tests */
    assert(ADC_ScaleTruncated(1000U, 0U, &result)
           == ADC_INVALID_REFERENCE);

    assert(ADC_ScaleRounded(1000U, 0U, &result)
           == ADC_INVALID_REFERENCE);

    assert(result == 123U);

    printf("Zero Reference Test      : PASSED\n");

    /* Multiplication overflow tests */
    assert(ADC_ScaleTruncated(4095U, UINT32_MAX, &result)
           == ADC_OVERFLOW);

    assert(ADC_ScaleRounded(4095U, UINT32_MAX, &result)
           == ADC_OVERFLOW);

    assert(result == 123U);

    printf("Multiplication Overflow  : PASSED\n");

    /* Rounding addition overflow test */
    assert(ADC_ScaleRounded(1U, UINT32_MAX, &result)
           == ADC_OVERFLOW);

    assert(result == 123U);

    printf("Rounding Overflow        : PASSED\n");

    /* NULL pointer tests */
    assert(ADC_ScaleTruncated(1000U, ADC_REF_MV, NULL)
           == ADC_NULL_POINTER);

    assert(ADC_ScaleRounded(1000U, ADC_REF_MV, NULL)
           == ADC_NULL_POINTER);

    printf("NULL Pointer Test        : PASSED\n");

    /* Output preservation test */
    assert(result == 123U);

    printf("Result Preservation Test : PASSED\n");

    printf("\nSafe ADC Scaling Status: COMPLETED\n");

    return 0;
}