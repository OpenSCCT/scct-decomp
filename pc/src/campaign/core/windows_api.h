// windows_api.h -- the functions of Windows that the platform code of the core calls, named by the import table
#ifndef CAMPAIGN_CORE_WINDOWS_API_H
#define CAMPAIGN_CORE_WINDOWS_API_H

#include "../lib/win32/kernel32.h"
#include "../lib/win32/user32.h"
#include "windows_types.h"

#define FILE_ATTRIBUTE_NORMAL 0x00000080
#define FORMAT_MESSAGE_FROM_SYSTEM 0x00001000
#define VER_PLATFORM_WIN32_NT 2
#define STILL_ACTIVE 0x103
#define CREATE_NEW_CONSOLE 0x00000010
#define DETACHED_PROCESS 0x00000008
#define CREATE_NEW_PROCESS_GROUP 0x00000200
#define NORMAL_PRIORITY_CLASS 0x00000020
#define CW_USEDEFAULT ((int)0x80000000)
#define SW_HIDE 0
#define GMEM_DDESHARE 0x2000
#define CF_TEXT 1
#define CF_UNICODETEXT 13
#define MB_OK 0x00000000
#define MB_OKCANCEL 0x00000001
#define MB_ABORTRETRYIGNORE 0x00000002
#define MB_YESNOCANCEL 0x00000003
#define MB_YESNO 0x00000004
#define MB_SETFOREGROUND 0x00010000
#define IDOK 1
#define IDABORT 3
#define IDRETRY 4
#define IDYES 6
#define IDNO 7
#define CP_ACP 0

struct OSVERSIONINFOA {
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    CHAR szCSDVersion[128];
};

struct OSVERSIONINFOW {
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    WCHAR szCSDVersion[128];
};

typedef struct _SECURITY_ATTRIBUTES {
    DWORD nLength;
    LPVOID lpSecurityDescriptor;
    BOOL bInheritHandle;
} SECURITY_ATTRIBUTES;

struct PROCESS_INFORMATION {
    HANDLE hProcess;
    HANDLE hThread;
    DWORD dwProcessId;
    DWORD dwThreadId;
};

struct STARTUPINFOA {
    DWORD cb;
    LPSTR lpReserved;
    LPSTR lpDesktop;
    LPSTR lpTitle;
    DWORD dwX;
    DWORD dwY;
    DWORD dwXSize;
    DWORD dwYSize;
    DWORD dwXCountChars;
    DWORD dwYCountChars;
    DWORD dwFillAttribute;
    DWORD dwFlags;
    WORD wShowWindow;
    WORD cbReserved2;
    LPBYTE lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
};

struct STARTUPINFOW {
    DWORD cb;
    WCHAR *lpReserved;
    WCHAR *lpDesktop;
    WCHAR *lpTitle;
    DWORD dwX;
    DWORD dwY;
    DWORD dwXSize;
    DWORD dwYSize;
    DWORD dwXCountChars;
    DWORD dwYCountChars;
    DWORD dwFillAttribute;
    DWORD dwFlags;
    WORD wShowWindow;
    WORD cbReserved2;
    LPBYTE lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
};

extern "C" {
__declspec(dllimport) HANDLE __stdcall CreateFileA(LPCSTR, DWORD, DWORD, SECURITY_ATTRIBUTES *, DWORD, DWORD, HANDLE);
__declspec(dllimport) BOOL __stdcall CreateProcessA(LPCSTR, LPSTR, SECURITY_ATTRIBUTES *, SECURITY_ATTRIBUTES *, BOOL,
                                                    DWORD, LPVOID, LPCSTR, STARTUPINFOA *, PROCESS_INFORMATION *);
__declspec(dllimport) BOOL __stdcall CreateProcessW(LPCWSTR, WCHAR *, SECURITY_ATTRIBUTES *, SECURITY_ATTRIBUTES *, BOOL,
                                                    DWORD, LPVOID, LPCWSTR, STARTUPINFOW *, PROCESS_INFORMATION *);
__declspec(dllimport) DWORD __stdcall FormatMessageA(DWORD, LPCVOID, DWORD, DWORD, LPSTR, DWORD, char **);
__declspec(dllimport) DWORD __stdcall FormatMessageW(DWORD, LPCVOID, DWORD, DWORD, WCHAR *, DWORD, char **);
__declspec(dllimport) BOOL __stdcall GetComputerNameA(LPSTR, LPDWORD);
__declspec(dllimport) BOOL __stdcall GetComputerNameW(WCHAR *, LPDWORD);
__declspec(dllimport) BOOL __stdcall GetExitCodeProcess(HANDLE, LPDWORD);
__declspec(dllimport) DWORD __stdcall GetLastError();
__declspec(dllimport) DWORD __stdcall GetLongPathNameW(LPCWSTR, WCHAR *, DWORD);
__declspec(dllimport) DWORD __stdcall GetModuleFileNameA(HMODULE, LPSTR, DWORD);
__declspec(dllimport) DWORD __stdcall GetModuleFileNameW(HMODULE, WCHAR *, DWORD);
__declspec(dllimport) DWORD __stdcall GetShortPathNameW(LPCWSTR, WCHAR *, DWORD);
__declspec(dllimport) DWORD __stdcall GetTickCount();
__declspec(dllimport) BOOL __stdcall GetUserNameA(LPSTR, LPDWORD);
__declspec(dllimport) BOOL __stdcall GetUserNameW(WCHAR *, LPDWORD);
__declspec(dllimport) BOOL __stdcall GetVersionExA(OSVERSIONINFOA *);
__declspec(dllimport) BOOL __stdcall GetVersionExW(OSVERSIONINFOW *);
__declspec(dllimport) HANDLE __stdcall GlobalAlloc(UINT, DWORD);
__declspec(dllimport) int __stdcall MultiByteToWideChar(UINT, DWORD, LPCSTR, int, WCHAR *, int);
__declspec(dllimport) int __stdcall WideCharToMultiByte(UINT, DWORD, LPCWSTR, int, LPSTR, int, LPCSTR, BOOL *);
__declspec(dllimport) LPSTR __stdcall CharUpperA(LPSTR);
__declspec(dllimport) WCHAR *__stdcall CharUpperW(WCHAR *);
__declspec(dllimport) BOOL __stdcall CloseClipboard();
__declspec(dllimport) BOOL __stdcall EmptyClipboard();
__declspec(dllimport) HWND __stdcall GetActiveWindow();
__declspec(dllimport) int __stdcall MessageBoxW(HWND, LPCWSTR, LPCWSTR, UINT);
__declspec(dllimport) BOOL __stdcall OpenClipboard(HWND);
__declspec(dllimport) void __stdcall PostQuitMessage(int);
__declspec(dllimport) HANDLE __stdcall SetClipboardData(UINT, HANDLE);
}

#endif // CAMPAIGN_CORE_WINDOWS_API_H
