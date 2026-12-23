// versus_core_globals.h -- what the running program is doing, in variables that every module reads
#ifndef VERSUS_CORE_GLOBALS_H
#define VERSUS_CORE_GLOBALS_H

#include "versus_build.h"
#include "unreal_types.h"

extern UBOOL GIsClient;
extern UBOOL GIsServer;
extern UBOOL GIsStarted;
extern UBOOL GIsRunning;
extern UBOOL GIsSlowTask;
extern UBOOL GIsBenchmarking;
extern UBOOL GIsCriticalError;
extern UBOOL GIsRequestingExit;

extern UBOOL GIsScriptable;          // no script function is found or run while this is 0
extern UBOOL GIsLoadingGameMap;     // 0 only while the entry map loads; the name is invented
extern UBOOL GIsStrict;             // STRICT on the command line
extern UBOOL GIsMMX;
extern UBOOL GIsSSE;
extern DWORD GUglyHackFlags;

extern TCHAR GCmdLine[];

#endif // VERSUS_CORE_GLOBALS_H
