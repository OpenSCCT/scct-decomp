// versus_wide_string_code_page.cpp -- the code page the wide strings are converted with
//
// Names are ours, except those of the Windows calls.
#include "versus_wide_string.h"

struct OSVERSIONINFOW {
    UINT dwOSVersionInfoSize;
    UINT dwMajorVersion;
    UINT dwMinorVersion;
    UINT dwBuildNumber;
    UINT dwPlatformId;
    TCHAR szCSDVersion[128];
};

#define VER_PLATFORM_WIN32_NT 2
#define CP_THREAD_ACP 3
#define LOCALE_IDEFAULTANSICODEPAGE 0x1004

extern "C" {
__declspec(dllimport) int __stdcall GetVersionExW(OSVERSIONINFOW *Info);
__declspec(dllimport) long __stdcall InterlockedExchange(long *Target, long Value);
__declspec(dllimport) UINT __stdcall GetThreadLocale();
__declspec(dllimport) int __stdcall GetLocaleInfoA(UINT Locale, UINT Type, ANSICHAR *Data,
                                                   int Size);
__declspec(dllimport) UINT __stdcall GetACP();
}

// GetLocaleCodePage: the code page of the thread's locale, for the Windows versions that have no
// name for it.
UINT __stdcall GetLocaleCodePage()
{
    ANSICHAR Text[7];
    UINT CodePage = 0;
    UINT Locale = GetThreadLocale();
    if (GetLocaleInfoA(Locale, LOCALE_IDEFAULTANSICODEPAGE, Text, 7)) {
        for (const ANSICHAR *Char = Text; *Char; Char++)
            CodePage = CodePage * 10 + (*Char - '0');
    }
    if (CodePage == 0)
        CodePage = GetACP();
    return CodePage;
}

// GetThreadCodePage: Windows 2000 and later name it.
UINT __stdcall GetThreadCodePage()
{
    return CP_THREAD_ACP;
}

UINT __stdcall ChooseCodePage();
UINT(__stdcall *GGetCodePage)() = ChooseCodePage;

// ChooseCodePage: the first call puts the right one of the two in the pointer.
UINT __stdcall ChooseCodePage()
{
    OSVERSIONINFOW Info;
    Info.dwOSVersionInfoSize = sizeof(Info);
    GetVersionExW(&Info);
    UINT(__stdcall *Function)();
    if (Info.dwPlatformId == VER_PLATFORM_WIN32_NT && Info.dwMajorVersion >= 5)
        Function = GetThreadCodePage;
    else
        Function = GetLocaleCodePage;
    InterlockedExchange((long *)&GGetCodePage, (long)Function);
    return GGetCodePage();
}
