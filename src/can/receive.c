// Header
#include "receive.h"

// Includes
#include "peripherals.h"
#include "can/can_thread.h"
#include "can/eeprom_can.h"

// Message IDs ----------------------------------------------------------------------------------------------------------------

#define EEPROM_COMMAND_MESSAGE_ID 		0x022
#define EMETER_TEMPERATURE_MESSAGE_ID	0x60D

// Conversions ----------------------------------------------------------------------------------------------------------------

#define CELL_TEMP_FACTOR 				0.1f

// Receive Functions ----------------------------------------------------------------------------------------------------------

static void receiveTemperatureMessage (CANRxFrame* frame)
{
    temperatureMax = frame->data16[0] * 0.1f;
    temperatureMin = frame->data16[1] * 0.1f;
    temperatureAvg = frame->data16[2] * 0.1f;

    temperatureMessageCount++;
}

int8_t receiveMessage (void* configPtr, CANRxFrame* frame)
{
    canThreadConfig_t* config = configPtr;

    // Verify message format
    if (frame->IDE != CAN_IDE_STD || frame->RTR != CAN_RTR_DATA)
        return -1;

    switch (frame->SID)
    {
        case EEPROM_COMMAND_MESSAGE_ID:

            if (frame->DLC < 3 || frame->DLC > 8)
                return -1;

            eepromHandleCanCommand (frame, config->driver, (eeprom_t*) &virtualEeprom);
            return 0;

        case EMETER_TEMPERATURE_MESSAGE_ID:

            if (frame->DLC != 8)
                return -1;

            receiveTemperatureMessage (frame);

            return 0;

        default:
            return -1;
    }
}