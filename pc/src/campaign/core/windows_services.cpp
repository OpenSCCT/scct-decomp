// windows_services.cpp -- what the engine asks of Windows: messages, clipboard, clock, processes and names
#include "app_text.h"
#include "platform_windows.h"

typedef DWORD (__stdcall *TimeFunction)();
extern "C" __declspec(dllimport) DWORD __stdcall timeGetTime();

extern DWORD GStartTime;            // 0x112d7160, name invented
extern DWORD GLastTime;             // 0x112d716c, name invented
extern TimeFunction GTimeFunction;  // 0x111c8d40, name invented

// appGetSystemErrorMessage: the text of an error of Windows, the last one for 0, without the end of the line.
// The name is that of the same function in Versus.
const TCHAR *appGetSystemErrorMessage(DWORD Error)
{
    static TCHAR Msg[1024];
    *Msg = 0;
    if (Error == 0)
        Error = GetLastError();
    if (!GUnicodeOS) {
        ANSICHAR AnsiMsg[1024];
        FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, 0, Error, 0x400, AnsiMsg, 1024, 0);
        appStrcpy(Msg, appFromAnsi(AnsiMsg));
    } else {
        FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM, 0, Error, 0x400, Msg, 1024, 0);
    }
    if (wcschr(Msg, '\r'))
        *wcschr(Msg, '\r') = 0;
    if (wcschr(Msg, '\n'))
        *wcschr(Msg, '\n') = 0;
    return Msg;
}

// appStrupperOS: turns a text into capitals as Windows sees them. The name is invented.
TCHAR *appStrupperOS(TCHAR *Text)
{
    if (!GUnicodeOS)
        appStrcpy(Text, appFromAnsi(CharUpperA((LPSTR)appToAnsi(Text))));
    else
        CharUpperW(Text);
    return Text;
}

// appClipboardCopy: puts a text on the clipboard. The name is that of the same function in Versus.
void appClipboardCopy(const TCHAR *Str)
{
    if (OpenClipboard(GetActiveWindow())) {
        EmptyClipboard();
        if (GUnicode && !GUnicodeOS) {
            INT Count = WideCharToMultiByte(CP_ACP, 0, Str, -1, 0, 0, 0, 0);
            ANSICHAR *Data = (ANSICHAR *)GlobalAlloc(GMEM_DDESHARE, Count + 1);
            WideCharToMultiByte(CP_ACP, 0, Str, -1, Data, Count, 0, 0);
            Data[Count] = 0;
            SetClipboardData(CF_TEXT, Data);
        } else {
            TCHAR *Data = (TCHAR *)GlobalAlloc(GMEM_DDESHARE, sizeof(TCHAR) * (appStrlen(Str) + 1));
            appStrcpy(Data, Str);
            SetClipboardData(GUnicode ? CF_UNICODETEXT : CF_TEXT, Data);
        }
        CloseClipboard();
    }
}

// appDebugMessagef: shows a text in a box. Its own title gives the name.
void appDebugMessagef(const TCHAR *Fmt, ...)
{
    TCHAR Text[4096] = L"";
    GET_VARARGS(Text, ARRAY_COUNT(Text), Fmt);
    MessageBoxW(0, Text, L"appDebugMessagef", MB_OK);
}

// appMsgf: shows a text in a box and returns whether the user agrees.
// The name is that of the same function in Versus.
UBOOL appMsgf(INT Type, const TCHAR *Fmt, ...)
{
    TCHAR Text[4096] = L"";
    GET_VARARGS(Text, ARRAY_COUNT(Text), Fmt);
    switch (Type) {
    case AppMsgType_YesNo:
        return MessageBoxW(0, Text, L"Message", MB_YESNO | MB_SETFOREGROUND) == IDYES;
    case AppMsgType_OkCancel:
        return MessageBoxW(0, Text, L"Message", MB_OKCANCEL | MB_SETFOREGROUND) == IDOK;
    default:
        MessageBoxW(0, Text, L"Message", MB_OK | MB_SETFOREGROUND);
        return 1;
    }
}

// appMsgfWithRetry: shows a text in a box with three answers and returns the number of the chosen one, from 1.
// The name is invented.
INT appMsgfWithRetry(INT Type, const TCHAR *Fmt, ...)
{
    TCHAR Text[4096] = L"";
    GET_VARARGS(Text, ARRAY_COUNT(Text), Fmt);
    INT Answer;
    switch (Type) {
    case 1:
        Answer = MessageBoxW(0, Text, L"Message", MB_YESNOCANCEL | MB_SETFOREGROUND);
        return Answer == IDYES ? 1 : Answer == IDNO ? 2 : 3;
    case 2:
        Answer = MessageBoxW(0, Text, L"Message", MB_ABORTRETRYIGNORE | MB_SETFOREGROUND);
        return Answer == IDABORT ? 1 : Answer == IDRETRY ? 2 : 3;
    default:
        MessageBoxW(0, Text, L"Message", MB_OK | MB_SETFOREGROUND);
        return 1;
    }
}

// appGetLastError: shows the last error of Windows in a box. The name is that of the same function in Versus.
void appGetLastError()
{
    TCHAR Text[4096] = L"";
    appSprintf(Text, L"GetLastError : %d\n\n%s", GetLastError(), appGetSystemErrorMessage());
    MessageBoxW(0, Text, L"System Error", MB_OK);
}

// appSeconds: the seconds since the clock was started. The name is that of the function that does this in Versus.
DOUBLE appSeconds()
{
    GStartTime = timeGetTime();
    DWORD Now = GTimeFunction();
    if (Now < GLastTime)
        GLastTime = 0;
    GSeconds += (Now - GLastTime) * 0.001;
    GLastTime = Now;
    return GSeconds;
}

// appTickSeconds: seconds by the coarser clock of Windows. The name is invented.
DOUBLE appTickSeconds()
{
    static INT LastTick;
    INT Tick = GetTickCount();
    INT Elapsed = Tick - LastTick;
    LastTick = Tick;
    GTickSeconds += Elapsed * 0.001;
    return GTickSeconds;
}

// appCreateProc: starts a program without a window of its own. The name is that of the same function in Versus.
void *appCreateProc(const TCHAR *URL, const TCHAR *Parms)
{
    TCHAR CommandLine[1024];
    appSprintf(CommandLine, L"%s %s", URL, Parms);

    PROCESS_INFORMATION ProcInfo;
    SECURITY_ATTRIBUTES Attr;
    Attr.nLength = sizeof(SECURITY_ATTRIBUTES);
    Attr.lpSecurityDescriptor = 0;
    Attr.bInheritHandle = 1;

    if (GUnicode && !GUnicodeOS) {
        STARTUPINFOA StartupInfo = { sizeof(STARTUPINFOA), 0, 0, 0, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
            CW_USEDEFAULT, 0, 0, 0, 0, SW_HIDE, 0, 0, 0, 0, 0 };
        if (!CreateProcessA(0, TCHAR_TO_ANSI(CommandLine), &Attr, &Attr, 1, 0x100 | DETACHED_PROCESS, 0, 0,
                            &StartupInfo, &ProcInfo))
            return 0;
    } else {
        STARTUPINFOW StartupInfo = { sizeof(STARTUPINFOW), 0, 0, 0, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
            CW_USEDEFAULT, 0, 0, 0, 0, SW_HIDE, 0, 0, 0, 0, 0 };
        if (!CreateProcessW(0, CommandLine, &Attr, &Attr, 1, 0x100 | DETACHED_PROCESS, 0, 0, &StartupInfo,
                            &ProcInfo))
            return 0;
    }
    return ProcInfo.hProcess;
}

// appGetProcReturnCode: whether a program has ended, and with which result.
// The name is that of the same function in Versus.
UBOOL appGetProcReturnCode(void *ProcHandle, INT *ReturnCode)
{
    return GetExitCodeProcess(ProcHandle, (LPDWORD)ReturnCode) && *(DWORD *)ReturnCode != STILL_ACTIVE;
}

// appBaseDir: the folder of the program, with the slash at its end.
// The name is that of the same function in Versus.
const TCHAR *appBaseDir()
{
    static TCHAR Result[256] = L"";
    if (!Result[0]) {
        if (GUnicode && !GUnicodeOS) {
            ANSICHAR AnsiResult[256];
            GetModuleFileNameA(hInstance, AnsiResult, ARRAY_COUNT(AnsiResult));
            MultiByteToWideChar(CP_ACP, 0, AnsiResult, -1, Result, ARRAY_COUNT(Result));
        } else {
            GetModuleFileNameW(hInstance, Result, ARRAY_COUNT(Result));
        }
        INT i;
        for (i = appStrlen(Result) - 1; i > 0; i--)
            if (Result[i - 1] == '\\' || Result[i - 1] == '/')
                break;
        Result[i] = 0;
    }
    return Result;
}

// appComputerName: the letters and digits of the computer's name. The name is that of the same function in Versus.
const TCHAR *appComputerName()
{
    static TCHAR Result[256] = L"";
    if (!Result[0]) {
        DWORD Size = ARRAY_COUNT(Result);
        if (GUnicode && !GUnicodeOS) {
            ANSICHAR AnsiResult[256];
            GetComputerNameA(AnsiResult, &Size);
            MultiByteToWideChar(CP_ACP, 0, AnsiResult, -1, Result, ARRAY_COUNT(Result));
        } else {
            GetComputerNameW(Result, &Size);
        }
        TCHAR *Src;
        TCHAR *Dest;
        for (Src = Result, Dest = Result; *Src; Src++)
            if (appIsAlnum(*Src))
                *Dest++ = *Src;
        *Dest = 0;
    }
    return Result;
}

// appUserName: the letters and digits of the user's name. The name is that of the same function in Versus.
const TCHAR *appUserName()
{
    static TCHAR Result[256] = L"";
    if (!Result[0]) {
        DWORD Size = ARRAY_COUNT(Result);
        if (GUnicode && !GUnicodeOS) {
            ANSICHAR AnsiResult[256];
            GetUserNameA(AnsiResult, &Size);
            MultiByteToWideChar(CP_ACP, 0, AnsiResult, -1, Result, ARRAY_COUNT(Result));
        } else {
            GetUserNameW(Result, &Size);
        }
        TCHAR *Src;
        TCHAR *Dest;
        for (Src = Result, Dest = Result; *Src; Src++)
            if (appIsAlnum(*Src))
                *Dest++ = *Src;
        *Dest = 0;
    }
    return Result;
}

// appGetWindowsVersion: finds out whether Windows takes wide characters. The name is invented.
void appGetWindowsVersion()
{
    DWORD PlatformId;
    if (GUnicode && !GUnicodeOS) {
        OSVERSIONINFOA Version;
        Version.dwOSVersionInfoSize = sizeof(Version);
        GetVersionExA(&Version);
        PlatformId = Version.dwPlatformId;
    } else {
        OSVERSIONINFOW Version;
        Version.dwOSVersionInfoSize = sizeof(Version);
        GetVersionExW(&Version);
        PlatformId = Version.dwPlatformId;
    }
    if (PlatformId == VER_PLATFORM_WIN32_NT)
        GUnicodeOS = 1;
}

// appConsoleControl: ends the program when its console is closed. The name is invented.
INT __stdcall appConsoleControl(DWORD Type)
{
    if (!GIsRequestingExit) {
        PostQuitMessage(0);
        GIsRequestingExit = 1;
    }
    return 1;
}

// appGetShortPath: a path in names of eight and three characters. The name is invented.
void appGetShortPath(const TCHAR *Path, TCHAR *Result, INT Count)
{
    GetShortPathNameW(Path, Result, Count);
}

// appGetLongPath: a path in full names. The name is invented.
void appGetLongPath(const TCHAR *Path, TCHAR *Result, INT Count)
{
    GetLongPathNameW(Path, Result, Count);
}

// appRunInConsole: starts a program with a console of its own. The name is invented.
void appRunInConsole(const TCHAR *CommandLine)
{
    STARTUPINFOW StartupInfo;
    PROCESS_INFORMATION ProcInfo;
    TCHAR Text[256];
    appMemzero(&StartupInfo, sizeof(StartupInfo));
    StartupInfo.cb = sizeof(StartupInfo);
    appStrncpy(Text, CommandLine, ARRAY_COUNT(Text));
    CreateProcessW(0, Text, 0, 0, 1, CREATE_NEW_CONSOLE, 0, 0, &StartupInfo, &ProcInfo);
}
