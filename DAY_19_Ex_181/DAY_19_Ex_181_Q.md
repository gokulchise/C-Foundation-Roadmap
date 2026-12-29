Exercise 181 — Transactional TLV Configuration Decoder

Objective: 
	Decode configuration packets without modifying the existing configuration when any field is invalid.


typedef struct
{
    uint16_t interval;
    uint8_t enabled;

} Config;

Explanation: 
	Decode into a temporary structure, validate every field and commit only after the entire packet passes validation.