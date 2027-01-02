// platform_windows.h -- what the engine asks of Windows
#ifndef CAMPAIGN_CORE_PLATFORM_WINDOWS_H
#define CAMPAIGN_CORE_PLATFORM_WINDOWS_H

#include <string.h>
#include "app_memory.h"
#include "app_strings.h"
#include "windows_api.h"

class FString;

extern UBOOL GUnicode;          // 0x111c8b60: the program is built for wide characters
extern UBOOL GUnicodeOS;        // 0x112327f8: Windows takes them too
extern HINSTANCE hInstance;     // 0x111f2d00
extern UBOOL GIsRequestingExit; // 0x112327bc
extern DOUBLE GSeconds;         // 0x112d7978, name invented
extern DOUBLE GTickSeconds;     // 0x112d7980, name invented

INT winGetSizeANSI(const TCHAR *Str);                                   // 0x3d0d50
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Src, INT Count);       // 0x3d0d10

// A text for the functions of Windows that end in A, on the stack of the calling function.
#define TCHAR_TO_ANSI(Str) winToANSI((ANSICHAR *)appAlloca(winGetSizeANSI(Str)), Str, winGetSizeANSI(Str))
#define TCHAR_CALL_OS(FuncW, FuncA) ((GUnicode && !GUnicodeOS) ? (FuncA) : (FuncW))

// The kinds of message that appMsgf shows. The numbers are those of the calls.
enum EAppMsgType { AppMsgType_OK, AppMsgType_YesNo, AppMsgType_OkCancel };

const TCHAR *appGetSystemErrorMessage(DWORD Error = 0);                 // 0x3d0e10
TCHAR *appStrupperOS(TCHAR *Text);                                      // 0x3d0f00, name invented
void appClipboardCopy(const TCHAR *Str);                                // 0x3d15d0
void appDebugMessagef(const TCHAR *Fmt, ...);                           // 0x3d16d0
UBOOL appMsgf(INT Type, const TCHAR *Fmt, ...);                         // 0x3d1740
INT appMsgfWithRetry(INT Type, const TCHAR *Fmt, ...);                   // 0x3d1820, name invented
void appGetLastError();                                                 // 0x3d1900
DOUBLE appSeconds();                                                    // 0x3d19c0
DOUBLE appTickSeconds();                                                // 0x3d1ab0, name invented
void appSleep(FLOAT Seconds);                                           // 0x3d1a20
void appLaunchURL(const TCHAR *URL, const TCHAR *Parms = L"", FString *Error = 0);     // 0x3d2680
void *appCreateProc(const TCHAR *URL, const TCHAR *Parms);              // 0x3d1ae0
UBOOL appGetProcReturnCode(void *ProcHandle, INT *ReturnCode);          // 0x3d1c90
const TCHAR *appBaseDir();                                              // 0x3d1f90
const TCHAR *appComputerName();                                         // 0x3d2060
const TCHAR *appUserName();                                             // 0x3d2140
void appGetWindowsVersion();                                            // 0x3d2280, name invented
void appGetShortPath(const TCHAR *Path, TCHAR *Result, INT Count);      // 0x3d23b0, name invented
void appGetLongPath(const TCHAR *Path, TCHAR *Result, INT Count);       // 0x3d23d0, name invented
void appRunInConsole(const TCHAR *CommandLine);                         // 0x3d23f0, name invented

#endif // CAMPAIGN_CORE_PLATFORM_WINDOWS_H
