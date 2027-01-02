// launch_url.cpp -- opening an address with the program that Windows has for it
#include "ansi_inline.h"
#include "app_text.h"
#include "containers.h"
#include "windows_types.h"

extern "C" __declspec(dllimport) HINSTANCE __stdcall ShellExecuteW(HWND Window, const TCHAR *Verb, const TCHAR *File,
                                                                   const TCHAR *Parameters, const TCHAR *Folder, INT Show);
extern "C" __declspec(dllimport) HINSTANCE __stdcall ShellExecuteA(HWND Window, const ANSICHAR *Verb, const ANSICHAR *File,
                                                                   const ANSICHAR *Parameters, const ANSICHAR *Folder,
                                                                   INT Show);
#define SW_SHOWNORMAL 1
#define SHELL_ERROR_LIMIT 32            // the results up to this one are errors

// appLaunchURL (0x3d2680): opens a page or a file. The name is that of Versus.
void appLaunchURL(const TCHAR *URL, const TCHAR *Parms, FString *Error)
{
    INT Code = (INT)TCHAR_CALL_OS(
        ShellExecuteW(0, L"open", URL, Parms ? Parms : L"", L"", SW_SHOWNORMAL),
        ShellExecuteA(0, "open", TCHAR_TO_ANSI(URL), Parms ? TCHAR_TO_ANSI(Parms) : "", "", SW_SHOWNORMAL));
    if (Error)
        *Error = Code <= SHELL_ERROR_LIMIT ? LocalizeError(L"UrlFailed", L"Core", 0) : L"";
}
