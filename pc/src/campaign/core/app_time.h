// app_time.h -- the time of day as text
#ifndef CAMPAIGN_CORE_APP_TIME_H
#define CAMPAIGN_CORE_APP_TIME_H

#include "../../unreal_types.h"

const TCHAR *appTimestamp();                // the date and time of the moment

DOUBLE appPreciseSeconds();                 // 0x3d2630, from the high resolution counter; the name is invented

// Where the program takes its time in milliseconds from, and back to the clock of Windows. The names are invented.
typedef DWORD (*TickSource)();
void appSetTickSource(TickSource Source);   // 0x3d1990
void appRestoreTickSource();                // 0x3d19a0

#endif // CAMPAIGN_CORE_APP_TIME_H
