/*
 * startup_condition.c
 *
 *  Created on: Dec 27, 2018
 *      Author: Martin Rickey
 */

#include "startup_condition.h"
#include "startup_reset_flags.h"
#include "logger.h"
#include "iwdg.h"
#include "acu_debug_led.h"

/* Capture early, even if the SD card and LEDs are not ready yet. */
StartupResetFlags captureStartupResetFlags(void)
{
    static StartupResetFlags savedFlags;
    static bool captured;

    if (!captured) {
        savedFlags.independentWatchdog = __HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET;
        savedFlags.windowWatchdog = __HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST) != RESET;
        savedFlags.software = __HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST) != RESET;
        savedFlags.lowPower = __HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST) != RESET;
        savedFlags.powerOn = __HAL_RCC_GET_FLAG(RCC_FLAG_PORRST) != RESET;
        savedFlags.brownOut = __HAL_RCC_GET_FLAG(RCC_FLAG_BORRST) != RESET;
        savedFlags.resetPin = __HAL_RCC_GET_FLAG(RCC_FLAG_PINRST) != RESET;

        /* All seven flags are saved. Clear the hardware flags for the next boot. */
        __HAL_RCC_CLEAR_RESET_FLAGS();
        captured = true;
    }

    return savedFlags;
}

/* Call once after sdInitialize() so the saved result can be logged. */
void checkStartupCondition(void)
{
    const StartupResetFlags flags = captureStartupResetFlags();
    bool reported = false;

    if (flags.independentWatchdog) {
        logMessage("IWDG reset", false);
        led_set_1_purple();
        reported = true;
    }
    if (flags.windowWatchdog) {
        logMessage("Window watchdog reset", false);
        reported = true;
    }
    if (flags.software) {
        logMessage("Software reset", false);
        reported = true;
    }
    if (flags.lowPower) {
        logMessage("Low power reset", false);
        reported = true;
    }

    /* A normal power-on can also set the brownout flag. */
    if (flags.powerOn) {
        logMessage("Power on reset", false);
        reported = true;
    } else if (flags.brownOut) {
        logMessage("Brown out reset", false);
        reported = true;
    }

    /* The pin flag can accompany a more specific cause. */
    if (!reported) {
        if (flags.resetPin) {
            logMessage("Pin reset", false);
        } else {
            logMessage("Unknown startup condition", false);
        }
    }
}