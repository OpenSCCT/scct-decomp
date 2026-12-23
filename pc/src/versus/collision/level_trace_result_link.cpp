// level_trace_result_link.cpp -- a body for ULevel::SingleLineCheck (retail 0x11d200), linked
// as context
//
// Not a reconstruction and never a unit. It tells the link that SingleLineCheck passes the points on
// and may write any memory, while it does not keep the address of the result it fills in.
// collision/level_trace_users.cpp holds it to the ordinary member convention.
#include "../game/pawn/pawn_physics_layout.h"

UBOOL SingleLineCheckImpl(ULevel *Level, FCheckResult *Hit, AActor *SourceActor,
                          const FVector *End, const FVector *Start, DWORD TraceFlags,
                          const FVector *Extent);

__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    FCheckResult Result;
    Result.Time = Hit.Time;
    UBOOL bClear = SingleLineCheckImpl(this, &Result, SourceActor, &End, &Start, TraceFlags,
                                       &Extent);
    Hit = Result;
    return bClear;
}
