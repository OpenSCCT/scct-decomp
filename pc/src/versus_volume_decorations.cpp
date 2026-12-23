// versus_volume_decorations.cpp -- the decorations a volume scatters inside itself
#define VERSUS_BOX_EXTENT_CALLED   // retail calls the copy out of line
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_volume_decorations.h"

struct FDecorationType {
    UStaticMesh *StaticMesh;            // 0x00
    FRange       Count;                 // 0x04
    FRange       DrawScale;             // 0x0c
    INT          bAlign;                // 0x14
    INT          bRandomPitch;          // 0x18
    INT          bRandomYaw;            // 0x1c
    INT          bRandomRoll;           // 0x20
};

class ADecorationList : public AActor {
public:
    TArray<FDecorationType> Decorations;    // 0x2f8
};

// Engine.Volume. The method name is invented.
class AVolume : public AActor {
public:
    void SpawnDecorations();

    BYTE             unk_2f8[0x368 - 0x2f8];
    ADecorationList *DecoList;          // 0x368
};

// The box around two transformed corners. The name is invented.
inline FBox TransformCorners(const FMatrix &M, const FBox &A, const FBox &B)
{
    return FBox(M.TransformFVector(A.Min), M.TransformFVector(B.Max));
}

// AVolume::SpawnDecorations
// Spawns a random number of each decoration at random places inside the volume, drops them to
// the ground and gives them a random turn and size.
void AVolume::SpawnDecorations()
{
    if (DecoList) {
        FMatrix Matrix;
        LocalToWorld(Matrix);
        FBox Box = TransformCorners(Matrix, Brush->GetRenderBoundingBox(0),
                                    Brush->GetRenderBoundingBox(0));
        FVector Extent = (Box.Max - Box.Min) * 0.5f;

        for (INT i = 0; i < DecoList->Decorations.Num(); i++) {
            FDecorationType *Type = &DecoList->Decorations(i);
            INT Count = (INT)Type->Count.GetRand();
            for (INT j = 0; j < Count; j++) {
                FVector Place;
                Place = TransformPoint(Matrix,
                    FVector(FRange(-Extent.X, Extent.X).GetRand(),
                           FRange(-Extent.Y, Extent.Y).GetRand(),
                           FRange(-Extent.Z, Extent.Z).GetRand()));
                ADecoVolumeObject *Deco = Cast<ADecoVolumeObject>(
                    (UObject *)GetLevel()->SpawnActor(&ADecoVolumeObject::PrivateStaticClass, 0,
                                                  Place, FRotator(0, 0, 0), 0, 0, 0, 0, 0));
                if (Deco) {
                    Deco->StaticMesh = Type->StaticMesh;
                    if (!GetLevel()->DropToFloor(Deco, Type->bAlign, this)) {
                        GetLevel()->DestroyActor(Deco, 0);
                    } else {
                        if (Type->bRandomPitch)
                            Deco->Rotation.Pitch += rand() % 65536;
                        if (Type->bRandomYaw)
                            Deco->Rotation.Yaw += rand() % 65536;
                        if (Type->bRandomRoll)
                            Deco->Rotation.Roll += rand() % 65536;
                        if (!Type->DrawScale.IsZero())
                            Deco->SetDrawScale(Type->DrawScale.GetRand());
                    }
                }
            }
        }
    }
}
