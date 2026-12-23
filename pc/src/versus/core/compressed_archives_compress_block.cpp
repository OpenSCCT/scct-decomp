// compressed_archives_compress_block.cpp -- FArchiveCompressedWriter::Close, FArchiveCompressedWriter::Serialize,
// FArchiveCompressedWriter::CompressBlock
//
// A buffered, compressing archive writer: data is gathered into a 15 MB buffer, compressed in
// blocks and handed to an inner archive.

void* __cdecl appMemcpy_409040a0(void* Dest, const void* Src, int Count);
int __cdecl compress_10b21c99(unsigned char* Dest, unsigned long* DestLen,
                              const unsigned char* Src, unsigned long SrcLen);

enum { BUFFER_SIZE = 0xf00000, COMPRESSED_SIZE = 0xf01000 };

class InnerArchive_9ee0
{
public:
    virtual ~InnerArchive_9ee0();
    virtual void Serialize(void* Data, int Length);    // slot 1 (+4)
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10();
    virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual int  Close();                               // slot 20 (+0x50)
};

class FArchiveCompressedWriter
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18();
    virtual void Flush();                               // slot 19 (+0x4c)

    int unk_4[10];          // 0x04..0x28
    int ArIsError;          // 0x2c
    int unk_30[4];          // 0x30..0x3c
    InnerArchive_9ee0* Inner; // 0x40
    int TotalWritten;       // 0x44
    int Count;              // 0x48
    int Extra;              // 0x4c
    unsigned char Buffer[BUFFER_SIZE];          // 0x50
    int BlockHeader[2];
    unsigned char Compressed[0xf00ff8];
    int TotalUncompressed;
    int TotalCompressed;

    int Pending() const { return Count + Extra; }

    int Close();
    void Serialize(void* Data, int Length);
    void CompressBlock();
};

int FArchiveCompressedWriter::Close()
{
    if (Inner)
    {
        Flush();
        ArIsError = Inner->Close() == 0;
        delete Inner;
        Inner = 0;
    }
    return !ArIsError;
}

void FArchiveCompressedWriter::Serialize(void* Data, int Length)
{
    TotalWritten += Length;
    int Avail;
    while (Length > (Avail = BUFFER_SIZE - Count))
    {
        appMemcpy_409040a0(&Buffer[Count], Data, Avail);
        Count += Avail;
        Length -= Avail;
        Data = (unsigned char*)Data + Avail;
        Flush();
    }
    if (Length)
    {
        appMemcpy_409040a0(&Buffer[Count], Data, Length);
        Count += Length;
    }
}

void FArchiveCompressedWriter::CompressBlock()
{
    if (Pending())
    {
        unsigned long CompressedSize = COMPRESSED_SIZE;
        compress_10b21c99(Compressed, &CompressedSize, Buffer, Pending());
        TotalUncompressed += Pending();
        TotalCompressed += CompressedSize;
        BlockHeader[1] = CompressedSize;
        BlockHeader[0] = Pending();
        Inner->Serialize(BlockHeader, CompressedSize + 8);
    }
    Count = 0;
    Extra = 0;
}

// FArchive base init
// (ArVer 0xaf, ArNetVer 2000, ArIsSaving 1, ArIsPersistent 1,
// 0x9f50 destructor:, EH frame; inlined Close()
