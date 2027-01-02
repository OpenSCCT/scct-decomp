// water_surface_actors.cpp -- the actors that place water in a level
#include "../actor/ocean_water_info.h"
#include "../core/array_archive.h"
#include "../materials/material.h"
#include "../math/app_math.h"
#include "water_grids.h"

// VIEW: AEOceanWaterInfo, to be joined with actor/ocean_water_info.h: its functions.
class AOceanWaterFunctions : public AEOceanWaterInfo {
public:
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits);
    FBox GetWaterBox() const;           // 0xab0c0, invented
    FSphere GetWaterSphere() const;     // 0xab170, invented
};

// AEOceanWaterInfo::CollectTextures: the textures of the water come along
UBOOL AOceanWaterFunctions::CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits)
{
    if (!AActor::CollectTextures(tex, _zonebits))
        return 0;
    if (WaterMaterial)
        ((UMaterial *)WaterMaterial)->CollectStreamedTextures(tex);
    return 1;
}

// AEOceanWaterInfo::GetWaterBox: what the water takes up around the actor, with the waves above it
FBox AOceanWaterFunctions::GetWaterBox() const
{
    return FBox(Location - FVector(WaterWidth, WaterHeight, 0.f),
                Location + FVector(WaterWidth, WaterHeight, WaveHeight));
}

// AEOceanWaterInfo::GetWaterSphere: the sphere around that box
FSphere AOceanWaterFunctions::GetWaterSphere() const
{
    return FSphere(Location, FVector(WaterWidth, WaterHeight, WaveHeight).Size());
}

// AEVirtualWaterPlane::AEVirtualWaterPlane: a plane of 10000 units with cells of 40
AEVirtualWaterPlane::AEVirtualWaterPlane()
    : bInitialized(0), bUpdated(0), bDrawn(0), PatchSizeX(0), PatchSizeY(0), PatchWidth(0),
      PatchHeight(0), fRadius(10000.f), fCellSize(40.f), vExtent(10000.f, 10000.f, 0.f), Primitive(0)
{
}

// AEInteractiveWaterInfo::AEInteractiveWaterInfo: water of 1000 units with cells of 50
AEInteractiveWaterInfo::AEInteractiveWaterInfo()
    : bInitialized(0), bUpdated(0), bDrawn(0), PatchSizeX(0), PatchSizeY(0), lTurbulanceFactor(1),
      fCurrentDeltaT(0.0333f), fTurbulanceAmplitude(1.f), fRadius(0.f), fRadiusCut(0.f),
      fDamping(1.f), fDampingOutsideRadius(100.f), fPerturbanceAmplitudeModifier(1.f),
      fPropagationSpeed(1.f), fCellSize(50.f), WaterWidth(1000.f), WaterHeight(1000.f),
      vExtent(1000.f, 1000.f, 0.f), Primitive(0)
{
}

// AEVirtualWaterPlane::GetPrimitive: the grid of the plane, made when it is asked for the first
// time
UPrimitive *AEVirtualWaterPlane::GetPrimitive(UBOOL StaticMeshCylinder)
{
    if (!Primitive)
        Primitive = new (this) UEVirtualWaterPrimitive(this);
    return Primitive;
}

// AEInteractiveWaterInfo::GetPrimitive: the grid of the water, made when it is asked for the first
// time
UPrimitive *AEInteractiveWaterInfo::GetPrimitive(UBOOL StaticMeshCylinder)
{
    if (!Primitive)
        Primitive = new (this) UEWaterPrimitive(this);
    return Primitive;
}

// AEInteractiveWaterInfo::PostEditChange: takes over the size and makes the grid anew
void AEInteractiveWaterInfo::PostEditChange()
{
    AActor::PostEditChange();
    vExtent = FVector(WaterWidth, WaterHeight, 0.f);
    if (Primitive)
        delete Primitive;
    Primitive = new (this) UEWaterPrimitive(this);
}

// AEInteractiveWaterInfo::PostLoad: the same after loading
void AEInteractiveWaterInfo::PostLoad()
{
    AActor::PostLoad();
    bStatic = 0;
    vExtent = FVector(WaterWidth, WaterHeight, 0.f);
    if (Primitive)
        delete Primitive;
    Primitive = new (this) UEWaterPrimitive(this);
}

// AEInteractiveWaterInfo::Serialize: the same after reading or writing. Only an archive that does
// neither sees the squares and the grid.
void AEInteractiveWaterInfo::Serialize(FArchive &Ar)
{
    AActor::Serialize(Ar);
    if (!Ar.IsSaving() && !Ar.IsLoading()) {
        Ar << PatchGrid;
        Ar << Primitive;
    }
    vExtent = FVector(WaterWidth, WaterHeight, 0.f);
    if (Primitive)
        delete Primitive;
    Primitive = new (this) UEWaterPrimitive(this);
}
