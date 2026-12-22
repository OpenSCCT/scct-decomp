// versus_anim_notify_effect.cpp -- the animation notify that spawns an effect actor
#include "versus_anim_notify_effect.h"

// UAnimNotify_Effect::Notify (0xc0770): spawns the effect at the bone or at the actor, then sets
// it up and attaches it to the bone when the notify asks for that.
void UAnimNotify_Effect::Notify(UMeshInstance *Instance, AActor *Owner)
{
    if (EffectClass) {
        FVector Location = Owner->Location;
        FRotator Rotation = Owner->Rotation;
        USkeletalMeshInstance *Skeletal = Cast<USkeletalMeshInstance>(Instance);
        if (Bone != NAME_None) {
            if (Skeletal && !Attach) {
                FCoords BoneCoords
                    = Skeletal->GetBoneCoords(Skeletal->FindBoneIndex(Bone), 0);
                FCoords ToWorld = BoneCoords.Inverse();
                Location = BoneCoords.Origin + OffsetLocation.TransformVectorBy(ToWorld);
                Rotation = (GMath.UnitCoords / OffsetRotation * ToWorld).OrthoRotation();
            }
        } else {
            FCoords ToWorld = GMath.UnitCoords * Owner->Rotation;
            Location = Location + OffsetLocation.TransformVectorBy(ToWorld);
            Rotation = (GMath.UnitCoords / OffsetRotation * ToWorld).OrthoRotation();
        }
        AActor *Effect = Owner->XLevel->SpawnActor(EffectClass, NAME_None, Location, Rotation,
                                                   0, 0, 0, Owner, 0);
        if (Effect) {
            if (Tag != NAME_None)
                Effect->Tag = Tag;
            Effect->DrawScale = DrawScale;
            Effect->DrawScale3D = DrawScale3D;
            if (Attach && Skeletal && Bone != NAME_None) {
                Owner->AttachToBone(Effect, Bone);
                Effect->RelativeLocation = OffsetLocation;
                Effect->RelativeRotation = OffsetRotation;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (UAnimNotify_Effect::*NotifyMethod)(UMeshInstance *, AActor *);
void Driver_NotifyEffect(NotifyMethod *Methods)
{
    Methods[0] = &UAnimNotify_Effect::Notify;
}
