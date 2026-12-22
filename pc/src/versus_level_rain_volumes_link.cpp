// versus_level_rain_volumes_link.cpp -- link context of ULevel::IsRainingAt: the callee whose body
// gives the call its registers
#include "versus_level_collision_layout.h"

class UERainPrimitive : public UPrimitive {
public:
    bool PointInside(const FVector &Point);
};

UBOOL TestPoint(const FVector &Point);
UBOOL TestBounds(UERainPrimitive *Primitive);

// FAKEMATCH: the original is UERainPrimitive::PointInside, 0x104ba0; this body only touches the two
// arguments as often as the original does
__declspec(noinline) bool UERainPrimitive::PointInside(const FVector &Point)
{
    TestPoint(Point);
    TestPoint(Point);
    TestBounds(this);
    return TestBounds(this) ? true : false;
}
