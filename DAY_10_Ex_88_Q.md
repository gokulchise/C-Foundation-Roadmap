
Day 10 — Exercise 88: Mock Sensor Driver and Unit Tests

Concepts: Structures, function pointers, mock drivers, error handling and unit testing.

1. Objective
Write a C program to implement a mock temperature sensor driver and verify its functionality using assert() without connecting actual sensor hardware.

2. Input
typedef enum
{
    SENSOR_SUCCESS,
    SENSOR_COMM_ERROR,
    SENSOR_INVALID_PARAM
} SensorStatus_t;

- Define the mock sensor data:
typedef struct
{
    int16_t temperature;
    SensorStatus_t status;

} MockSensor_t;

Simulate the following conditions:
Scenario	            Temperature	    Status
Normal reading	        25°C	        SUCCESS
High temperature	    85°C	        SUCCESS
Negative temperature	−10°C	        SUCCESS
Communication failure	—	            COMM_ERROR

3. Driver architecture

                        Application / Unit Tests [ main() + assert() ] 
                                    |
                            Sensor_Read() [ Generic driver interface ] 
                                    |
                            Function Pointer + Context 
                                    |
                         ___________|____________
                        |                        |
                    Mock Sensor             Real Sensor 
                        25 C                I2C / SPI / ADC 
                Simulated hardware        Future implementation 

The same driver interface can support simulated or actual sensor hardware.    

4. Programming requirements
- Define the sensor driver interface:
typedef struct
{
    void *context;

    SensorStatus_t (*read)(void *context,
                           int16_t *temperature);

} SensorDriver_t;

- Implement the following functions:
SensorStatus_t Sensor_MockRead(
    void *context,
    int16_t *temperature);

SensorStatus_t Sensor_Read(
    const SensorDriver_t *driver,
    int16_t *temperature);

Conditions:
- Use a function pointer to execute the sensor read.
- Support positive and negative temperatures.
- Validate all pointers.
- Propagate communication errors.
- Modify the output temperature only after a successful read.
- Verify results using "assert()"".
- Do not use dynamic memory allocation.

5. Expected output

Test 1: Normal Temperature   - PASSED
Test 2: High Temperature     - PASSED
Test 3: Negative Temperature - PASSED
Test 4: Communication Error  - PASSED
Test 5: NULL Driver          - PASSED
Test 6: NULL Context         - PASSED
Test 7: NULL Callback        - PASSED
Test 8: NULL Output Pointer  - PASSED

Total Tests  : 8
Passed Tests : 8

All Tests Passed.

6. Hints
- Access mock sensor data:
MockSensor_t *sensor = (MockSensor_t *)context;

- Update temperature only on success:
if (sensor->status == SENSOR_SUCCESS)
{
    *temperature = sensor->temperature;
}

return sensor->status;

- Invoke the callback after validating pointers:
return driver->read(driver->context, temperature);

- Verify the result:
assert(status == SENSOR_SUCCESS);
assert(temperature == 25);

7. Test cases
Test	Expected result
Temperature = 25	SUCCESS
Temperature = 85	SUCCESS
Temperature = −10	SUCCESS
Communication failure	COMM_ERROR; output unchanged
NULL driver	INVALID_PARAM
NULL context	INVALID_PARAM
NULL callback	INVALID_PARAM
NULL output pointer	INVALID_PARAM

Time complexity: O(1) per simulated read.
Auxiliary space: O(1).

Practical embedded applications: 
    Sensor driver development, hardware-independent testing, firmware debugging and automated unit testing.

Remember: 
    A mock driver simulates hardware behaviour, allowing firmware logic to be tested without physical hardware.

For this exercise, temperatures are represented as integer degrees Celsius, and assertions must be enabled.

Your task: 
    Write the complete C program implementing the mock sensor driver and all eight unit tests.
