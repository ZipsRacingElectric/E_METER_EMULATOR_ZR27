// Header 
#include "transmit.h"

// Includes 
#include "can.h"
#include "peripherals.h"

#include <string.h>

// Message IDs -----------------------------------------------------------------------------------------------------------------

#define MEASUREMENT_MESSAGE_ID          0x10D
#define STATUS_MESSAGE_ID               0x40D

// Conversions -----------------------------------------------------------------------------------------------------------------

// Functions -------------------------------------------------------------------------------------------------------------------

msg_t transmitMeasurementMessage(CANDriver *driver, sysinterval_t timeout)
{
    CANTxFrame frame =
    {
        .DLC = 8,
        .IDE = CAN_IDE_STD,
        .SID = MEASUREMENT_MESSAGE_ID,
    };

    memcpy (&frame.data8[0], &physicalEepromMap->current, sizeof(float));
    memcpy (&frame.data8[4], &physicalEepromMap->voltage, sizeof(float));

   return canTransmitTimeout(driver, CAN_ANY_MAILBOX, &frame, timeout);
}

msg_t transmitStatusMessage(CANDriver *driver, sysinterval_t timeout)
{
    CANTxFrame frame =
    {
        .DLC = 8,
        .IDE = CAN_IDE_STD,
        .SID = STATUS_MESSAGE_ID,
    };
    frame.data8[0] = (physicalEepromMap->violation       ? 0x01 : 0) |
                     (physicalEepromMap->logging         ? 0x02 : 0) |
                     (physicalEepromMap->faultActive     ? 0x03 : 0) |
                     (physicalEepromMap->faultPrevActive ? 0x04 : 0);

    memcpy (&frame.data8[1], &physicalEepromMap->energy, sizeof(float));

    return canTransmitTimeout(driver, CAN_ANY_MAILBOX, &frame, timeout);
}