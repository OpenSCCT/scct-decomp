#ifndef VERSUS_BIT_ARCHIVES_H
#define VERSUS_BIT_ARCHIVES_H

#include "versus_build.h"
#include "versus_archive.h"
#include "versus_arrays.h"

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
