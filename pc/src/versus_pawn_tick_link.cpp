// versus_pawn_tick_link.cpp -- link context of ASBasePawn::Tick: the callee whose body gives the call
// its registers
#include "versus_pawn_tick.h"

UBOOL TestPoint(const FVector &Point);
UBOOL TestBounds(UERainPrimitive *Primitive);

// PointInside (retail 0x104ba0), cut down to what decides its registers.
__declspec(noinline) bool UERainPrimitive::PointInside(const FVector &Point)
{
    TestPoint(Point);
    TestPoint(Point);
    TestBounds(this);
    return TestBounds(this) ? true : false;
}
