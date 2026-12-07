Day 10 — Exercise 93: Configuration Record and Validation

Concepts: Structures, configuration management, range validation, default values and error handling.

1. Objective
Write a C program to validate an embedded system configuration record.

If any configuration parameter is invalid, load the default configuration instead.

2. Input
- Define the configuration structure:
typedef struct
{
    uint16_t magic;
    uint8_t version;
    uint32_t baud_rate;
    uint16_t sample_interval;
    int16_t temperature_limit;

} Config_t;

Configuration parameters:
Parameter	            Valid value or range	                Default
Magic number	        0xA55A	                                0xA55A
Version	                1	                                    1
Baud rate	            9600, 19200, 38400, 57600, 115200	    115200
Sample interval	        100–5000 ms	                            1000 ms
Temperature limit	    30–100°C	                            60°C

Simulate the following configuration records:
Config_t configs[] = {
    {0xA55A, 1, 9600,   500,  45},
    {0x0000, 1, 9600,   500,  45},
    {0xA55A, 2, 9600,   500,  45},
    {0xA55A, 1, 12345,  500,  45},
    {0xA55A, 1, 115200, 50,   45},
    {0xA55A, 1, 115200, 1000, 120}
};

3. Configuration validation flow

                            Load Configuration Record 
                                        |
                            Validate Configuration ( Magic, Version, Baud rate, Parameter ranges )
                                        |
                ________________________|________________________
                |                                                |
            Valid                                              Invalid 
                |                                                |
    Use Stored Configuration                        Load Default Configuration 
                |________________________________________________|
                                        |
                                Apply Valid Configuration 

4. Programming requirements
- Define the validation status codes:
typedef enum
{
    CONFIG_VALID,
    CONFIG_INVALID_MAGIC,
    CONFIG_INVALID_VERSION,
    CONFIG_INVALID_BAUD_RATE,
    CONFIG_INVALID_INTERVAL,
    CONFIG_INVALID_TEMPERATURE,
    CONFIG_INVALID_PARAM

} ConfigStatus_t;

- Implement the following functions:
void Config_LoadDefaults(Config_t *config);

ConfigStatus_t Config_Validate(
    const Config_t *config);

ConfigStatus_t Config_Load(
    Config_t *config);

const char *Config_GetStatusName(
    ConfigStatus_t status);

void Config_Print(const Config_t *config);

Conditions:
- Validate every configuration parameter.
- Validate NULL pointers.
- Return the first detected validation error in the order shown in the parameter table.
- Load all default values if validation fails.
- Preserve the original configuration if valid.
- Return the original validation status from Config_Load().
- Count valid configurations and default restorations.
- Do not use dynamic memory allocation.

5. Expected output

Configuration 1: VALID
Baud Rate: 9600
Sample Interval: 500 ms
Temperature Limit: 45 C

Configuration 2: INVALID_MAGIC
Defaults Loaded

Configuration 3: INVALID_VERSION
Defaults Loaded

Configuration 4: INVALID_BAUD_RATE
Defaults Loaded

Configuration 5: INVALID_INTERVAL
Defaults Loaded

Configuration 6: INVALID_TEMPERATURE
Defaults Loaded

Total Valid Configurations : 1
Total Default Restorations : 5

Configuration Validation Status: COMPLETED

Print configuration parameters for the valid record and the fallback message for invalid records.

6. Hints
- Validate the magic number:
if (config->magic != 0xA55AU)
{
    return CONFIG_INVALID_MAGIC;
}

- Validate the sample interval:
if ((config->sample_interval < 100U) ||
    (config->sample_interval > 5000U))
{
    return CONFIG_INVALID_INTERVAL;
}

- Load defaults when validation fails:
status = Config_Validate(config);

if (status != CONFIG_VALID)
{
    Config_LoadDefaults(config);
}

return status;

7. Test cases
Condition	                        Expected result
All parameters valid	            VALID
Incorrect magic number	            INVALID_MAGIC
Unsupported version	                INVALID_VERSION
Unsupported baud rate	            INVALID_BAUD_RATE
Sample interval below 100 ms	    INVALID_INTERVAL
Temperature above 100°C	            INVALID_TEMPERATURE
NULL pointer	                    INVALID_PARAM

Time complexity: O(1) per configuration.
Auxiliary space: O(1).

Practical embedded applications: 
    EEPROM configuration storage, Flash memory settings, UART configuration, calibration parameters and industrial controller settings.

Remember: 
    Never apply unvalidated configuration data to embedded hardware.

Implementation assumption: 
    This exercise simulates configuration records in RAM. 
    Actual nonvolatile configuration storage should also use explicit serialization and CRC-based integrity validation.
