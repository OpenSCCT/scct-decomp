// level_trace_escape_link.cpp -- a body for ULevel::SingleLineCheck, linked in as context
//
// Not a reconstruction and never a unit. Like collision/level_trace_link.cpp it tells the link what
// a caller can rely on. Retail's function copies End but passes Start and Extent on by address, so
// a caller's copies of those two have to stay where they are.
#include "../game/pawn/pawn_physics_layout.h"

UBOOL LineTouches(AActor *Actor, FLOAT Length, DWORD TraceFlags);
void KeepPoint(const FVector *Point);

__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    KeepPoint(&Start);
    KeepPoint(&Extent);
    Hit.Actor = SourceActor;
    Hit.Location = End;
    Hit.Normal = Start;
    Hit.Time = Extent.X;
    Hit.Item = 0;
    Hit.Material = 0;
    Hit.Primitive = 0;
    return LineTouches(SourceActor, End.X, TraceFlags);
}
