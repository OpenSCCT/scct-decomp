// mplayer.cpp -- starts the program of the game service Mplayer
#include "exec_hook.h"
#include "../core/containers.h"
#include "../core/file_manager.h"
#include "../core/platform_windows.h"

#define KEY_READ 0x20019
#define MAX_PATH 260

extern "C" {
__declspec(dllimport) LONG __stdcall RegOpenKeyExA(HKEY, LPCSTR, DWORD, DWORD, PHKEY);
__declspec(dllimport) LONG __stdcall RegOpenKeyExW(HKEY, LPCWSTR, DWORD, DWORD, PHKEY);
__declspec(dllimport) LONG __stdcall RegQueryValueExA(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
__declspec(dllimport) LONG __stdcall RegQueryValueExW(HKEY, LPCWSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
__declspec(dllimport) LONG __stdcall RegCloseKey(HKEY);
}

UBOOL GetMplayerDirectory(TCHAR *Directory);

// RegQueryValueExX: reads a text of the registry, on a Windows without wide characters by way of a buffer on the
// stack. The name is invented.
LONG RegQueryValueExX(HKEY Key, const TCHAR *Name, DWORD *Reserved, DWORD *Type, BYTE *Data, DWORD *Size)
{
    if (!GUnicodeOS) {
        ANSICHAR *Text = (ANSICHAR *)appAlloca(*Size);
        LONG Result = RegQueryValueExA(Key, TCHAR_TO_ANSI(Name), Reserved, Type, (BYTE *)Text, Size);
        if (Result == ERROR_SUCCESS)
            MultiByteToWideChar(CP_ACP, 0, Text, -1, (TCHAR *)Data, *Size);
        return Result;
    }
    return RegQueryValueExW(Key, Name, Reserved, Type, Data, Size);
}

// GetMplayerDirectory: finds in the registry where the service is installed. The name is invented.
UBOOL GetMplayerDirectory(TCHAR *Directory)
{
    HKEY Key;
    DWORD Type;
    TCHAR KeyName[] = L"software\\mpath\\mplayer\\main";
    TCHAR ValueName[] = L"root directory";
    TCHAR Text[MAX_PATH];
    DWORD Size;
    LONG Result = GUnicodeOS ? RegOpenKeyExW(HKEY_LOCAL_MACHINE, KeyName, 0, KEY_READ, &Key)
                             : RegOpenKeyExA(HKEY_LOCAL_MACHINE, TCHAR_TO_ANSI(KeyName), 0, KEY_READ, &Key);
    if (Result == ERROR_SUCCESS) {
        Size = MAX_PATH;
        if (RegQueryValueExX(Key, ValueName, 0, &Type, (BYTE *)Text, &Size) == ERROR_SUCCESS) {
            appSprintf(Directory, L"%s", Text);
            return 1;
        }
        RegCloseKey(Key);
    }
    return 0;
}

// LaunchMplayer: starts the installed program of the service, or the one that installs it. The name is invented.
void LaunchMplayer()
{
    TCHAR Directory[MAX_PATH];
    TCHAR File[MAX_PATH];
    if (GetMplayerDirectory(Directory)) {
        appSprintf(File, L"%s\\programs\\mplaunch.exe", Directory);
        if (GFileManager->FileSize(File) > 0) {
            appLaunchURL(File, L"mput.mpi");
            return;
        }
    }
    appLaunchURL(L"mplaynow.exe");
}
