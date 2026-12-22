#ifndef VERSUS_BIT_ARCHIVE_TYPES_H
#define VERSUS_BIT_ARCHIVE_TYPES_H

#include "versus_build.h"
#include "versus_archive.h"
#include "versus_malloc.h"

extern const TCHAR FArray_ProtectedCstorTag[];

class FArray {
public:
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (ArrayMax == 0)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, FArray_ProtectedCstorTag);
    }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    explicit TArray(INT InNum) : FArray(InNum, sizeof(T)) {}
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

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
