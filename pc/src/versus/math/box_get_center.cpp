// box_get_center.cpp -- the center of a box and the empty box

#include "core_math.h"

#pragma auto_inline(off)

// GetWorldExtremes: FBox::Init of core_math.h as a function of its own (0x81b40)
void GetWorldExtremes(FVector *Out)
{
    Out[0] = GMath_UnitX;
    Out[1] = GMath_Zero;
}

#pragma auto_inline(on)

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_81b40(FVector *Out, FVector *Out2)
{
    Escape(&GMath_UnitX);
    Escape(&GMath_Zero);
    GetWorldExtremes(Out);
    Escape(Out);
    GetWorldExtremes(Out2);
    Escape(Out2);
}
void Driver_81b80(const FBox *Box, FVector *Out, FVector *Out2)
{
    *Out = Box->GetCenter();
    Escape(Out);
    *Out2 = Box[1].GetCenter();
    Escape(Out2);
}
