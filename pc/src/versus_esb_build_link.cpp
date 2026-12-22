// versus_esb_build_link.cpp -- the functions the soft body actors call to build their bodies
//
// Context for the link, never a unit of its own. Each comment gives the address of the recorded
// body in retail.
#include "versus_esb_actor_types.h"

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
#pragma auto_inline(on)
