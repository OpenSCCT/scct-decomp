// versus_app_os_version.cpp -- the name and version of the running Windows
#include "versus_build.h"
#include "unreal_types.h"

struct OSVERSIONINFOW {
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    TCHAR szCSDVersion[128];
};
enum { VER_PLATFORM_WIN32_WINDOWS = 1, VER_PLATFORM_WIN32_NT = 2 };

extern "C" __declspec(dllimport) INT __stdcall GetVersionExW(OSVERSIONINFOW *VersionInformation);

enum EWindowsVersion {
    WINVER_95 = 0,
    WINVER_98 = 1,
    WINVER_2000 = 3,
    WINVER_XP = 4,
    WINVER_NT = 5,
    WINVER_Unknown = 0xff
};

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

extern TCHAR GWindowsName[];                // "No OS" until the version is known
extern EWindowsVersion GWindowsVersion;

extern const TCHAR Windows2000Text[];       // "Windows 2000 %u.%u (Build: %u)"
extern const TCHAR WindowsXPText[];
extern const TCHAR WindowsNTText[];
extern const TCHAR Windows98Text[];
extern const TCHAR Windows95Text[];
extern const TCHAR WindowsText[];

// Writes the name of the Windows version. The function's name is invented.
void appGetWindowsVersion()
{
    OSVERSIONINFOW Info;
    Info.dwOSVersionInfoSize = sizeof(Info);
    GetVersionExW(&Info);
    if (Info.dwPlatformId == VER_PLATFORM_WIN32_NT) {
        if (Info.dwMajorVersion == 5) {
            if (Info.dwMinorVersion == 0) {
                appSprintf(GWindowsName, Windows2000Text, Info.dwMajorVersion,
                           Info.dwMinorVersion, Info.dwBuildNumber);
                GWindowsVersion = WINVER_2000;
            } else {
                appSprintf(GWindowsName, WindowsXPText, Info.dwMajorVersion, Info.dwMinorVersion,
                           Info.dwBuildNumber);
                GWindowsVersion = WINVER_XP;
            }
        } else {
            appSprintf(GWindowsName, WindowsNTText, Info.dwMajorVersion, Info.dwMinorVersion,
                       Info.dwBuildNumber);
            GWindowsVersion = WINVER_NT;
        }
    } else if (Info.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS &&
               (Info.dwMajorVersion > 4 || Info.dwMinorVersion >= 10)) {
        appSprintf(GWindowsName, Windows98Text, Info.dwMajorVersion, Info.dwMinorVersion,
                   Info.dwBuildNumber);
        GWindowsVersion = WINVER_98;
    } else if (Info.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) {
        appSprintf(GWindowsName, Windows95Text, Info.dwMajorVersion, Info.dwMinorVersion,
                   Info.dwBuildNumber);
        GWindowsVersion = WINVER_95;
    } else {
        appSprintf(GWindowsName, WindowsText, Info.dwMajorVersion, Info.dwMinorVersion,
                   Info.dwBuildNumber);
        GWindowsVersion = WINVER_Unknown;
    }
}
