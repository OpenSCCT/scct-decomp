// app_exit.h -- how the program is told to end
#ifndef CAMPAIGN_CORE_APP_EXIT_H
#define CAMPAIGN_CORE_APP_EXIT_H

#include "../../unreal_types.h"

// Asks the main loop to end, or ends the program at once. The name is that of Versus.
void appRequestExit(UBOOL Force);           // 0x3d0df0

const TCHAR *appCmdLine();                      // 0x3ccbd0, what the program was started with

UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);     // 0x3cbae0, whether a word stands in the text

#endif // CAMPAIGN_CORE_APP_EXIT_H
