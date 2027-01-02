// program_paths.cpp -- where Windows and the program lie
#include "program_paths.h"
#include "../core/containers.h"
#include "../core/platform_windows.h"

extern "C" {
__declspec(dllimport) UINT __stdcall GetSystemDirectoryA(LPSTR, UINT);
__declspec(dllimport) UINT __stdcall GetSystemDirectoryW(WCHAR *, UINT);
__declspec(dllimport) UINT __stdcall GetWindowsDirectoryA(LPSTR, UINT);
__declspec(dllimport) UINT __stdcall GetWindowsDirectoryW(WCHAR *, UINT);
}

// InitProgramPaths: asks Windows for its folders and for the file of the program. A program that a copy protection
// started from an .icd file is given the name of its .exe file. The name is invented.
void InitProgramPaths()
{
    if (!GUnicodeOS) {
        ANSICHAR SystemFolder[256] = "";
        ANSICHAR WindowsFolder[256] = "";
        ANSICHAR ProgramFile[256] = "";
        GetSystemDirectoryA(SystemFolder, 256);
        GetWindowsDirectoryA(WindowsFolder, 256);
        GetModuleFileNameA(0, ProgramFile, 256);
        appStrcpy(GSystemFolder, appFromAnsi(SystemFolder));
        appStrcpy(GWindowsFolder, appFromAnsi(WindowsFolder));
        appStrcpy(GProgramFile, appFromAnsi(ProgramFile));
    } else {
        GetSystemDirectoryW(GSystemFolder, 256);
        GetWindowsDirectoryW(GWindowsFolder, 256);
        GetModuleFileNameW(0, GProgramFile, 256);
    }
    if (!appStricmp(GProgramFile + appStrlen(GProgramFile) - 4, L".ICD"))
        appStrcpy(GProgramFile + appStrlen(GProgramFile) - 4, L".EXE");
}
