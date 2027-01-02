// attachment_places.cpp -- USkeletalMesh: the actors that hang on its tags
#include "skeletal_views.h"
#include "../actor/actor.h"
#include "../level/check_result.h"
#include "../level/level.h"

// USkeletalMesh::GetAttachmentCoords: where an actor on a tag goes. Each actor has two places for it. The name is invented.
void USkeletalMesh::GetAttachmentCoords(AActor *Attachment, const FCoords &RootCoords, const FCoords &Pivot,
                                        const FCoords &Place, FCoords &Result, BYTE bAttachmentPlace)
{
    FCoords Coords = Place.ApplyPivot(Pivot);
    FVector Offset;
    FCoords Turn;
    if (!bAttachmentPlace) {
        Offset = Attachment->RelativeLocation.TransformVectorBy(Coords);
        Turn = GMath.UnitCoords / Attachment->RelativeRotation;
    } else {
        Offset = Attachment->AttachmentRelPos.TransformVectorBy(Coords);
        Turn = GMath.UnitCoords / Attachment->AttachmentRelRot;
    }
    Coords.Origin += Offset;
    FCoords Moved = Coords * RootCoords;
    Coords *= Turn;
    Result = Coords.Transpose() * RootCoords;
    Result.Origin = Moved.Origin;
}

// USkeletalMesh::MoveAttachment: puts an actor on a tag, on its way from the one that it had before. The name is invented.
UBOOL USkeletalMesh::MoveAttachment(AActor *Owner, AActor *Attachment, FName Tag, BYTE bAttachmentPlace)
{
    MeshGetInstance(Owner);
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Owner->MeshInstance;
    if (Tag != NAME_None) {
        FCoords Pivot;
        FCoords Place;
        if (GetTagCoords(Tag, Instance, Pivot, Place)) {
            FCoords Coords;
            GetAttachmentCoords(Attachment, Instance->RootCoords, Pivot, Place, Coords, bAttachmentPlace);
            FRotator Rotation = Coords.OrthoRotation();
            FVector Location = Coords.Origin;
            FName PrevTag = NAME_None;
            FLOAT Alpha = 0.f;
            FLOAT Speed = 0.f;
            Attachment->GetPrevAttachTag(PrevTag, Alpha, Speed);
            if (Alpha > 0.f && PrevTag != NAME_None) {
                FCoords PrevPivot;
                FCoords PrevPlace;
                if (GetTagCoords(PrevTag, Instance, PrevPivot, PrevPlace)) {
                    FCoords PrevCoords;
                    GetAttachmentCoords(Attachment, Instance->RootCoords, PrevPivot, PrevPlace, PrevCoords, bAttachmentPlace);
                    FRotator PrevRotation = PrevCoords.OrthoRotation();
                    FVector PrevLocation = PrevCoords.Origin;
                    Location = PrevLocation * Alpha + Location * (1.f - Alpha);
                    Rotation = InterpolateRotator(Alpha, PrevRotation, Rotation);
                    Alpha -= Speed * Instance->AimDeltaTime;
                Attachment->SetPrevAttachAlpha(Alpha);
                }
            }
            FCheckResult Hit(1.f);
            Attachment->XLevel->MoveActor(Attachment, Location - Attachment->Location, Rotation, Hit, 0, 1, 1, 1);
            return 1;
        }
        if (Instance->BoneCoords.Num() <= 0)
            return 1;
    }
    return 0;
}
