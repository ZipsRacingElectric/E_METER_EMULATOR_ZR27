#ifndef CAN_H
#define CAN_H

// CAN Thread -----------------------------------------------------------------------------------------------------------------
//
// Author: Jake Nowak
// Date Created: 2026.12.21
//
// Description: Objects related the the "E-Meter's" CAN interface.

// Includes -------------------------------------------------------------------------------------------------------------------

// Includes
#include "can/energy_meter.h"

// ChibiOS
#include "ch.h"

// CAN 1 Global Nodes ---------------------------------------------------------------------------------------------------------

/// @brief The energy meter.
extern emeter_t emeter;

// Functions -----------------------------------------------------------------------------------------------------------------

/**
 * @brief Initializes both of the "E-Meter's" CAN interfaces.
 * @param priority The priority to start the CAN threads at.
 * @return False if a fatal error occurred, true otherwise.
 */
bool canInterfaceInit (tprio_t priority);

#endif // CAN_H