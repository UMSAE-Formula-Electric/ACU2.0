#ifndef STARTUP_RESET_FLAGS_H
#define STARTUP_RESET_FLAGS_H

#include <stdbool.h>

typedef struct {
    bool independentWatchdog;
    bool windowWatchdog;
    bool software;
    bool lowPower;
    bool powerOn;
    bool brownOut;
    bool resetPin;
} StartupResetFlags;

/* Call first during boot, before any code clears the RCC reset flags.
 * Later calls return a copy of the flags saved for this boot. */
StartupResetFlags captureStartupResetFlags(void);

#endif
