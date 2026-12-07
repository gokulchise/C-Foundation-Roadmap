Day 9 — Exercise 85: I2C Retry and Error Propagation

Concepts: I2C communication, retry mechanisms, error codes, return values and fault handling.

1. Objective
Write a C program to read an I2C sensor register with a retry mechanism.

If communication fails, retry the operation up to a maximum of three total attempts. 
If all attempts fail, return the final error code to the calling function.

2. Input
#define MAX_ATTEMPTS    (3U)
#define DEVICE_ADDRESS  (0x48U)
#define REGISTER_ADDR   (0x01U)

- Define communication status codes:
typedef enum
{
    I2C_SUCCESS,
    I2C_NACK,
    I2C_TIMEOUT,
    I2C_BUS_ERROR,
    I2C_INVALID_PARAM
} I2C_Status_t;

Simulate the following three scenarios:
Scenario	Attempt 1	Attempt 2	Attempt 3
1	        SUCCESS	        —	        —
2	        NACK	    TIMEOUT	    SUCCESS
3	        NACK	    TIMEOUT	    BUS_ERROR

Successful register read value: 0x25.

3. Retry mechanism

                             Start I2C Read 
                                    |
                    |--------> Execute Attempt 
                    |               |           Yes 
                    |            Success ?   ---------> Return (SUCCESS)
             Retry  |               |
                    |               | No 
                    |    Yes        |
                    -------- Attempts remaining?
                                    |
                                    | No 
                                    |
                                Return Final Error 

4. Programming requirements
- Implement the following functions:
I2C_Status_t I2C_ReadRegister(
    uint8_t device_address,
    uint8_t register_address,
    uint8_t *data);

I2C_Status_t I2C_ReadWithRetry(
    uint8_t device_address,
    uint8_t register_address,
    uint8_t *data);

const char *I2C_GetErrorName(I2C_Status_t status);

Conditions:
- Simulate I2C responses using predefined status arrays.
- Allow a maximum of three total attempts.
- Stop retrying immediately after success.
- Return the final communication error if all attempts fail.
- Return I2C_INVALID_PARAM immediately for a NULL data pointer.
- Update the output data only after a successful read.
- Do not use dynamic memory allocation.

5. Expected output
Scenario 1:
Attempt 1 : SUCCESS
Register Data : 0x25
Final Status  : SUCCESS

Scenario 2:
Attempt 1 : NACK
Attempt 2 : TIMEOUT
Attempt 3 : SUCCESS
Register Data : 0x25
Final Status  : SUCCESS

Scenario 3:
Attempt 1 : NACK
Attempt 2 : TIMEOUT
Attempt 3 : BUS_ERROR
Final Status  : BUS_ERROR

Total Successful Reads : 2
Total Failed Reads     : 1

I2C Retry Status: COMPLETED

6. Hints
- Implement the retry loop:
for (uint8_t attempt = 0U;
     attempt < MAX_ATTEMPTS;
     attempt++)
{
    status = I2C_ReadRegister(
        device_address,
        register_address,
        data);

    if (status == I2C_SUCCESS)
    {
        return I2C_SUCCESS;
    }
}

- Propagate the final error:
return status;

- Validate the pointer before attempting communication:
if (data == NULL)
{
    return I2C_INVALID_PARAM;
}

7. Test cases
Condition	                        Expected result
First attempt succeeds	            SUCCESS
Second attempt succeeds	            SUCCESS
Third attempt succeeds	            SUCCESS
All attempts return NACK	        NACK
Final attempt returns TIMEOUT	    TIMEOUT
Final attempt returns BUS_ERROR	    BUS_ERROR
NULL data pointer	                INVALID_PARAM — no retries

Time complexity: O(r), where r is the maximum number of attempts.
Auxiliary space: O(1).

Practical embedded applications: 
    I2C sensors, EEPROMs, ADCs, RTC modules and peripheral communication error handling.

Remember: 
    Retry handles temporary communication failures, while error propagation informs the calling function about the final failure.

This exercise simulates I2C communication. Actual firmware also requires bounded transaction timeouts and, where appropriate, I2C bus recovery.
