// versus_machine_info.h -- what the engine finds out about the machine when it starts
#ifndef VERSUS_MACHINE_INFO_H
#define VERSUS_MACHINE_INFO_H

#include "unreal_types.h"

extern DWORD GPageSize;
extern DWORD GProcessorCount;
extern DWORD GPhysicalMemory;
extern TCHAR GWindowsName[];    // "No OS" until the version is known
extern TCHAR GProcessorName[];    // "No CPU"
extern TCHAR GVideoCardName[];    // "No Video"
extern TCHAR GBuildLabel[];    // "No Label"
extern UBOOL GHasCMov;



#endif
