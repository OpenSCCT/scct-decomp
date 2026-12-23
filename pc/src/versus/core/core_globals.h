// core_globals.h -- what the running program is doing, in variables that every module reads
#ifndef VERSUS_CORE_CORE_GLOBALS_H
#define VERSUS_CORE_CORE_GLOBALS_H

#include "../build.h"
#include "../../unreal_types.h"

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

class FCriticalLock;
class FCustomHeap;
struct FLetterText;
extern INT GUnknown_10c8bbf4;
extern DWORD GUnknown_96910;
extern const DWORD GAbsMask[4];
extern const short ClassPrimeTable[];
extern const FLetterText UpperLetterText;    // "X"
extern const FLetterText LowerLetterText;    // "x"
extern FCriticalLock *GResolveLock;
extern FCustomHeap *GCustomHeap;
extern INT GLastCapture;
extern INT GLastRead;
extern TCHAR GStaticStrings[256][1024];
extern DWORD GStaticStringIndex;
extern UBOOL GLazyLoadEnabled;
extern DWORD GLazyLoadFlags;
extern int GUnnamedValue_59a0;

#endif // VERSUS_CORE_GLOBALS_H
