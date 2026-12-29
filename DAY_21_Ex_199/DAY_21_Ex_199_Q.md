Exercise 199 — Dependency Injection for a Register Bus

Objective: 
	Create a hardware-independent register driver using injected bus read and write functions.


typedef struct
{
    void *ctx;

    bool (*read)(void *, uint8_t, uint8_t *);
    bool (*write)(void *, uint8_t, uint8_t);

} Bus;


Explanation: 
	The driver depends on a common bus interface instead of a specific I2C or SPI implementation.