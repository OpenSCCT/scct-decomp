// compressed_archives_archive_compressed_reader_9be0_constructor.cpp -- FArchiveCompressedReader::FArchiveCompressedReader, FArchiveCompressedReader::~FArchiveCompressedReader, FArchiveCompressedReader::`scalar deleting destructor'
// compressed_archives_archive_compressed_reader_9be0_constructor.cpp --
// FArchiveCompressedReader::FArchiveCompressedReader,
// FArchiveCompressedReader::~FArchiveCompressedReader,
// FArchiveCompressedReader::`scalar deleting destructor'
// A compressed-buffer reader archive. Base class is FArchive (ArVer 0xaf = 175, ArNetVer 2000).

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "memory_operators.h"
#include "archive.h"
#include "file_archives.h"

extern "C" int uncompress( BYTE* Dest, DWORD* DestLen, const BYTE* Source, DWORD SourceLen );

// FArchiveCompressedReader::FArchiveCompressedReader
FArchiveCompressedReader::FArchiveCompressedReader( FArchive* InInner )
:   Inner( InInner )
,   Pos( 0 )
,   BufferBase( 0 )
,   Size( 0 )
{
    ArIsLoading = ArIsPersistent = 1;
    DWORD Sizes[2];
    Inner->Serialize( Sizes, sizeof(Sizes) );
    Buffer = (BYTE*)GMalloc->Malloc( Sizes[0], L"new" );
    CompressedBuffer = (BYTE*)GMalloc->Malloc( Sizes[1], L"new" );
    Inner->Serialize( CompressedBuffer, Sizes[1] );
    DWORD DestLen = Sizes[0];
    uncompress( Buffer, &DestLen, CompressedBuffer, Sizes[1] );
    Size = Sizes[0];
    Total = Sizes[0];
    BufferBase = 0;
    GMalloc->Free( CompressedBuffer );
}

// FArchiveCompressedReader::~FArchiveCompressedReader
FArchiveCompressedReader::~FArchiveCompressedReader()
{
    CloseInner();
    GMalloc->Free( Buffer );
    Pos = BufferBase = Size = 0;
}

// Scaffolding for the link, not part of the units.
inline void* operator new( unsigned int, void* Mem ) { return Mem; }
void Escape( void* );
void Driver_9be0( void* Mem, FArchive* Inner )
{
    Escape( &GMalloc );
    new( Mem ) FArchiveCompressedReader( Inner );
}
void Driver_9d00( FArchiveCompressedReader* A, FArchiveCompressedReader* B )
{
    Escape( &GMalloc );
    A->FArchiveCompressedReader::~FArchiveCompressedReader();
    B->FArchiveCompressedReader::~FArchiveCompressedReader();
}
