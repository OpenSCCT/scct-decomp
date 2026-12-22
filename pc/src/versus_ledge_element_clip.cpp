// versus_ledge_element_clip.cpp -- the part of a two-point geometric element inside a box

#define GEOMETRIC_ELEMENT_FROM_POINTS
#include "versus_geometric_element.h"

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

// The order of the parameters is what the register use of this caller shows.
INT ClipToBox(FVector &OutStart, FVector &OutEnd, const FVector &Min, const FVector &Max,
    const FVector &Start, const FVector &End);

// FLedgeElement::Clip
// Every kind of element uses it: retail folded the copy of the ladders and pipes into this one.
UBOOL FLedgeElement::Clip(FVector &OutMin, FVector &OutMax, const FVector &BoxMin,
    const FVector &BoxMax)
{
    FVector First, Second;
    if (!ClipToBox(First, Second, BoxMin, BoxMax, Start, End))
        return 0;
    OutMin.X = Min(First.X, Second.X);
    OutMin.Y = Min(First.Y, Second.Y);
    OutMin.Z = Min(First.Z, Second.Z);
    OutMax.X = Max(First.X, Second.X);
    OutMax.Y = Max(First.Y, Second.Y);
    OutMax.Z = Max(First.Z, Second.Z);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_GeometricElementClip(FGeometricElement **Elements, const FVector *Points)
{
    Elements[0] = new FLedgeElement(Points[0], Points[1]);
}
