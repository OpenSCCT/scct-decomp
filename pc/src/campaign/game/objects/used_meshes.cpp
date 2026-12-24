// used_meshes.cpp -- CollectStaticMeshes of the objects that keep meshes beside their own
#include "gameplay_object.h"
#include "swinging_door.h"
#include "key_pad.h"
#include "elevator_panel.h"
#include "med_kit.h"
#include "base_cam.h"
#include "ifv_tank.h"
#include "part_meshes.h"

// AEGameplayObject::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the
// meshes that the object changes to.
UBOOL AEGameplayObject::CollectStaticMeshes(TArray<UStaticMesh *> &Meshes,
    const FZoneBits *_zonebits)
{
    if (AActor::CollectStaticMeshes(Meshes, _zonebits)) {
        for (INT i = 0; i < DamagedMeshes.Num(); i++) {
            FDamagedMesh *Damaged = &DamagedMeshes(i);
            if (Damaged->StaticMesh && Damaged->StaticMesh->unk_1d0) {
                UStaticMesh *Used = Damaged->StaticMesh;
                Meshes.AddUniqueItem(Used);
            }
        }
        return 1;
    }
    return 0;
}

// AESwingingDoor::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the meshes
// that the object changes to.
UBOOL AESwingingDoor::CollectStaticMeshes(TArray<UStaticMesh *> &Meshes, const FZoneBits *_zonebits)
{
    if (AEBaseDoor::CollectStaticMeshes(Meshes, _zonebits)) {
        AddUsedMesh(HandleMesh, Meshes);
        AddUsedMesh(PrimDockMesh, Meshes);
        AddUsedMesh(SecDockMesh, Meshes);
        return 1;
    }
    return 0;
}

// AEKeyPad::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the meshes that
// the object changes to.
UBOOL AEKeyPad::CollectStaticMeshes(TArray<UStaticMesh *> &Meshes, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectStaticMeshes(Meshes, _zonebits)) {
        AddUsedMesh(HighResMesh, Meshes);
        AddUsedMesh(HighResDockMesh, Meshes);
        AddUsedMesh(DeniedMesh, Meshes);
        AddUsedMesh(GrantedMesh, Meshes);
        for (INT i = 0; i < LowResButtonMeshes.Num(); i++)
            AddUsedMesh(LowResButtonMeshes(i), Meshes);
        for (INT j = 0; j < HighResButtonMeshes.Num(); j++)
            AddUsedMesh(HighResButtonMeshes(j), Meshes);
        for (INT k = 0; k < HighResTextMeshes.Num(); k++)
            AddUsedMesh(HighResTextMeshes(k), Meshes);
        return 1;
    }
    return 0;
}

// AEElevatorPanel::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the meshes
// that the object changes to.
UBOOL AEElevatorPanel::CollectStaticMeshes(TArray<UStaticMesh *> &Meshes,
    const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectStaticMeshes(Meshes, _zonebits)) {
        AddUsedMesh(HighResMesh, Meshes);
        return 1;
    }
    return 0;
}

// AEMedKit::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the meshes that
// the object changes to.
UBOOL AEMedKit::CollectStaticMeshes(TArray<UStaticMesh *> &Meshes, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectStaticMeshes(Meshes, _zonebits)) {
        AddUsedMesh(DoorMesh, Meshes);
        for (INT i = 0; i < MedInfos.Num(); i++)
            AEGameplayObject::CollectStaticMeshes(MedInfos(i), Meshes);
        return 1;
    }
    return 0;
}

// AEBaseCam::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the meshes that
// the object changes to.
UBOOL AEBaseCam::CollectStaticMeshes(TArray<UStaticMesh *> &Meshes, const FZoneBits *_zonebits)
{
    if (AESensor::CollectStaticMeshes(Meshes, _zonebits)) {
        AddUsedMesh(IRConeMesh, Meshes);
        return 1;
    }
    return 0;
}

// AEIFVTank::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the meshes that
// the object changes to.
UBOOL AEIFVTank::CollectStaticMeshes(TArray<UStaticMesh *> &Meshes, const FZoneBits *_zonebits)
{
    if (AEBaseTurret::CollectStaticMeshes(Meshes, _zonebits)) {
        AEGameplayObject::CollectStaticMeshes(HatchInfo, Meshes);
        AEGameplayObject::CollectStaticMeshes(CannonInfo, Meshes);
        return 1;
    }
    return 0;
}
