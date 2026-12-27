// pawn_net_relevant.cpp -- for which players a pawn is replicated
#include "../game/pawn/pawn_net_relevant.h"
#include "../sound/sound_radius.h"
#include "actor_owned.h"

inline FLOAT Square(FLOAT Value) { return Value * Value; }

// APawn::CacheNetRelevant: keeps the answer for a player until the level's time moves on. The name
// is invented. Its own unit is versus-vd-1304a0 (0x1304a0).
UBOOL APawn::CacheNetRelevant(UBOOL bRelevant, APlayerController *RealViewer, AActor *Viewer)
{
    bCachedRelevant = bRelevant;
    NetRelevancyTime = Level->TimeSeconds;
    LastRealViewer = RealViewer;
    LastViewer = Viewer;
    return bRelevant;
}

// APawn::IsNetRelevantFor: a pawn matters to a player who owns it, hears it, is near it, or has a
// free line to its center or its top.
UBOOL APawn::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                              const FVector &SrcLocation)
{
    if (NetRelevancyTime == Level->TimeSeconds && RealViewer == LastRealViewer
        && Viewer == LastViewer)
        return bCachedRelevant;
    if (bAlwaysRelevant || IsOwnedBy(Viewer) || IsOwnedBy(RealViewer) || this == Viewer
        || Viewer == Instigator)
        return CacheNetRelevant(1, RealViewer, Viewer);
    USound *Sound = AmbientSound;
    if (Sound
        && (Location - Viewer->Location).SizeSquared() < Square(GSoundRadiusScale * SoundRadius))
        return CacheNetRelevant(1, RealViewer, Viewer);
    if ((bHidden || bOnlyOwnerSee) && !bBlockPlayers && !Sound)
        return CacheNetRelevant(0, RealViewer, Viewer);
    UPrimitive *Primitive = GetPrimitive();
    if ((Location - SrcLocation).Size() - Primitive->GetRenderBoundingSphere(this).W < 2500.0f) {
        return CacheNetRelevant(1, RealViewer, Viewer);
    } else {
        FVector Top = Location;
        Top.Z += CollisionHeight;
        if (GetLevel()->Model->FastLineCheck(Top, SrcLocation)
            || GetLevel()->Model->FastLineCheck(Location, SrcLocation))
            return CacheNetRelevant(1, RealViewer, Viewer);
        else
            return CacheNetRelevant(0, RealViewer, Viewer);
    }
}

// APlayerController::IsNetRelevantFor: a controller matters to its own player alone.
UBOOL APlayerController::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                          const FVector &SrcLocation)
{
    return this == RealViewer;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PawnNetRelevant(APawn *Pawn, APlayerController *RealViewer, AActor *Viewer,
                            const FVector &SrcLocation)
{
    UBOOL (APawn::*Fn)(APlayerController *, AActor *, const FVector &) = &APawn::IsNetRelevantFor;
    Escape(&Fn);
    Escape((void *)Pawn->APawn::IsNetRelevantFor(RealViewer, Viewer, SrcLocation));
}
