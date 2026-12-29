#include "bus.h"
bool Driver_Enable(const Bus *bus)
{
    uint8_t value;
    if (!bus || !bus->read || !bus->write) return false;
    if (!bus->read(bus->ctx, 1U, &value)) return false;
    return bus->write(bus->ctx,1U,(uint8_t)(value | 0x04U));
}
