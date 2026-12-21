#ifndef PERIPHERALS_H
#define PERIPHERALS_H

// Peripherals ----------------------------------------------------------------------------------------------------------------
//
// Author: Jake Nowak
// Date Created: 2026.12.21
//
// Description: Global objects representing the on-board hardware of the "E-Meter".

// Includes -------------------------------------------------------------------------------------------------------------------

#include "peripherals/i2c/mc24lc32.h"
#include "peripherals/eeprom_map.h"

// Global Peripherals ---------------------------------------------------------------------------------------------------------

/// @brief The "E-meter's" physical (on-board) EEPROM. This is responsible for storing all non-volatile variables.
extern mc24lc32_t physicalEeprom;

/// @brief Structure mapping the EEPROM's contents to C datatypes.
static eepromMap_t* const physicalEepromMap = (eepromMap_t*) physicalEeprom.cache;

/// @brief The "E-meter's" virtual memory map. This aggregates all externally accessible memory into a single map for CAN-bus access.
extern virtualEeprom_t virtualEeprom;

extern float temperatureMax;
extern float temperatureMin;
extern float temperatureAvg;
extern uint32_t temperatureMessageCount;

// Functions ------------------------------------------------------------------------------------------------------------------

/**
* @brief Initializes the "E-Meter's" peripherals.
 * @return False if a fatal peripheral failed to initialize, true otherwise.
 */
bool peripheralsInit (void);

/**
 * @brief Re-initializes the "E-Meter's" peripherals after a change has been made to the on-board EEPROM.
 * @param caller Ignored. Used to make function signature compatible with EEPROM dirty hook.
 */
void peripheralsReconfigure (void* caller);


#endif // PERIPHERALS_H