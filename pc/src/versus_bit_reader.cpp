// FBitReader's byte and bounded-integer serialization.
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

extern BYTE GShift[8];

// FBitReader::Serialize
void FBitReader::Serialize(void *Data, INT Count)
{
    SerializeBits(Data, Count * 8);
}

// FBitReader::SerializeInt
void FBitReader::SerializeInt(DWORD &Value, DWORD MaxValue)
{
    DWORD NewValue = 0;
    for (DWORD Mask = 1; NewValue + Mask < MaxValue && Mask; Mask *= 2) {
        if (Pos >= Num) {
            ArIsError = 1;
            break;
        }
        if (Buffer(Pos >> 3) & GShift[Pos & 7])
            NewValue |= Mask;
        ++Pos;
    }
    Value = NewValue;
}
