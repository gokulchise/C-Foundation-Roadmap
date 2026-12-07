
#include <stdio.h>
#include <stdint.h>

#define MAX_ATTEMPTS    (3U)
#define DEVICE_ADDRESS  (0x48U)
#define REGISTER_ADDR   (0x01U)

/* I2C communication status codes */
typedef enum
{
    I2C_SUCCESS,
    I2C_NACK,
    I2C_TIMEOUT,
    I2C_BUS_ERROR,
    I2C_INVALID_PARAM
} I2C_Status_t;

/* Simulated I2C responses */
static const I2C_Status_t responses[][MAX_ATTEMPTS] = {
    {I2C_SUCCESS, I2C_SUCCESS, I2C_SUCCESS},
    {I2C_NACK, I2C_TIMEOUT, I2C_SUCCESS},
    {I2C_NACK, I2C_TIMEOUT, I2C_BUS_ERROR}
};

static uint8_t scenario_index = 0U;
static uint8_t attempt_index = 0U;

/* Return error name */
const char *I2C_GetErrorName(I2C_Status_t status)
{
    switch (status)
    {
        case I2C_SUCCESS:
            return "SUCCESS";

        case I2C_NACK:
            return "NACK";

        case I2C_TIMEOUT:
            return "TIMEOUT";

        case I2C_BUS_ERROR:
            return "BUS_ERROR";

        case I2C_INVALID_PARAM:
            return "INVALID_PARAM";

        default:
            return "UNKNOWN_ERROR";
    }
}

/* Simulate a single I2C register read */
I2C_Status_t I2C_ReadRegister(
    uint8_t device_address,
    uint8_t register_address,
    uint8_t *data)
{
    I2C_Status_t status;

    /* Validate input parameters */
    if ((data == NULL) ||
        (device_address != DEVICE_ADDRESS) ||
        (register_address != REGISTER_ADDR))
    {
        return I2C_INVALID_PARAM;
    }

    /* Validate simulation boundaries */
    if ((scenario_index >= 3U) ||
        (attempt_index >= MAX_ATTEMPTS))
    {
        return I2C_INVALID_PARAM;
    }

    /* Get simulated response */
    status = responses[scenario_index][attempt_index];

    attempt_index++;

    /* Update data only after successful read */
    if (status == I2C_SUCCESS)
    {
        *data = 0x25U;
    }

    return status;
}

/* I2C register read with retry mechanism */
I2C_Status_t I2C_ReadWithRetry(
    uint8_t device_address,
    uint8_t register_address,
    uint8_t *data)
{
    I2C_Status_t status = I2C_INVALID_PARAM;

    if (data == NULL)
    {
        return I2C_INVALID_PARAM;
    }

    for (uint8_t attempt = 0U;
         attempt < MAX_ATTEMPTS;
         attempt++)
    {
        status = I2C_ReadRegister(
            device_address,
            register_address,
            data);

        printf("Attempt %u : %s\n",
               (unsigned int)(attempt + 1U),
               I2C_GetErrorName(status));

        /* Stop retrying after success */
        if (status == I2C_SUCCESS)
        {
            return I2C_SUCCESS;
        }

        /* Do not retry invalid parameters */
        if (status == I2C_INVALID_PARAM)
        {
            return status;
        }
    }

    /* Propagate final communication error */
    return status;
}

/* Main function */
int main(void)
{
    uint8_t data;
    uint16_t success_count = 0U;
    uint16_t failure_count = 0U;

    I2C_Status_t status;

    for (uint8_t i = 0U; i < 3U; i++)
    {
        scenario_index = i;
        attempt_index = 0U;
        data = 0U;

        printf("Scenario %u:\n",
               (unsigned int)(i + 1U));

        status = I2C_ReadWithRetry(
            DEVICE_ADDRESS,
            REGISTER_ADDR,
            &data);

        if (status == I2C_SUCCESS)
        {
            success_count++;

            printf("Register Data : 0x%02X\n",
                   (unsigned int)data);
        }
        else
        {
            failure_count++;
        }

        printf("Final Status  : %s\n\n",
               I2C_GetErrorName(status));
    }

    printf("Total Successful Reads : %u\n",
           (unsigned int)success_count);

    printf("Total Failed Reads     : %u\n",
           (unsigned int)failure_count);

    printf("\nI2C Retry Status: COMPLETED\n");

    return 0;
}

