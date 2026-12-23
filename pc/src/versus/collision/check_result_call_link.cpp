// check_result_call_link.cpp -- the check result constructor kept out of line, linked in as
// context
//
// The body is that of the recorded unit in collision/check_result.cpp. It is kept out of line here,
// because retail calls it from the pawn movement functions these links build. Never a unit.
#include "../game/pawn/pawn_physics_layout.h"

__declspec(noinline) FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0), Time(InTime),
      Item(-1), Material(0), bNonBlocking(0)
{
}
