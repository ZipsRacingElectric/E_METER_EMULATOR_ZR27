// Includes -------------------------------------------------------------------------------------------------------------------

// Includes
#include "debug.h"
#include "peripherals.h"
#include "can.h"

// ChibiOS
#include "ch.h"
#include "hal.h"

// Interrupts -----------------------------------------------------------------------------------------------------------------

void hardFaultCallback (void)
{
	// Fault handler implementation
}

// Entrypoint -----------------------------------------------------------------------------------------------------------------

int main (void)
{
	// ChibiOS Initialization
	halInit ();
	chSysInit ();

	// Debug Initialization
	ioline_t ledLine = LINE_LED_HEARTBEAT;
	debugHeartbeatStart (&ledLine, LOWPRIO);
	debugSerialInit (&SD1, NULL);

	// Peripheral initialization
	if (!peripheralsInit ())
	{
		hardFaultCallback ();
		while (true);
	}

	// CAN initialization. Start this first as to invalidate all can nodes before any other threads attempt reading
	// any data.
	if (!canInterfaceInit (NORMALPRIO))
	{
		hardFaultCallback ();
		while (true);
	}

	// Do nothing.
	while (true)
		chThdSleepMilliseconds (500);
}