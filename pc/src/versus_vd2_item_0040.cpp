// Work item 0040: Close of a compressed-buffer reader archive (RVA 0x9da0). The other members
// are units of versus_vd3r_item_0040.cpp.
// Base class is FArchive (ArVer 0xaf = 175, ArNetVer 2000). The derived
// class name is not recovered: FArchiveCompressedReader_9be0 is neutral.
// It owns an inner archive, reads two sizes from it, reads the compressed
// payload and inflates it with zlib's uncompress (FUN_10b21b94).

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_core_archive.h"
#include "versus_file_archives.h"

// RVA 0x9da0
UBOOL FArchiveCompressedReader_9be0::Close()
{
	CloseInner();
	return !ArIsError;
}
