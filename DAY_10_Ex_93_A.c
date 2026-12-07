
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define CONFIG_MAGIC               (0xA55AU)
#define CONFIG_VERSION             (1U)

#define DEFAULT_BAUD_RATE          (115200U)
#define DEFAULT_SAMPLE_INTERVAL    (1000U)
#define DEFAULT_TEMPERATURE_LIMIT  (60)

#define MIN_SAMPLE_INTERVAL        (100U)
#define MAX_SAMPLE_INTERVAL        (5000U)

#define MIN_TEMPERATURE_LIMIT      (30)
#define MAX_TEMPERATURE_LIMIT      (100)

/* Configuration structure */
typedef struct
{
    uint16_t magic;
    uint8_t version;
    uint32_t baud_rate;
    uint16_t sample_interval;
    int16_t temperature_limit;

} Config_t;

/* Configuration validation status */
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

/* Load default configuration */
void Config_LoadDefaults(Config_t *config)
{
    if (config == NULL)
    {
        return;
    }

    config->magic = CONFIG_MAGIC;
    config->version = CONFIG_VERSION;
    config->baud_rate = DEFAULT_BAUD_RATE;
    config->sample_interval = DEFAULT_SAMPLE_INTERVAL;
    config->temperature_limit = DEFAULT_TEMPERATURE_LIMIT;
}

/* Validate configuration parameters */
ConfigStatus_t Config_Validate(const Config_t *config)
{
    if (config == NULL)
    {
        return CONFIG_INVALID_PARAM;
    }

    /* Validate magic number */
    if (config->magic != CONFIG_MAGIC)
    {
        return CONFIG_INVALID_MAGIC;
    }

    /* Validate configuration version */
    if (config->version != CONFIG_VERSION)
    {
        return CONFIG_INVALID_VERSION;
    }

    /* Validate baud rate */
    switch (config->baud_rate)
    {
        case 9600U:
        case 19200U:
        case 38400U:
        case 57600U:
        case 115200U:
            break;

        default:
            return CONFIG_INVALID_BAUD_RATE;
    }

    /* Validate sample interval */
    if ((config->sample_interval < MIN_SAMPLE_INTERVAL) ||
        (config->sample_interval > MAX_SAMPLE_INTERVAL))
    {
        return CONFIG_INVALID_INTERVAL;
    }

    /* Validate temperature limit */
    if ((config->temperature_limit < MIN_TEMPERATURE_LIMIT) ||
        (config->temperature_limit > MAX_TEMPERATURE_LIMIT))
    {
        return CONFIG_INVALID_TEMPERATURE;
    }

    return CONFIG_VALID;
}

/* Validate and load configuration */
ConfigStatus_t Config_Load(Config_t *config)
{
    if (config == NULL)
    {
        return CONFIG_INVALID_PARAM;
    }

    ConfigStatus_t status = Config_Validate(config);

    /* Restore defaults if validation fails */
    if (status != CONFIG_VALID)
    {
        Config_LoadDefaults(config);
    }

    /* Return original validation status */
    return status;
}

/* Return configuration status name */
const char *Config_GetStatusName(ConfigStatus_t status)
{
    switch (status)
    {
        case CONFIG_VALID:
            return "VALID";

        case CONFIG_INVALID_MAGIC:
            return "INVALID_MAGIC";

        case CONFIG_INVALID_VERSION:
            return "INVALID_VERSION";

        case CONFIG_INVALID_BAUD_RATE:
            return "INVALID_BAUD_RATE";

        case CONFIG_INVALID_INTERVAL:
            return "INVALID_INTERVAL";

        case CONFIG_INVALID_TEMPERATURE:
            return "INVALID_TEMPERATURE";

        case CONFIG_INVALID_PARAM:
            return "INVALID_PARAM";

        default:
            return "UNKNOWN_STATUS";
    }
}

/* Display configuration parameters */
void Config_Print(const Config_t *config)
{
    if (config == NULL)
    {
        return;
    }

    printf("Baud Rate: %" PRIu32 "\n",
           config->baud_rate);

    printf("Sample Interval: %u ms\n",
           (unsigned int)config->sample_interval);

    printf("Temperature Limit: %d C\n",
           (int)config->temperature_limit);
}

/* Main function */
int main(void)
{
    Config_t configs[] = {
        {0xA55AU, 1U, 9600U,   500U,  45},
        {0x0000U, 1U, 9600U,   500U,  45},
        {0xA55AU, 2U, 9600U,   500U,  45},
        {0xA55AU, 1U, 12345U,  500U,  45},
        {0xA55AU, 1U, 115200U, 50U,   45},
        {0xA55AU, 1U, 115200U, 1000U, 120}
    };

    uint16_t valid_count = 0U;
    uint16_t default_count = 0U;

    ConfigStatus_t status;

    uint16_t count = sizeof(configs) /
                     sizeof(configs[0]);

    /* Process configuration records */
    for (uint16_t i = 0U; i < count; i++)
    {
        status = Config_Load(&configs[i]);

        printf("Configuration %u: %s\n",
               (unsigned int)(i + 1U),
               Config_GetStatusName(status));

        if (status == CONFIG_VALID)
        {
            valid_count++;

            Config_Print(&configs[i]);
        }
        else
        {
            default_count++;

            printf("Defaults Loaded\n");
        }

        printf("\n");
    }

    /* Display validation statistics */
    printf("Total Valid Configurations : %u\n",
           (unsigned int)valid_count);

    printf("Total Default Restorations : %u\n",
           (unsigned int)default_count);

    printf("\nConfiguration Validation Status: COMPLETED\n");

    return 0;
}

