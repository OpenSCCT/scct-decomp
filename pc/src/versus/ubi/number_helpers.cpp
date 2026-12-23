// number_helpers.cpp -- the helpers for 64-bit numbers of the ubi.com library's
// random number generator
#include "crypto.h"

#include <string.h>

// UbiParity: 1 when an odd number of bits is set.
int __stdcall UbiParity( unsigned __int64 Value )
{
    unsigned int Shift;

    for ( Shift = 32; Shift != 0; Shift >>= 1 ) {
        Value ^= Value >> Shift;
    }
    return (int)( Value & 1 );
}

// UbiByteCount: the number of bytes up to the highest one that is not zero.
unsigned int __stdcall UbiByteCount( unsigned __int64 Value )
{
    int i;

    for ( i = sizeof( Value ); i != 0; i-- ) {
        if ( ( Value >> ( ( i - 1 ) * 8 ) ) != 0 ) {
            break;
        }
    }
    return i;
}

// UbiBitCount: the number of bits up to the highest one that is set.
unsigned int __stdcall UbiBitCount( unsigned __int64 Value )
{
    unsigned int Low;
    unsigned int High;
    unsigned int Middle;

    if ( Value == 0 ) {
        return 0;
    }
    Low = 0;
    High = 64;
    while ( High - Low > 1 ) {
        Middle = ( High + Low ) >> 1;
        if ( ( Value >> Middle ) != 0 ) {
            Low = Middle;
        } else {
            High = Middle;
        }
    }
    return High;
}

// UbiLowBits: the low Bits bits of a value.
unsigned __int64 __stdcall UbiLowBits( unsigned __int64 Value, unsigned int Bits )
{
    if ( Bits < 64 ) {
        // guess: the original forgot to make the 1 a 64-bit number; from 32 bits on the mask is wrong.
        return Value & ( ( 1 << Bits ) - 1 );
    }
    return Value;
}

// UbiWriteBigEndian: writes the low bytes of a number, the highest first.
void __stdcall UbiWriteBigEndian( unsigned __int64 Value, unsigned char* Output,
    unsigned int Size )
{
    memset( Output, 0, Size );
    while ( 0 < Value && Size > 0 ) {
        Size--;
        Output[Size] = (unsigned char)Value;
        Value >>= 8;
    }
}
