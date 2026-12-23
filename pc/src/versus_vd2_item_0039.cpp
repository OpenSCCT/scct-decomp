// Work item 0039: FArchiveFileWriter (UE2 FFileManagerWindows.h) methods.
// Layout: vtable 0x00, FArchive state 0x04..0x3c, Handle 0x40, Error 0x44,
// Pos 0x48, BufferCount 0x4c, Buffer[4096] 0x50. Flush is vtable slot 0x4c.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_archive.h"
#include "versus_file_archives.h"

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
