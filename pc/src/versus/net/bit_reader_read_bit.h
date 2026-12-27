// bit_reader_read_bit.h -- FBitReader::ReadBit, for a function that has it in line
#ifndef VERSUS_NET_BIT_READER_READ_BIT_H
#define VERSUS_NET_BIT_READER_READ_BIT_H

#include "bunch.h"

inline BYTE FBitReader::ReadBit()
{
    BYTE Bit = 0;
    if (Pos < Num) {
        if (Buffer(Pos >> 3) & GShift[Pos & 7])
            Bit = 1;
        ++Pos;
    } else {
        ArIsError = 1;
    }
    return Bit;
}

#endif // VERSUS_NET_BIT_READER_READ_BIT_H
