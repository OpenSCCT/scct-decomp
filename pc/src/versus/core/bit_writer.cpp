// bit_writer.cpp -- FBitWriter::SerializeInt
//
// FBitWriter's bounded-integer serialization.

#include "bit_archives.h"

BYTE GShift[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
BYTE appCeilLogTwo(DWORD Arg);

// FBitWriter::SerializeInt
void FBitWriter::SerializeInt(DWORD &Value, DWORD MaxValue)
{
    if (Num + appCeilLogTwo(MaxValue) <= Max) {
        DWORD NewValue = 0;
        for (DWORD Mask = 1; NewValue + Mask < MaxValue && Mask; Mask *= 2, ++Num) {
            if (Value & Mask) {
                Buffer(Num >> 3) += GShift[Num & 7];
                NewValue += Mask;
            }
        }
    } else {
        ArIsError = 1;
    }
}
