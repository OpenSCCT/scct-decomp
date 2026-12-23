// file_archives_serialize.cpp -- FArchiveFileWriter::Serialize
//
// FArchiveFileWriter (UE2 FFileManagerWindows.h) methods. Flush is vtable slot 0x4c.

#include "../build.h"
#include "../../unreal_types.h"
#include "archive.h"
#include "file_archives.h"

typedef void* HANDLE;

void appMemcpy(void* Dest, const void* Src, INT Count);

class FOutputDevice;

void FArchiveFileWriter::Serialize(void* V, INT Length)
{
    Pos += Length;
    INT Copy;
    while (Length > (Copy = sizeof(Buffer) - BufferCount))
    {
        appMemcpy(Buffer + BufferCount, V, Copy);
        BufferCount += Copy;
        Length -= Copy;
        V = (BYTE*)V + Copy;
        Flush();
    }
    if (Length)
    {
        appMemcpy(Buffer + BufferCount, V, Length);
        BufferCount += Length;
    }
}
