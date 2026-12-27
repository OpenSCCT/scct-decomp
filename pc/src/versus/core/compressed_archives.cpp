// compressed_archives.cpp -- the archives that pack what they write and unpack what they read

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_operators.h"
#include "archive.h"
#include "file_archives.h"

extern "C" INT __cdecl uncompress(BYTE *Dest, DWORD *DestLen, const BYTE *Source,
    DWORD SourceLen);
extern "C" INT __cdecl compress(BYTE *Dest, DWORD *DestLen, const BYTE *Source, DWORD SourceLen);

enum { WRITE_BUFFER_SIZE = 0xf00000, COMPRESSED_BLOCK_SIZE = 0xf01000 };

// FArchiveCompressedReader::FArchiveCompressedReader: reads and unpacks the first block. The buffer
// for packed data is given back here although Serialize goes on using it.
FArchiveCompressedReader::FArchiveCompressedReader(FArchive *InInner)
    : Inner(InInner), Pos(0), BufferBase(0), Size(0)
{
    ArIsLoading = ArIsPersistent = 1;
    DWORD Sizes[2];                     // unpacked, packed
    Inner->Serialize(Sizes, sizeof(Sizes));
    Buffer = (BYTE *)GMalloc->Malloc(Sizes[0], L"new");
    CompressedBuffer = (BYTE *)GMalloc->Malloc(Sizes[1], L"new");
    Inner->Serialize(CompressedBuffer, Sizes[1]);
    DWORD DestLen = Sizes[0];
    uncompress(Buffer, &DestLen, CompressedBuffer, Sizes[1]);
    Size = Sizes[0];
    Total = Sizes[0];
    BufferBase = 0;
    GMalloc->Free(CompressedBuffer);
}

// FArchiveCompressedReader::~FArchiveCompressedReader
FArchiveCompressedReader::~FArchiveCompressedReader()
{
    CloseInner();
    GMalloc->Free(Buffer);
    Pos = BufferBase = Size = 0;
}

// FArchiveCompressedReader::Seek
void FArchiveCompressedReader::Seek(INT Position)
{
    Pos = Position;
    BufferBase = Position;
    Size = Total - Position;
}

// FArchiveCompressedReader::Serialize: reads and inflates further blocks as they are needed
void FArchiveCompressedReader::Serialize(void *Data, INT Num)
{
    Pos += Num;
    INT Offset = 0;
    while (Num) {
        if (Num > Size) {
            if (Size) {
                appMemcpy((BYTE *)Data + Offset, Buffer + BufferBase, Size);
                Num -= Size;
                Offset += Size;
            }
            DWORD Sizes[2];
            Inner->Serialize(Sizes, sizeof(Sizes));
            Inner->Serialize(CompressedBuffer, Sizes[1]);
            DWORD DestLen = Sizes[0];
            uncompress(Buffer, &DestLen, CompressedBuffer, Sizes[1]);
            Size = Sizes[0];
            BufferBase = 0;
        } else {
            appMemcpy((BYTE *)Data + Offset, Buffer + BufferBase, Num);
            Size -= Num;
            BufferBase += Num;
            break;
        }
    }
}

// FArchiveCompressedReader::Close
UBOOL FArchiveCompressedReader::Close()
{
    CloseInner();
    return !ArIsError;
}

// FArchiveCompressedWriter::FArchiveCompressedWriter
FArchiveCompressedWriter::FArchiveCompressedWriter(FArchive *InInner)
    : Inner(InInner), TotalWritten(0), Count(0), Extra(0), TotalUncompressed(0), TotalCompressed(0)
{
    ArIsSaving = ArIsPersistent = 1;
}

// FArchiveCompressedWriter::~FArchiveCompressedWriter
FArchiveCompressedWriter::~FArchiveCompressedWriter()
{
    Close();
}

// FArchiveCompressedWriter::Seek
void FArchiveCompressedWriter::Seek(INT Position)
{
    Extra = Count;
    Count = 0;
    TotalWritten = Position;
}

// FArchiveCompressedWriter::Serialize: collects the data and packs the buffer whenever it is full
void FArchiveCompressedWriter::Serialize(void *Data, INT Num)
{
    TotalWritten += Num;
    INT Room;
    while (Num > (Room = WRITE_BUFFER_SIZE - Count)) {
        appMemcpy(&Buffer[Count], Data, Room);
        Count += Room;
        Num -= Room;
        Data = (BYTE *)Data + Room;
        Flush();
    }
    if (Num) {
        appMemcpy(&Buffer[Count], Data, Num);
        Count += Num;
    }
}

// FArchiveCompressedWriter::Flush: a block is its two sizes, unpacked and packed, and the data
void FArchiveCompressedWriter::Flush()
{
    if (Count + Extra) {
        DWORD CompressedSize = COMPRESSED_BLOCK_SIZE;
        compress(Compressed, &CompressedSize, Buffer, Count + Extra);
        TotalUncompressed += Count + Extra;
        TotalCompressed += CompressedSize;
        BlockHeader[1] = CompressedSize;
        BlockHeader[0] = Count + Extra;
        Inner->Serialize(BlockHeader, CompressedSize + sizeof(BlockHeader));
    }
    Count = 0;
    Extra = 0;
}

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_9ee0(void *Mem, FArchive *Inner)
{
    new(Mem) FArchiveCompressedWriter(Inner);
}
void Driver_9f50(FArchiveCompressedWriter *A, FArchiveCompressedWriter *B)
{
    A->FArchiveCompressedWriter::~FArchiveCompressedWriter();
    B->FArchiveCompressedWriter::~FArchiveCompressedWriter();
}
void Escape(void *);
void Driver_9be0(void *Mem, FArchive *Inner)
{
    Escape(&GMalloc);
    new(Mem) FArchiveCompressedReader(Inner);
}
void Driver_9d00(FArchiveCompressedReader *A, FArchiveCompressedReader *B)
{
    Escape(&GMalloc);
    A->FArchiveCompressedReader::~FArchiveCompressedReader();
    B->FArchiveCompressedReader::~FArchiveCompressedReader();
}
