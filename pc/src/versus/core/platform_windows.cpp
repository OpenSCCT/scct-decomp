// platform_windows.cpp -- what the core asks of Windows: clipboard, processes, messages, clock and
// memory

#include "../build.h"
#include "../lib/unicows/thunks.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_free.h"
#include "array_construct.h"
#include "timing.h"
#include "windows_system_types.h"
#include "app_memzero.h"
#include "windows_file_manager.h"
#include "../window/message_box.h"
#include "../lib/crt/kept_text.h"
#include "app_instance.h"
#include "../launch/machine_info.h"
#include "core_globals.h"
#include "../math/fast_math_tables.h"

extern "C" __declspec(dllimport) INT __stdcall QueryPerformanceCounter(LARGE_INTEGER *Count);

#pragma warning(disable : 4035)

// appCycles: the low word of the clock.
DWORD appCycles()
{
    if (GTimestamp) {
        LARGE_INTEGER Cycles;
        QueryPerformanceCounter(&Cycles);
        return Cycles.LowPart;
    }
    __asm rdtsc
}

// appSeconds: the clock in seconds. The rdtsc branch adds a constant so that a caller which keeps
// the result in a FLOAT shows its lack of precision at once.
DOUBLE appSeconds()
{
    if (GTimestamp) {
        __int64 Cycles;
        QueryPerformanceCounter((LARGE_INTEGER *)&Cycles);
        return Cycles * GSecondsPerCycle;
    }
    DWORD LowWord, HighWord;
    __asm {
        rdtsc
        mov LowWord, eax
        mov HighWord, edx
    }
    return ((DOUBLE)LowWord + (DOUBLE)HighWord * 4294967296.0) * GSecondsPerCycle + 16777216.0;
}

// appMemzero: clears Count bytes, whole words first. The original is an inline assembly helper.
void appMemzeroCall(void *Dest, INT Count)
{
    appMemzero(Dest, Count);
}

struct WIN32_FILE_ATTRIBUTE_DATA {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
};
extern "C" __declspec(dllimport) INT __stdcall GetFileAttributesExW(const TCHAR *Filename,
    INT InfoLevel, void *Information);

// FFileManagerWindows slot 8: the last write time, zero for a file that is not there
unsigned __int64 FFileManagerWindows::GetFileTime(const TCHAR *Filename)
{
    WIN32_FILE_ATTRIBUTE_DATA Data;
    if (GetFileAttributesExW(Filename, 0, &Data))
        return *(unsigned __int64 *)&Data.ftLastWriteTime;
    return 0;
}

// FThrowingOutput
class FThrowingOutput {
public:
    virtual void ThrowText(const TCHAR *Text);
};

// guess: throws the text it is given
void FThrowingOutput::ThrowText(const TCHAR *Text)
{
    throw Text;
}

extern "C" __declspec(dllimport) DWORD __stdcall GetLastError(void);
extern "C" __declspec(dllimport) TCHAR *wcschr(const TCHAR *, TCHAR);

// Was a function-local static: static TCHAR Msg[1024].
extern TCHAR appGetSystemErrorMessage_Msg[1024];

inline TCHAR *appStrchr(const TCHAR *S, INT C) { return wcschr(S, (TCHAR)C); }

const TCHAR *appGetSystemErrorMessage(INT Error)
{
    TCHAR *Msg = appGetSystemErrorMessage_Msg;
    *Msg = 0;
    if (Error == 0)
        Error = GetLastError();
    slot_FormatMessageW(0x1000 /*FORMAT_MESSAGE_FROM_SYSTEM*/, 0, Error, 0x400 /*MAKELANGID(LANG_NEUTRAL,SUBLANG_DEFAULT)*/, Msg, 1024, 0);
    if (appStrchr(Msg, '\r'))
        *appStrchr(Msg, '\r') = 0;
    if (appStrchr(Msg, '\n'))
        *appStrchr(Msg, '\n') = 0;
    return Msg;
}

// Core Windows platform helpers (UnVcWin32.cpp in UE2). appClipboardCopy, appClipboardPaste,
// appLaunchURL, appCreateProc.

typedef void *HGLOBAL;

extern "C" __declspec(dllimport) HWND __stdcall GetActiveWindow();
extern "C" __declspec(dllimport) int __stdcall OpenClipboard(HWND);
extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) HANDLE __stdcall SetClipboardData(unsigned int, HANDLE);
extern "C" __declspec(dllimport) HANDLE __stdcall GetClipboardData(unsigned int);
extern "C" __declspec(dllimport) HGLOBAL __stdcall GlobalAlloc(unsigned int, DWORD);
extern "C" __declspec(dllimport) size_t __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

inline INT appStrlen(const TCHAR *S) { return (INT)wcslen(S); }
inline TCHAR *appStrcpy(TCHAR *D, const TCHAR *S) { return wcscpy(D, S); }
inline TCHAR FromAnsi(ANSICHAR In) { return (BYTE)In; }

FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

#define GMEM_DDESHARE  0x2000
#define CF_TEXT        1
#define CF_UNICODETEXT 13

__declspec(noinline) void appClipboardCopy(const TCHAR *Str)
{
    if (OpenClipboard(GetActiveWindow())) {
        EmptyClipboard();
        HGLOBAL GlobalMem = GlobalAlloc(GMEM_DDESHARE, sizeof(TCHAR) * (appStrlen(Str) + 1));
        appStrcpy((TCHAR *)GlobalMem, Str);
        SetClipboardData(CF_UNICODETEXT, GlobalMem);
        CloseClipboard();
    }
}

__declspec(noinline) FString appClipboardPaste()
{
    FString Result;
    if (OpenClipboard(GetActiveWindow())) {
        HGLOBAL GlobalMem = GetClipboardData(CF_UNICODETEXT);
        if (GlobalMem) {
            Result = (TCHAR *)GlobalMem;
        } else {
            GlobalMem = GetClipboardData(CF_TEXT);
            if (GlobalMem) {
                ANSICHAR *ACh = (ANSICHAR *)GlobalMem;
                INT i;
                for (i = 0; ACh[i]; i++)
                    ;
                TArray<TCHAR> Ch(i + 1);
                for (i = 0; i < Ch.Num(); i++)
                    Ch(i) = FromAnsi(ACh[i]);
                Result = &Ch(0);
            } else {
                Result = L"";
            }
        }
        CloseClipboard();
    } else {
        Result = L"";
    }
    return Result;
}

// Versus is Unicode-only; the ANSI half of TCHAR_CALL_OS is dead code but its appAlloca still
// forces the frame-pointer epilogue.
#define GUnicodeOS 1
extern "C" void *__cdecl _alloca(unsigned int);
INT winGetSizeANSI(const TCHAR *Str);
ANSICHAR *winToANSI(ANSICHAR *ACh, const TCHAR *InUCh, INT Count);
#define TCHAR_TO_ANSI(str) winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))

// Dispatch slot for the wide entry point.
extern "C" __declspec(dllimport) HINSTANCE __stdcall ShellExecuteA(HWND, const ANSICHAR *, const ANSICHAR *, const ANSICHAR *, const ANSICHAR *, INT);

__declspec(noinline) void appLaunchURL(const TCHAR *URL, const TCHAR *Parms, FString *Error)
{
    INT Code = (INT)TCHAR_CALL_OS(
        slot_ShellExecuteW(0, L"open", URL, Parms ? Parms : L"", L"", 1),
        ShellExecuteA(0, "open", TCHAR_TO_ANSI(URL), Parms ? TCHAR_TO_ANSI(Parms) : "", "", 1));
    if (Error)
        *Error = Code <= 32 ? L"Failed launching URL" : L"";
}

extern "C" __declspec(dllimport) int __stdcall CreateProcessA(const ANSICHAR *, ANSICHAR *, SECURITY_ATTRIBUTES *, SECURITY_ATTRIBUTES *, UBOOL, DWORD,
                                                          void *, const ANSICHAR *, void *, PROCESS_INFORMATION *);
INT appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);

__declspec(noinline) void *appCreateProc(const TCHAR *URL, const TCHAR *Parms)
{
    TCHAR CommandLine[1024];
    appSprintf(CommandLine, L"%s %s", URL, Parms);
    PROCESS_INFORMATION ProcInfo;
    SECURITY_ATTRIBUTES Attr;
    Attr.nLength = sizeof(SECURITY_ATTRIBUTES);
    Attr.lpSecurityDescriptor = 0;
    Attr.bInheritHandle = 1;
    STARTUPINFOW StartupInfo = { sizeof(STARTUPINFOW), 0, 0, 0,
        0x80000000, 0x80000000, 0x80000000, 0x80000000,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    if (!TCHAR_CALL_OS(
            slot_CreateProcessW(0, CommandLine, &Attr, &Attr, 1, 0x108, 0, 0, &StartupInfo, &ProcInfo),
            CreateProcessA(0, TCHAR_TO_ANSI(CommandLine), &Attr, &Attr, 1, 0x108, 0, 0, &StartupInfo, &ProcInfo)))
        return 0;
    return ProcInfo.hProcess;
}

// Core Windows platform helpers (UnVcWin32.cpp in UE2). appMsgf and appSystemTime.

typedef unsigned short WORD;

extern "C" __declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME* lpSystemTime);
extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR* Dest, unsigned int Count, const TCHAR* Fmt, va_list Args);

#define MB_OK       0x00000000L
#define MB_OKCANCEL 0x00000001L
#define MB_YESNO    0x00000004L
#define IDOK        1
#define IDYES       6

// TEXT("") was not folded: retail reads the empty literal's first character.
// Retail keeps one "Message" caption literal per call site.

UBOOL appMsgf( INT Type, const TCHAR* Fmt, ... )
{
    TCHAR TempStr[4096] = { appMsgf_Empty[0] };
    va_list ArgPtr = (va_list)&Fmt + sizeof(Fmt);
    _vsnwprintf( TempStr, 4096, Fmt, ArgPtr );
    switch( Type )
    {
        case 1:
            return pMessageBox( 0, TempStr, appMsgf_MessageYesNo, MB_YESNO ) == IDYES;
        case 2:
            return pMessageBox( 0, TempStr, appMsgf_MessageOkCancel, MB_OKCANCEL ) == IDOK;
        default:
            pMessageBox( 0, TempStr, appMsgf_MessageOk, MB_OK );
    }
    return 1;
}

void appSystemTime( INT& Year, INT& Month, INT& DayOfWeek, INT& Day, INT& Hour, INT& Min, INT& Sec, INT& MSec )
{
    SYSTEMTIME st;
    GetLocalTime( &st );
    Year      = st.wYear;
    Month     = st.wMonth;
    DayOfWeek = st.wDayOfWeek;
    Day       = st.wDay;
    Hour      = st.wHour;
    Min       = st.wMinute;
    Sec       = st.wSecond;
    MSec      = st.wMilliseconds;
}

// FFileManagerWindows-style GetFileAgeDays (UE2 FileManagerWindows.h).

typedef long time_t;

struct _stat
{
    unsigned int   st_dev;
    unsigned short st_ino;
    unsigned short st_mode;
    short          st_nlink;
    short          st_uid;
    short          st_gid;
    unsigned int   st_rdev;
    long           st_size;
    time_t         st_atime;
    time_t         st_mtime;
    time_t         st_ctime;
};

extern "C" {
__declspec(dllimport) int __cdecl _wstat(const TCHAR *Path, struct _stat *Buffer);
__declspec(dllimport) int __cdecl _stat(const ANSICHAR *Path, struct _stat *Buffer);
__declspec(dllimport) time_t __cdecl time(time_t *Timer);
__declspec(dllimport) double __cdecl difftime(time_t Time1, time_t Time0);
}

INT GetFileAgeDays(const TCHAR *Filename)
{
    struct _stat FileInfo;
    if (TCHAR_CALL_OS(_wstat(Filename, &FileInfo), _stat(TCHAR_TO_ANSI(Filename), &FileInfo)) == 0)
    {
        time_t FileTime = FileInfo.st_mtime;
        time_t CurrentTime;
        time(&CurrentTime);
        return (INT)(difftime(CurrentTime, FileTime) / (60.0 * 60.0 * 24.0));
    }
    return 0;
}

extern "C" __declspec(dllimport) DWORD __stdcall GetModuleFileNameW(void *Module, TCHAR *Filename,
                                                                    DWORD Size);

// appBaseDir: the folder the program was started from, with its trailing separator.
const TCHAR *appBaseDir()
{
    static TCHAR Result[256] = L"";
    if (!Result[0]) {
        GetModuleFileNameW(hInstance, Result, 256);
        INT i;
        for (i = appStrlen(Result) - 1; i > 0; i--)
            if (Result[i - 1] == L"\\"[0] || Result[i - 1] == '/')
                break;
        Result[i] = 0;
    }
    return Result;
}

// appPackage: the package's file name, without folder and extension.
const TCHAR *appPackage()
{
    static TCHAR Result[256] = L"";
    if (!Result[0]) {
        TCHAR Tmp[256], *End = Tmp;
        appStrcpy(Tmp, L"SplinterCell2");
        while (appStrchr(End, L"\\"[0]))
            End = appStrchr(End, L"\\"[0]) + 1;
        while (appStrchr(End, '/'))
            End = appStrchr(End, '/') + 1;
        if (appStrchr(End, '.'))
            *appStrchr(End, '.') = 0;
        appStrcpy(Result, End);
    }
    return Result;
}

extern "C" {
__declspec(dllimport) TCHAR *__cdecl _wstrdate(TCHAR *Dest);
__declspec(dllimport) TCHAR *__cdecl _wstrtime(TCHAR *Dest);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) int __cdecl rand();
}
#define RAND_MAX 0x7fff

extern "C" __declspec(dllimport) INT __stdcall GetComputerNameW(TCHAR *Buffer, DWORD *Size);

// appTimestamp: the date and the time in a buffer of its own.
const TCHAR *appTimestamp()
{
    static TCHAR Result[1024];
    *Result = 0;
    _wstrdate(Result);
    wcscat(Result, L" ");
    _wstrtime(Result + wcslen(Result));
    return Result;
}

// appFrand: a random number from 0 to 1.
FLOAT appFrand()
{
    return rand() * (1.0f / (RAND_MAX + 1));
}

// appComputerName: the computer's name, reduced to its letters and digits.
const TCHAR *appComputerName()
{
    static TCHAR Result[256] = L"";
    if (!Result[0]) {
        DWORD Size = 256;
        GetComputerNameW(Result, &Size);
        TCHAR *c, *d;
        for (c = Result, d = Result; *c != 0; c++)
            if ((*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9'))
                *d++ = *c;
        *d++ = 0;
    }
    return Result;
}

enum { VER_PLATFORM_WIN32_WINDOWS = 1, VER_PLATFORM_WIN32_NT = 2 };

extern "C" __declspec(dllimport) INT __stdcall GetVersionExW(OSVERSIONINFOW *VersionInformation);

// Writes the name of the Windows version. The function's name is invented.
void appGetWindowsVersion()
{
    OSVERSIONINFOW Info;
    Info.dwOSVersionInfoSize = sizeof(Info);
    GetVersionExW(&Info);
    if (Info.dwPlatformId == VER_PLATFORM_WIN32_NT) {
        if (Info.dwMajorVersion == 5) {
            if (Info.dwMinorVersion == 0) {
                appSprintf(GWindowsName, L"Windows 2000 %u.%u (Build: %u)", Info.dwMajorVersion,
                           Info.dwMinorVersion, Info.dwBuildNumber);
                GWindowsVersion = WINVER_2000;
            } else {
                appSprintf(GWindowsName, L"Windows XP %u.%u (Build: %u)", Info.dwMajorVersion,
                    Info.dwMinorVersion,
                           Info.dwBuildNumber);
                GWindowsVersion = WINVER_XP;
            }
        } else {
            appSprintf(GWindowsName, L"Windows NT %u.%u (Build: %u)", Info.dwMajorVersion,
                Info.dwMinorVersion,
                       Info.dwBuildNumber);
            GWindowsVersion = WINVER_NT;
        }
    } else if (Info.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS &&
               (Info.dwMajorVersion > 4 || Info.dwMinorVersion >= 10)) {
        appSprintf(GWindowsName, L"Windows 98 %u.%u (Build: %u)", Info.dwMajorVersion,
            Info.dwMinorVersion,
                   Info.dwBuildNumber);
        GWindowsVersion = WINVER_98;
    } else if (Info.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) {
        appSprintf(GWindowsName, L"Windows 95 %u.%u (Build: %u)", Info.dwMajorVersion,
            Info.dwMinorVersion,
                   Info.dwBuildNumber);
        GWindowsVersion = WINVER_95;
    } else {
        appSprintf(GWindowsName, L"Windows %u.%u (Build: %u)", Info.dwMajorVersion,
            Info.dwMinorVersion,
                   Info.dwBuildNumber);
        GWindowsVersion = WINVER_Unknown;
    }
}

extern "C" {
__declspec(dllimport) int __cdecl tolower(int Character);
__declspec(dllimport) int __cdecl toupper(int Character);
__declspec(dllimport) char *__cdecl strstr(const char *Text, const char *Find);
__declspec(dllimport) int __cdecl _strnicmp(const char *Text1, const char *Text2, unsigned int Count);
unsigned int __cdecl strlen(const char *Text);
}
#pragma intrinsic(strlen)

// A one-letter text. The original most likely initialised two character arrays from "x" and "X"
// with unpooled strings; the named texts stand for those literals.
struct FLetterText
{
    ANSICHAR Text[2];
};

// appStrfindAnsi: the first place Find occurs in Str, whatever the case of either.
__declspec(noinline) ANSICHAR *appStrfindAnsi(ANSICHAR *Str, const ANSICHAR *Find)
{
    FLetterText Lower = LowerLetterText;
    FLetterText Upper = UpperLetterText;
    ANSICHAR *Found = 0;
    if (!Str || !Find || !*Find)
        return Str;
    INT Length = strlen(Find);
    Lower.Text[0] = tolower(*Find);
    ANSICHAR *Current = Str;
    do {
        Current = strstr(Current, Lower.Text);
        if (!Current)
            break;
        if (_strnicmp(Current, Find, Length) == 0)
            Found = Current;
        Current++;
    } while (!Found);
    Upper.Text[0] = toupper(*Find);
    if (Lower.Text[0] != Upper.Text[0]) {
        Current = strstr(Str, Upper.Text);
        while (Current) {
            if (_strnicmp(Current, Find, Length) == 0) {
                if (Found && Current >= Found)
                    return Found;
                return Current;
            }
            Current++;
            Current = strstr(Current, Upper.Text);
        }
    }
    return Found;
}

// Number of bits needed to hold values below N (ceil(log2 N)), via a 256-entry log table.

BYTE __fastcall CeilLog2_12050(DWORD Unused, DWORD N)
{
    N--;
    if (N == (DWORD)-1)
        return 0;
    if (N <= 0x10000)
    {
        BYTE Shift = (N > 0x100) ? 8 : 0;
        return GCeilLogTable[N >> Shift] + Shift;
    }
    BYTE Shift = (N > 0x1000000) ? 24 : 16;
    return GCeilLogTable[N >> Shift] + Shift;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
const TCHAR *Driver_d4d0(INT Error)
{
    Escape(&appGetSystemErrorMessage_Msg);
    Escape(&slot_FormatMessageW);
    return appGetSystemErrorMessage(Error);
}

void Driver_dc40(const TCHAR *A, const TCHAR *B, const TCHAR *C) { appClipboardCopy(A); appClipboardCopy(B); appClipboardCopy(C); }
void Driver_dc90(FString *A, FString *B, FString *C)
{
    Escape(&GMalloc);
    { FString S = appClipboardPaste(); *A = (TCHAR *)S.Data; }
    { FString S = appClipboardPaste(); *B = (TCHAR *)S.Data; }
    { FString S = appClipboardPaste(); *C = (TCHAR *)S.Data; }
}
void Driver_df20(const TCHAR *U, const TCHAR *P, FString *E, FString *F)
{
    Escape(&GMalloc);
    appLaunchURL(U, P, E);
    appLaunchURL(P, U, F);
    appLaunchURL(U, 0, 0);
}
void *Driver_df70(const TCHAR *U, const TCHAR *P)
{
    void *a = appCreateProc(U, P);
    void *b = appCreateProc(P, U);
    void *c = appCreateProc(U, U);
    return (void *)((DWORD)a + (DWORD)b + (DWORD)c);
}

INT Driver_e020(const TCHAR *A, const TCHAR *B) { return GetFileAgeDays(A) + GetFileAgeDays(B); }

void Driver_f570(ANSICHAR **Text)
{
    Text[1] = appStrfindAnsi(Text[0], Text[2]);
    Text[3] = appStrfindAnsi(Text[1], Text[4]);
}
