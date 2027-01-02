// mope_cleaning.cpp -- AEMope: the mop that wipes the dirt off a floor
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../materials/material.h"
#include "mope.h"

// VIEW: UCleanerShader, a material with brush strokes on it.
class UCleanerShader : public UMaterial {
public:
    // Adds a stroke of the brush at a place of the texture (0x129fb0). The name is invented.
    void AddBrush(INT Brush, FLOAT U, FLOAT V, FLOAT Strength);
};

// AEMope::CollectTextures: overrides the virtual function in slot 142. Adds the shader that the mop cleans.
UBOOL AEMope::CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectTextures(tex, _zonebits)) {
        if (dirtyFloorMaterial)
            dirtyFloorMaterial->CollectStreamedTextures(tex);
        return 1;
    }
    return 0;
}

// AEMope::Tick: overrides the virtual function in slot 44. Wipes the floor below the mop when it has the dirty
// material.
UBOOL AEMope::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, this, FVector(Location.X, Location.Y, Location.Z - 50.0f),
                                FVector(Location.X, Location.Y, Location.Z + 50.0f), 0xa4, GDefaultVector);
    if (Hit.Time < 1.0f && dirtyFloorMaterial == Hit.Material && cleaner) {
        UModel *Model = XLevel->Model;
        FBspSurf &Surf = Model->Surfs(Model->Nodes(Hit.Item).iSurf);
        FMatrix Matrix = FCoords(Model->Points(Surf.pBase), Model->Vectors(Surf.unk_10), Model->Vectors(Surf.unk_14),
                                 Model->Vectors(Surf.unk_c)).Matrix();
        FVector Place = Matrix.TransformFPlane(FPlane(Hit.Location, 1.0f));
        Place.X = Place.X * 2048.0f / Hit.Material->MaterialUSize();
        Place.Y = Place.Y * 2048.0f / Hit.Material->MaterialVSize();
        cleaner->AddBrush(0, Place.X, Place.Y, 0);
    }
    return 1;
}
