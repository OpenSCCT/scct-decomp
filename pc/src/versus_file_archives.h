// versus_file_archives.h -- the archives that read and write files
//
// The slots stand as the vtables of the classes have them; those not used here have no name.
#ifndef VERSUS_FILE_ARCHIVES_H
#define VERSUS_FILE_ARCHIVES_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_archive.h"

typedef void *HANDLE;

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    virtual void Flush() = 0;
    void Logf(const TCHAR *Format, ...);
};

const TCHAR *appGetSystemErrorMessage(INT Error = 0);
void __cdecl appMemcpy(void *Dest, const void *Source, INT Count);

#endif
