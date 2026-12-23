// check_result_call_link.cpp -- the check result constructor kept out of line, linked in as
// context
//
// The body is that of collision/check_result.cpp.
#include "../game/pawn/pawn_physics_layout.h"

// FCheckResult::FCheckResult
__declspec(noinline) FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0), Time(InTime),
      Item(-1), Material(0), bNonBlocking(0)
{
}
