// Header
#include "can.h"

// Includes -------------------------------------------------------------------------------------------------------------------

// Includes
#include "can/can_thread.h"
#include "can/receive.h"
#include "can/transmit.h"

// ChibiOS
#include "hal.h"

// C Standard Library
#include <string.h>

// Global Nodes ---------------------------------------------------------------------------------------------------------------

emeter_t emeter;

#define CAN1_NODE_COUNT (sizeof (can1Nodes) / sizeof (canNode_t*))
canNode_t* can1Nodes [] =
{
	(canNode_t*) &emeter
};

// Configurations -------------------------------------------------------------------------------------------------------------

static const canThreadConfig_t CAN1_CONFIG =
{
	.name			= "can1_rx",
	.driver			= &CAND1,
	.period			= TIME_MS2I (10),
	.nodes			= can1Nodes,
	.nodeCount		= CAN1_NODE_COUNT,
	.rxHandler		= receiveMessage,
	.bridgeDriver	= NULL
};

#define CAN_TX_THREAD_PERIOD TIME_MS2I (250)

static const CANConfig CAN_DRIVER_CONFIG =
{
    .mcr = CAN_MCR_ABOM |       // Automatic bus-off management
           CAN_MCR_AWUM |       // Automatic wakeup mode
           CAN_MCR_TXFP,        // Chronological FIFO priority

    .btr = CAN_BTR_SJW (1) |    // 2 TQ resynchronization jump
           CAN_BTR_TS2 (1) |    // 2 TQ for time segment 2
           CAN_BTR_TS1 (10) |   // 11 TQ for time segment 1
           CAN_BTR_BRP (5)      // Baudrate divisor of 6 (500 kbps)
};

static const emeterConfig_t EMETER_CONFIG =
{
    .driver = &CAND1,
    .timeoutPeriod  = TIME_MS2I (300)
};

// Thread --------------------------------------------------------------------------------------------------------------------

static CAN_THREAD_WORKING_AREA (can1RxThreadWa);

static THD_WORKING_AREA (can1TxThreadWa, 512);
THD_FUNCTION (can1TxThread, arg)
{
	(void) arg;
	chRegSetThreadName ("can1_tx");

	systime_t timeCurrent = chVTGetSystemTimeX ();
	while (true)
	{
		// Sleep until next loop.
		systime_t timeNext = chTimeAddX (timeCurrent, CAN_TX_THREAD_PERIOD);
		chThdSleepUntilWindowed (timeCurrent, timeNext);
		timeCurrent = chVTGetSystemTimeX ();    

        // Transmit E-Meter Messages
        transmitMeasurementMessage(&CAND1, CAN_TX_THREAD_PERIOD);
        transmitStatusMessage(&CAND1, CAN_TX_THREAD_PERIOD);
	}
}

// Functions ------------------------------------------------------------------------------------------------------------------

bool canInterfaceInit (tprio_t priority)
{
	// CAN 1 driver initialization
	if (canStart (&CAND1, &CAN_DRIVER_CONFIG) != MSG_OK)
		return false;
	palClearLine (LINE_CAN1_STBY);

    // Initialize CAN Nodes

    emeterInit(&emeter, &EMETER_CONFIG);

    // Create the CAN 1 RX thread
	canThreadStart (can1RxThreadWa, sizeof (can1RxThreadWa), priority, &CAN1_CONFIG);

    // Create the CAN 1 TX thread
	chThdCreateStatic (&can1TxThreadWa, sizeof (can1TxThreadWa), LOWPRIO, can1TxThread, NULL);

}