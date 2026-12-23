// compressed_archive_reads.cpp -- reading from the compressing archives
//
// The constructors, destructors and the writer are units of
// core/compressed_archives_archive_compressed_reader_9be0_constructor.cpp,
// core/compressed_archives.cpp and core/compressed_archives_compress_block.cpp; the class names are
// neutral.
#include "file_archives.h"

extern "C" INT __cdecl uncompress(BYTE *Dest, DWORD *DestLen, const BYTE *Source,
    DWORD SourceLen);

class FArchiveCompressedReader : public FArchive {
public:
    void Seek(INT Position);
    void Serialize(void *Data, INT Num);

    FArchive *Inner;
    INT Pos;
    INT BufferBase;
    INT Size;
    INT Total;
    BYTE *Buffer;
    BYTE *CompressedBuffer;
};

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

class FArchiveCompressedWriter : public FArchive {
public:
    void Seek(INT Position);

    FArchive *Inner;
    INT TotalWritten;
    INT Count;
    INT Extra;
};

// FArchiveCompressedWriter::Seek
void FArchiveCompressedWriter::Seek(INT Position)
{
    Extra = Count;
    Count = 0;
    TotalWritten = Position;
}
