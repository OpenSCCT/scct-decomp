// versus_pawn_pipe_climb_level_link.cpp -- a body for ULevel::SingleLineCheck, linked in as context
//
// It tells the link what a caller of the retail function can rely on. Never a unit.
#include "versus_pawn_pipe_climb_layout.h"

void LineChecked(AActor *Actor, FVector End, const FVector *Start, const FVector *Extent);

// FAKEMATCH: the original is ULevel::SingleLineCheck, 0x11d200
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    LineChecked(SourceActor, End, &Start, &Extent);
    Hit.Actor = SourceActor;
    Hit.Location = End;
    Hit.Normal = Extent;
    Hit.Item = TraceFlags;
    Hit.Time = Start.X;
    return Hit.Time > 0.f;
}
