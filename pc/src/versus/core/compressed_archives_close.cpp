// compressed_archives_close.cpp -- FArchiveCompressedReader::Close
// Close of a compressed-buffer reader archive. The other members are units of
// core/compressed_archives_archive_compressed_reader_9be0_constructor.cpp. Base class is FArchive
// (ArVer 0xaf = 175, ArNetVer 2000).

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "archive.h"
#include "file_archives.h"

// FArchiveCompressedReader::Close
UBOOL FArchiveCompressedReader::Close()
{
    CloseInner();
    return !ArIsError;
}
