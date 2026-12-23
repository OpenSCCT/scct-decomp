// machine_info.h -- what the engine finds out about the machine when it starts
#ifndef VERSUS_LAUNCH_MACHINE_INFO_H
#define VERSUS_LAUNCH_MACHINE_INFO_H

#include "../../unreal_types.h"

enum EWindowsVersion {
    WINVER_95 = 0,
    WINVER_98 = 1,
    WINVER_2000 = 3,
    WINVER_XP = 4,
    WINVER_NT = 5,
    WINVER_Unknown = 0xff
};

extern EWindowsVersion GWindowsVersion;
extern DWORD GPageSize;
extern DWORD GProcessorCount;
extern DWORD GPhysicalMemory;
extern TCHAR GWindowsName[];    // "No OS" until the version is known
extern TCHAR GProcessorName[];    // "No CPU"
extern TCHAR GVideoCardName[];    // "No Video"
extern TCHAR GBuildLabel[];    // "No Label"
extern UBOOL GHasCMov;

#endif
