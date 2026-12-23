// volume_encompasses_link.cpp -- the body of AVolume::Encompasses, linked in as context
//
// Not a reconstruction and never a unit: the link takes the register convention from this body.
#include "../collision/level_collision_layout.h"

inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

// AVolume::Encompasses
UBOOL AVolume::Encompasses(FVector Point)
{
    if (!Brush)
        return 0;

    FCheckResult Hit(1.f);
    return !Brush->PointCheck(Hit, this, Point, GMath_Zero, 0);
}
