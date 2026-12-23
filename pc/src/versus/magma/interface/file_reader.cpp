// file_reader.cpp -- the menus' file reader over the engine's file manager
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/archive.h"
#include "../../core/file_manager.h"
#include "system.h"

class FOutputDevice;

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);

// FMagmaStream::Open
bool FMagmaStream::Open(const char *Path)
{
    Archive = GFileManager->CreateFileReader(appFromAnsi(Path), 0, GNull, 0);
    return Archive ? true : false;
}

// FMagmaStream::Read
void FMagmaStream::Read(void *Buffer, INT Bytes)
{
    if (Archive && Bytes)
        Archive->Serialize(Buffer, Bytes);
}
