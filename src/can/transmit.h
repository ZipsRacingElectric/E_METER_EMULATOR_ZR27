#ifndef TRANSMIT_H
#define TRANSMIT_H

// "E-Meter" CAN Transmitters -------------------------------------------------------------------------------------------------------
//
// Author: Jake Nowak
// Date Created: 2024.10.21
//
// Description: Functions for transmitting CAN messages that aren't directed towards a specific CAN node.

// Includes -------------------------------------------------------------------------------------------------------------------

// ChibiOS
#include "hal.h"

// Functions ------------------------------------------------------------------------------------------------------------------

/**
 * @brief Transmits the "E-Meter" measurement message, measurments are defined by user in the EEPROM. 
 * @param driver The CAN driver to use.
 * @param timeout The interval to timeout after.
 * @return The result of the CAN operation.
 */
msg_t transmitMeasurementMessage (CANDriver* driver, sysinterval_t timeout);

/**
 * @brief Transmits the "E-Meter" status message, given its current state.
 * @param driver The CAN driver to use.
 * @param timeout The interval to timeout after.
 * @return The result of the CAN operation.
 */
msg_t transmitStatusMessage (CANDriver* driver, sysinterval_t timeout);


#endif // TRANSMIT_H