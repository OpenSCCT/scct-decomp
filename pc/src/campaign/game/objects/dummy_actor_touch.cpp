// dummy_actor_touch.cpp -- AEDummyActor: what touches the stand-in of a pawn
// The names are those of the virtual functions of AActor that these methods replace.

#include "../pawn/echelon_pawn.h"
#include "dummy_actor.h"

// AEDummyActor::NotifyBump (0x2e96c0) -- a guard hears of the player who ran into his stand-in.
void AEDummyActor::NotifyBump(AActor *Other, INT Pill)
{
    AActor::NotifyBump(Other, Pill);
    if (Owner->bIsNPCPawn && Other->bIsPlayerPawn)
        Owner->NotifyBump(Other, Pill);
}

// AEDummyActor::ShouldBeTraceBy (0x2e9700) -- a guard who does nothing goes through the stand-in.
UPrimitive *AEDummyActor::ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit)
{
    if (SourceActor && SourceActor->bIsNPCPawn && ((AEPawn *)SourceActor)->bIsInert)
        return 0;
    return AActor::ShouldBeTraceBy(SourceActor, TraceFlags, bProjHit);
}
