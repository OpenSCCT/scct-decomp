// versus_actor_physics_inlines.h -- small functions of versus_actor_physics_layout.h that most of the
// movement code expands in place
//
// Retail also keeps an ordinary copy of each (0x40570, 0x405a0, 0x407a0, 0x927b0) for the callers
// that do not expand them. A source that calls those copies leaves this header out.
#include "versus_core_math.h"

#ifndef VERSUS_ACTOR_PHYSICS_INLINES_H
#define VERSUS_ACTOR_PHYSICS_INLINES_H

#include "versus_actor_physics_layout.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }

inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

#endif // VERSUS_ACTOR_PHYSICS_INLINES_H
