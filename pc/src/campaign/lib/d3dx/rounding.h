// rounding.h -- D3DX 9: turning floats into integers with the processor's own rounding
//
// The names are invented. Each helper is expanded in place all over the pixel code; the linker kept one
// separate copy of each: 0x66a396, 0x66a433 and 0x66a444.
#ifndef CAMPAIGN_LIB_D3DX_ROUNDING_H
#define CAMPAIGN_LIB_D3DX_ROUNDING_H

#include "math_types.h"

// The control word that BeginRounding found.
static int g_FloatControlWord;

// BeginRounding: makes the processor cut off instead of rounding.
__forceinline void BeginRounding()
{
    int control;
    int cut;
    __asm {
        fnstcw word ptr control
        mov eax, control
        or eax, 0xc00
        mov cut, eax
        fldcw word ptr cut
    }
    g_FloatControlWord = control;
}

// EndRounding: brings the old way of rounding back.
__forceinline void EndRounding()
{
    int control = g_FloatControlWord;
    __asm {
        fldcw word ptr control
    }
}

// RoundToInt: the integer that the processor makes of a float.
//
// FAKEMATCH: the original helper, whose text is unknown. At every place where it is expanded the
// integer is read back from its own slot as a whole word, even where one byte is wanted. Of the ways
// tried only a volatile local gives that, so the original probably had one.
__forceinline int RoundToInt(FLOAT value)
{
    volatile int result;
    __asm {
        fld value
        fistp result
    }
    return result;
}

#endif
