// compressed_archives.cpp -- archives that compress what they write and expand what they read
// A buffered, compressing archive writer derived from FArchive (ArVer 0xaf = 175, ArNetVer 2000):
// data is gathered into a 15 MB buffer, compressed in blocks and handed to an inner archive.

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_operators.h"
#include "archive.h"
#include "file_archives.h"

// FArchiveCompressedWriter::FArchiveCompressedWriter
FArchiveCompressedWriter::FArchiveCompressedWriter( FArchive* InInner )
:   Inner( InInner )
,   TotalWritten( 0 )
,   Count( 0 )
,   Extra( 0 )
,   TotalUncompressed( 0 )
,   TotalCompressed( 0 )
{
    ArIsSaving = ArIsPersistent = 1;
}

// FArchiveCompressedWriter::~FArchiveCompressedWriter
FArchiveCompressedWriter::~FArchiveCompressedWriter()
{
    Close();
}

// Scaffolding for the link, not part of the units.
inline void* operator new( unsigned int, void* Mem ) { return Mem; }
void Driver_9ee0( void* Mem, FArchive* Inner )
{
    new( Mem ) FArchiveCompressedWriter( Inner );
}
void Driver_9f50( FArchiveCompressedWriter* A, FArchiveCompressedWriter* B )
{
    A->FArchiveCompressedWriter::~FArchiveCompressedWriter();
    B->FArchiveCompressedWriter::~FArchiveCompressedWriter();
}
