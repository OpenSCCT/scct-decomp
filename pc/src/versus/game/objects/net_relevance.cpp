// net_relevance.cpp -- which game play objects a client needs to hear about

#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "../hud/hud_layout.h"
#include "../../sound/sound_radius.h"

inline FLOAT Square(FLOAT Value) { return Value * Value; }

// ASBasicGamePlayObject::IsNetRelevantFor
UBOOL ASBasicGamePlayObject::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                              const FVector &SrcLocation)
{
    if (bAlwaysRelevant || this == Viewer || Viewer == Instigator || IsOwnedBy(Viewer)
        || IsOwnedBy(RealViewer))
        return 1;
    USound *Sound = AmbientSound;
    if (Sound
        && (Location - Viewer->Location).SizeSquared() < Square(GSoundRadiusScale * SoundRadius))
        return 1;
    if (Owner && Base == Owner && !bOnlyOwnerSee)
        return Base->IsNetRelevantFor(RealViewer, Viewer, SrcLocation);
    if ((bHidden || bOnlyOwnerSee) && !bBlockPlayers && !Sound)
        return 0;
    if ((Location - SrcLocation).SizeSquared()
            - Square(GetPrimitive()->GetRenderBoundingSphere(this).W) < 6250000.0f)
        return 1;
    return GetLevel()->Model->FastLineCheck(Location, SrcLocation) != 0;
}

// ASGamePlayObject::IsNetRelevantFor
UBOOL ASGamePlayObject::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                         const FVector &SrcLocation)
{
    if (bAlwaysRelevant || this == Viewer || Viewer == Instigator || IsOwnedBy(Viewer)
        || IsOwnedBy(RealViewer))
        return 1;
    USound *Sound = AmbientSound;
    if (Sound
        && (Location - Viewer->Location).SizeSquared() < Square(GSoundRadiusScale * SoundRadius))
        return 1;
    if (Owner && Base == Owner && !bOnlyOwnerSee)
        return Base->IsNetRelevantFor(RealViewer, Viewer, SrcLocation);
    if (bPickable && Base && AttachmentBone != NAME_None && Cast<USkeletalMesh>(Base->Mesh))
        return Base->IsNetRelevantFor(RealViewer, Viewer, SrcLocation);
    if ((bHidden || bOnlyOwnerSee) && !bBlockPlayers && !Sound)
        return 0;
    if ((Location - SrcLocation).SizeSquared()
            - Square(GetPrimitive()->GetRenderBoundingSphere(this).W) < 6250000.0f)
        return 1;
    return GetLevel()->Model->FastLineCheck(Location, SrcLocation) != 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NetRelevance(ASGamePlayObject *Object, APlayerController *RealViewer, AActor *Viewer,
                         const FVector &SrcLocation)
{
    UBOOL (ASBasicGamePlayObject::*Fn)(APlayerController *, AActor *, const FVector &)
        = &ASBasicGamePlayObject::IsNetRelevantFor;
    Escape(&Fn);
    Escape((void *)Object->ASGamePlayObject::IsNetRelevantFor(RealViewer, Viewer, SrcLocation));
    Escape((void *)Object->ASBasicGamePlayObject::IsNetRelevantFor(RealViewer, Viewer,
                                                                   SrcLocation));
}
