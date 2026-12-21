// Header
#include "eeprom_map.h"

// Do nothing, not using virtual eeoprom.

// Functions ------------------------------------------------------------------------------------------------------------------

// Header
#include "eeprom_map.h"

// Includes
#include "peripherals.h"
#include <string.h>

// Functions -------------------------------------------------------

bool eepromReadonlyRead (void* object, uint16_t addr, void* data, uint16_t dataCount)
{
    (void) object;

    uint8_t map[16];

    // Memory boundary check
    if (data == NULL || dataCount == 0 ||
        (size_t) addr + dataCount > sizeof (map))
        return false;

    // Populate the read-only memory map
    memcpy (&map[0],  &temperatureMax, sizeof (float));
    memcpy (&map[4],  &temperatureMin, sizeof (float));
    memcpy (&map[8],  &temperatureAvg, sizeof (float));
    memcpy (&map[12], &temperatureMessageCount, sizeof (uint32_t));

    // Copy requested data
    memcpy (data, &map[addr], dataCount);

    return true;
}

bool eepromWriteonlyWrite (void* object, uint16_t addr, const void* data, uint16_t dataCount)
{
	(void) object;
    (void) addr;
	(void) data;
	(void) dataCount;

    return false;
}