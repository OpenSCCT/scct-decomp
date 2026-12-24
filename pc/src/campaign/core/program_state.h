// program_state.h -- flags of the running program. The names are those of the same variables in Versus.
#ifndef CAMPAIGN_CORE_PROGRAM_STATE_H
#define CAMPAIGN_CORE_PROGRAM_STATE_H

#include "app_strings.h"

extern UBOOL GIsCriticalError;          // 0x112327a8: the program ends because of an error
extern UBOOL GIsStarted;                // 0x112327ac: the settings can be read
extern TCHAR GErrorHist[4096];          // 0x11230580: the functions that an error has passed

#endif // CAMPAIGN_CORE_PROGRAM_STATE_H
