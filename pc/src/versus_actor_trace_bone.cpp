// versus_actor_trace_bone.cpp -- AActor::TraceBone
#include "versus_player_cam_level.h"

FLOAT PointSegmentDist_52270(const FVector &Start, const FVector &Point, const FVector &End);

// Trace flags of the engine's line checks. Names invented.
enum {
    TRACE_BoneWorld    = 0x40097,
    TRACE_BoneActors   = 0x20000,
    TRACE_BoneMaterial = 0x1000
};

// Engine.Primitive; only the slot used below is named.
class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);
};

// AActor::TraceBone: the closest thing a line hits: the level, or the bones of an actor near the
// line that this actor does not belong to
FCheckResult AActor::TraceBone(FVector TraceEnd, FVector TraceStart, bool bTraceActors,
                               bool bGetMaterial)
{
    DWORD TraceFlags = TRACE_BoneWorld;
    if (bTraceActors)
        TraceFlags |= TRACE_BoneActors;
    if (bGetMaterial)
        TraceFlags |= TRACE_BoneMaterial;
    FCheckResult Hit(1.0f);
    XLevel->SingleLineCheck(Hit, this, TraceEnd, TraceStart, TraceFlags, GMath_Zero);
    for (INT i = 0; i < XLevel->BoneActors.Num(); i++) {
        AActor *Other = XLevel->BoneActors(i);
        if (Other && Other != this && !IsOwnedBy(Other)
            && PointSegmentDist_52270(TraceStart, Other->Location, TraceEnd)
                   < Other->CollisionHeight * 3.0) {
            FCheckResult ActorHit(1.0f);
            if (!Other->GetPrimitive()->LineCheck(ActorHit, Other, TraceEnd, TraceStart,
                                                  GMath_Zero, 0, TraceFlags)
                && (ActorHit.Location - TraceStart).Size() < (Hit.Location - TraceStart).Size())
                Hit = ActorHit;
        }
    }
    return Hit;
}

// Scaffolding for the link, not part of the unit.
void Driver_TraceBone(AActor **Actors, FVector *V, FCheckResult *Results, bool *Flags)
{
    Results[0] = Actors[0]->TraceBone(V[0], V[1], Flags[0], Flags[1]);
    Results[1] = Actors[1]->TraceBone(V[2], V[3], Flags[2], Flags[3]);
}
