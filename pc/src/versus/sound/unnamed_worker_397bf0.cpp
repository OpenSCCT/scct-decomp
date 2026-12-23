// unnamed_worker_397bf0.cpp -- closing the sound package files
#include "../core/member_array_types.h"
#include "../core/windows_critical_section.h"

extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *Section);
}

#include "sound_packages.h"

// FSoundPackageFiles::~FSoundPackageFiles
FSoundPackageFiles::~FSoundPackageFiles()
{
    if (HeaderFile != INVALID_HANDLE_VALUE)
        CloseHandle(HeaderFile);
    HeaderFile = INVALID_HANDLE_VALUE;
    if (SoundFile != INVALID_HANDLE_VALUE)
        CloseHandle(SoundFile);
    SoundFile = INVALID_HANDLE_VALUE;
    DeleteCriticalSection(&Section);
}

// Scaffolding for the link, not part of the unit.
void Driver_Worker(FSoundPackageFiles *First, FSoundPackageFiles *Second)
{
    First->~FSoundPackageFiles();
    Second->~FSoundPackageFiles();
}
