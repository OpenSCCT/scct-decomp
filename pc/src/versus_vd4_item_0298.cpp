// RVA 0x7ac20: saturating per-channel add of two FColors (LTCG: this in EDI,
// hidden return pointer in ESI, argument by value on the stack).
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"


template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

FColor FColor::operator+(FColor C) const
{
    return FColor(
        (BYTE)Clamp((INT)R + (INT)C.R, 0, 255),
        (BYTE)Clamp((INT)G + (INT)C.G, 0, 255),
        (BYTE)Clamp((INT)B + (INT)C.B, 0, 255),
        (BYTE)Clamp((INT)A + (INT)C.A, 0, 255));
}

// Scaffolding for the link, not part of the unit.
void Sink(FColor *);
void Driver_7ac20(const FColor *A, FColor B)
{
    FColor Result = *A + B;
    Sink(&Result);
}
