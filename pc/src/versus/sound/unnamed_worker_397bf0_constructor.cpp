// unnamed_worker_397bf0_constructor.cpp -- construction of the sound package files
#include "../static_mesh/static_mesh_arrays.h"
#include "../core/windows_critical_section.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *);

#include "sound_packages.h"

// FSoundPackageFiles::FSoundPackageFiles
FSoundPackageFiles::FSoundPackageFiles()
{
    Path = L"";
    SoundFile = HeaderFile = INVALID_HANDLE_VALUE;
    Folders.Empty(0);
    InitializeCriticalSection(&Section);
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_Construct(void *First, void *Second)
{
    new (First) FSoundPackageFiles;
    new (Second) FSoundPackageFiles;
}
