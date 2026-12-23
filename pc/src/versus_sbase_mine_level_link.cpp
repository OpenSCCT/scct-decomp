// versus_sbase_mine_level_link.cpp -- link context for ASMineProx::Explosion
//
// Never a unit of its own and not a reconstruction. The bodies tell the link which registers the
// level's functions take their arguments in and what their callers may assume.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_mission_types.h"

UBOOL LineTouches(AActor *Actor, FLOAT Length, DWORD TraceFlags);

// ULevel::SingleLineCheck (retail 0x11d200)
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    Hit.Actor = SourceActor;
    Hit.Location = End;
    Hit.Normal = Start;
    Hit.Time = Extent.X;
    Hit.Item = 0;
    Hit.Material = 0;
    Hit.Primitive = 0;
    return LineTouches(SourceActor, End.X, TraceFlags);
}
