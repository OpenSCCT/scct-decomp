// camera_check_result_link.cpp -- the check result constructor, linked in as context for
// the player camera
//
// Its own source is recorded from collision/check_result.cpp; this is the same body against the
// camera's declarations.
#include "level.h"

// FCheckResult::FCheckResult (retail 0x927b0)
FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : FIteratorActorList(InNext, 0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), unk_34(0)
{
}
