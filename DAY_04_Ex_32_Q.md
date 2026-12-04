Day 4 — Exercise 32: Pointer to Constant Data

1. Learning objective
In Exercise 31, you learned how to access and modify structure members using structure pointers.

In Exercise 32, you will learn how to protect sensor configuration data from accidental modification using const pointers.

In embedded firmware, this is particularly useful for:
- Protecting sensor calibration parameters.
- Preventing accidental changes to peripheral configuration.
- Passing read-only configuration to driver functions.
- Designing safer APIs for ADC, UART, I2C and SPI drivers.
- Improving code maintainability through const correctness.

2. Theory — Pointer to constant data
Consider:
    int value = 100;
    const int *ptr = &value;

Here, ptr is a pointer to constant data.
    printf("%d", *ptr);  // Allowed: reading
    *ptr = 200;          // Error: modifying through ptr

However:
    value = 200;         // Allowed: original variable is not const

Important: "const int *ptr" prevents modification through that pointer. It does not necessarily make the underlying object immutable.

Understand three pointer declarations
Declaration	                    Data modification through pointer	Pointer reassignment
const int *ptr	                Not allowed	                        Allowed
int *const ptr = &value	        Allowed	                            Not allowed
const int *const ptr = &value	Not allowed	                        Not allowed

3. Problem statement
Imagine an embedded system with three temperature sensors.

Each sensor has fixed calibration parameters.
Sensor ID	Raw temperature	Calibration offset
1	30.0°C	+1.5°C
2	35.0°C	-2.0°C
3	28.0°C	+0.5°C

Your task is to calculate calibrated temperatures without modifying the original sensor configurations.

Formula: Tcalibrated = Traw + Toffset 

4. Structure definitions
Use the following structures.

A. Sensor configuration
typedef struct {

    int sensorID;
    float rawTemperature;
    float calibrationOffset;

} SensorConfig;

B. Sensor result
typedef struct {

    int sensorID;
    float calibratedTemperature;

} SensorResult;

Why two structures?
- SensorConfig holds read-only input data, while SensorResult holds calculated output data. 
- This separates configuration from runtime results.

5. Your programming tasks
Implement the following requirements yourself.
1. Define SENSOR_COUNT as 3.
2. Create a const SensorConfig array containing the three configurations.
3. Create a SensorResult array for storing results.
4. Declare a pointer to constant sensor configuration:
    const SensorConfig *configPtr;
1. Use a for loop to process all three sensors.
2. Inside the loop, assign the current sensor configuration address to configPtr.
3. Read the sensor configuration members using the -> operator.
4. Calculate the calibrated temperature.
5. Store the calculated temperature in the corresponding SensorResult structure.
6. Display the sensor ID, raw temperature, offset and calibrated temperature.
Restrictions: Do not modify the configuration array, do not use global variables, and do not create separate processing functions for each sensor.

6. Expected output
Sensor ID               : 1
Raw Temperature         : 30.00 C
Calibration Offset      : 1.50 C
Calibrated Temperature  : 31.50 C

Sensor ID               : 2
Raw Temperature         : 35.00 C
Calibration Offset      : -2.00 C
Calibrated Temperature  : 33.00 C

Sensor ID               : 3
Raw Temperature         : 28.00 C
Calibration Offset      : 0.50 C
Calibrated Temperature  : 28.50 C

7. Embedded firmware connection
Consider a temperature sensor driver with this function:
    float readTemperature(const SensorConfig *config);

The function receives a pointer to constant configuration.
Inside the function:
    float offset = config->calibrationOffset;  // Valid
    config->calibrationOffset = 5.0f;          // Invalid

- This is a common API design technique in embedded firmware: read-only configuration, separately managed runtime state.
- One important distinction: const does not guarantee Flash storage. Actual placement depends on your MCU, compiler and linker configuration.
