#ifndef VERSUS_CORE_BIT_ARCHIVES_H
#define VERSUS_CORE_BIT_ARCHIVES_H

#include "../build.h"
#include "archive_bytes.h"
#include "arrays.h"

class FBitReader : public FArchive {
public:
    virtual void Serialize(void *Data, INT Count);
    virtual void SerializeBits(void *Data, INT CountBits);
    virtual void SerializeInt(DWORD &Value, DWORD MaxValue);

    TArray<BYTE> Buffer;
    _WORD Num, Pos;
};

class FBitWriter : public FArchive {
public:
    virtual void Serialize(void *Data, INT Count);
    virtual void SerializeBits(void *Data, INT CountBits);
    virtual void SerializeInt(DWORD &Value, DWORD MaxValue);

    TArray<BYTE> Buffer;
    _WORD Num, Max;
};

extern BYTE GShift[8];

#endif
