// animated_object_methods.cpp -- AEAnimatedObject: an object that plays animations and carries
// other actors
#include "animated_object.h"

// AEAnimatedObject::PostBeginPlay: overrides the virtual function in slot 81. Binds the actors of
// the list.
void AEAnimatedObject::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    for (INT i = 0; i < AttachList.Num(); i++) {
        FsAttachedActorInfo &Info = AttachList(i);
        if (Info.AttachedActor) {
            Info.AttachedActor->SetBase(0);
            if (Info.AttachBone != NAME_None)
                AttachToBone(Info.AttachedActor, Info.AttachBone);
            else
                Info.AttachedActor->SetBase(this);
            Info.AttachedActor->SetRelativeLocation(Info.AttachRelativeLocation);
            Info.AttachedActor->SetRelativeRotation(Info.AttachRelativeRotation);
        }
    }
    if (bShowAfterFirstTrigger)
        bHidden = 1;
}

// AEAnimatedObject::PostPropEditChange: overrides the virtual function in slot 14. Binds the actors
// again.
void AEAnimatedObject::PostPropEditChange(FName ChangedProp)
{
    AActor::PostPropEditChange(ChangedProp);

    static FName AttachedActor(L"AttachedActor", FNAME_Intrinsic);
    static FName AttachBone(L"AttachBone", FNAME_Intrinsic);
    if (ChangedProp == AttachedActor || ChangedProp == AttachBone) {
        for (INT i = 0; i < AttachList.Num(); i++) {
            FsAttachedActorInfo &Info = AttachList(i);
            if (!Info.AttachedActor)
                break;
            Info.AttachedActor->SetBase(0);
            if (Info.AttachBone != NAME_None)
                AttachToBone(Info.AttachedActor, Info.AttachBone);
            else
                Info.AttachedActor->SetBase(this);
            Info.AttachedActor->SetRelativeLocation(Info.AttachRelativeLocation);
            Info.AttachedActor->SetRelativeRotation(Info.AttachRelativeRotation);
        }
    }
}
