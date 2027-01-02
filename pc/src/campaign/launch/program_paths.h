// program_paths.h -- where Windows and the program lie. All names are invented.
#ifndef CAMPAIGN_LAUNCH_PROGRAM_PATHS_H
#define CAMPAIGN_LAUNCH_PROGRAM_PATHS_H

#include "../../unreal_types.h"

extern TCHAR GSystemFolder[256];            // 0x111f2d20
extern TCHAR GWindowsFolder[256];           // 0x111f2f20
extern TCHAR GProgramFile[256];             // 0x111f3120

void InitProgramPaths();                    // 0x11c0

#endif // CAMPAIGN_LAUNCH_PROGRAM_PATHS_H
