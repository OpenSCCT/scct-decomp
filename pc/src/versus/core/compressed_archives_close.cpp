// Work item 0040: Close of a compressed-buffer reader archive (RVA 0x9da0). The other members
// are units of core/compressed_archives_archive_compressed_reader_9be0_constructor.cpp.
// Base class is FArchive (ArVer 0xaf = 175, ArNetVer 2000). The derived
// class name is not recovered: FArchiveCompressedReader_9be0 is neutral.
// It owns an inner archive, reads two sizes from it, reads the compressed
// payload and inflates it with zlib's uncompress (FUN_10b21b94).

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "archive.h"
#include "file_archives.h"

// RVA 0x9da0
UBOOL FArchiveCompressedReader_9be0::Close()
{
	CloseInner();
	return !ArIsError;
}
