// versus_esb_strip_door_link.cpp -- the functions AESBStripDoorActor::Build calls
//
// Context for the link, never a unit of its own. Each comment gives the address of the recorded
// body in retail.
#include "versus_esb_bodies.h"

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

#pragma auto_inline(off)
// UnnamedBox_4f800::operator+= (0x4f820)
UnnamedBox_4f800 &UnnamedBox_4f800::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Max = Other;
        Min = Max;
    }
    return *this;
}

// UESBPatch::UESBPatch (0x1fedf0)
UESBPatch::UESBPatch(AActor *InOwner) : UESoftBody(InOwner)
{
    NumIterations = 3;
    NumNormalizeIterations = 2;
    HitParticles[0] = INDEX_NONE;
    HitParticles[1] = INDEX_NONE;
    HitParticles[2] = INDEX_NONE;
    HitParticles[3] = INDEX_NONE;
}

// UESBStripDoor::UESBStripDoor (0x201280)
UESBStripDoor::UESBStripDoor(AActor *InOwner) : UESBPatch(InOwner) {}
#pragma auto_inline(on)
