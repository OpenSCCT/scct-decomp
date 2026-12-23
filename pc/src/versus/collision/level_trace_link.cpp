// level_trace_link.cpp -- a body for ULevel::SingleLineCheck, linked in as context
//
// Not a reconstruction and never a unit. The body only tells the link what a caller of the retail
// function can rely on: it fills in the check result and does not keep the address of an argument.
// collision/level_trace_users.cpp holds it to the ordinary member convention.
#include "../game/pawn/pawn_physics_layout.h"

UBOOL LineTouches(AActor *Actor, FLOAT Length, DWORD TraceFlags);

// FAKEMATCH: the original is ULevel::SingleLineCheck (0x11d200). These statements are invented.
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
