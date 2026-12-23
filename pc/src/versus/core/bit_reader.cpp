// bit_reader.cpp -- FBitReader::SerializeInt, FBitReader::Serialize
//
// FBitReader's byte and bounded-integer serialization.

#include "bit_archives.h"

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
