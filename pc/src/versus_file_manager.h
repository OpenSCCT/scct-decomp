// versus_file_manager.h -- the engine's archive and file manager interfaces
#ifndef VERSUS_FILE_MANAGER_H
#define VERSUS_FILE_MANAGER_H

#include "versus_core_misc.h"
#include "versus_core_archive.h"

class FFileManager {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, DWORD Unknown = 0) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, DWORD Unknown = 0) = 0;
    virtual INT FileSize(const TCHAR *Filename) = 0;
};

#endif
