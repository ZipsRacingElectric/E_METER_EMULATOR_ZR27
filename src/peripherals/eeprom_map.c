// Header
#include "eeprom_map.h"

// Do nothing, not using virtual eeoprom.

// Functions ------------------------------------------------------------------------------------------------------------------

bool eepromReadonlyRead (void* object, uint16_t addr, void* data, uint16_t dataCount)
{
	(void) object;
    (void) addr;
    (void) data;
    (void) dataCount;
}

bool eepromWriteonlyWrite (void* object, uint16_t addr, const void* data, uint16_t dataCount)
{
	(void) object;
    (void) addr;
	(void) data;
	(void) dataCount;
}