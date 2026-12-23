#ifndef VERSUS_CORE_BIT_ARCHIVE_TYPES_H
#define VERSUS_CORE_BIT_ARCHIVE_TYPES_H

#include "../build.h"
#include "archive_bytes.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_construct.h"
#include "array_destroy.h"
#include "array_empty_all.h"

// FBitWriter: an archive that packs fields of any bit width into a buffer
class FBitWriter : public FArchive {
public:
    FBitWriter(INT InMaxBits);
    virtual void Serialize(void *Data, INT Count);
    virtual void SerializeBits(void *Data, INT CountBits);
    virtual void SerializeInt(DWORD &Value, DWORD MaxValue);
    void WriteInt(DWORD Value, DWORD MaxValue);

    TArray<BYTE> Buffer;
    _WORD Num, Max;
};

// FBitWriterMark: a position in a bit writer to return to
class FBitWriterMark {
public:
    void Pop(FBitWriter &Writer);

    UBOOL Overflowed;
    _WORD Num;
};

// FBitReader: reads what a bit writer packed
class FBitReader : public FArchive {
public:
    FBitReader(BYTE *Src, INT CountBits);
    void SetData(FBitReader &Src, INT CountBits);
    virtual void Serialize(void *Data, INT Count);
    virtual void SerializeBits(void *Data, INT CountBits);
    virtual void SerializeInt(DWORD &Value, DWORD MaxValue);
    BYTE ReadBit();

    TArray<BYTE> Buffer;
    _WORD Num, Pos;
};

extern BYTE GShift[8];
extern BYTE GMask[8];

BYTE appCeilLogTwo(DWORD Arg);
void appMemcpy(void *Dest, const void *Src, INT Count);

#endif
