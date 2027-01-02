// machine_info.h -- what the program has found out about the machine. The names are those of Versus.
#ifndef CAMPAIGN_CORE_MACHINE_INFO_H
#define CAMPAIGN_CORE_MACHINE_INFO_H

#include "../../unreal_types.h"

extern DOUBLE GSecondsPerCycle;             // 0x111c8b30, how long the processor counter needs for one step
extern DWORD GPhysicalMemory;               // 0x111c8b48, in bytes
extern UBOOL GIsMMX;                        // 0x112327fc
extern UBOOL GIsSSE;                        // 0x11232800

#endif // CAMPAIGN_CORE_MACHINE_INFO_H
