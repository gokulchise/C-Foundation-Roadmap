Exercise 202 — Configuration Validation and Commit

Objective: 
	Validate proposed sensor configuration parameters before replacing the active configuration.


typedef struct
{
    uint16_t interval_ms;
    uint8_t channel;
    int16_t low;
    int16_t high;

} Config;


Explanation: 
	Copy the candidate configuration, validate all fields, and commit only if every condition succeeds.