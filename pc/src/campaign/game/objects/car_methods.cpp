// car_methods.cpp -- AECar: the parts of a car
#include "../../level/level.h"
#include "../../object/class.h"
#include "car.h"
#include "glass.h"
#include "part_meshes.h"

// AECar::CollectStaticMeshes: overrides the virtual function in slot 143. Adds the meshes of the
// parts.
UBOOL AECar::CollectStaticMeshes(TArray<UStaticMesh *> &sm, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectStaticMeshes(sm, _zonebits)) {
        AEGameplayObject::CollectStaticMeshes(FL_Wheel, sm);
        AEGameplayObject::CollectStaticMeshes(FR_Wheel, sm);
        AEGameplayObject::CollectStaticMeshes(RL_Wheel, sm);
        AEGameplayObject::CollectStaticMeshes(RR_Wheel, sm);
        AEGameplayObject::CollectStaticMeshes(FL_Door, sm);
        AEGameplayObject::CollectStaticMeshes(FR_Door, sm);
        AEGameplayObject::CollectStaticMeshes(RL_Door, sm);
        AEGameplayObject::CollectStaticMeshes(RR_Door, sm);
        AEGameplayObject::CollectStaticMeshes(Rear_Door, sm);
        AEGameplayObject::CollectStaticMeshes(FL_Window, sm);
        AEGameplayObject::CollectStaticMeshes(FR_Window, sm);
        AEGameplayObject::CollectStaticMeshes(RL_Window, sm);
        AEGameplayObject::CollectStaticMeshes(RR_Window, sm);
        AEGameplayObject::CollectStaticMeshes(Front_Window, sm);
        AEGameplayObject::CollectStaticMeshes(Rear_Window, sm);
        AEGameplayObject::CollectStaticMeshes(L_Mirror, sm);
        AEGameplayObject::CollectStaticMeshes(R_Mirror, sm);
        AEGameplayObject::CollectStaticMeshes(FL_Light, sm);
        AEGameplayObject::CollectStaticMeshes(FR_Light, sm);
        AEGameplayObject::CollectStaticMeshes(RL_Light, sm);
        AEGameplayObject::CollectStaticMeshes(RR_Light, sm);
        AEGameplayObject::CollectStaticMeshes(Hood, sm);
        for (INT i = 0; i < MoreParts.Num(); i++)
            AEGameplayObject::CollectStaticMeshes(MoreParts(i), sm);
        return 1;
    }
    return 0;
}

// AECar::UpdatePart: puts one part in its place and makes it when it is missing.
void AECar::UpdatePart(AEGameplayObject **part, const FsPartInfo &info, AEGameplayObject *partBase,
    UBOOL bGlass)
{
    if (partBase && info.PartMesh) {
        UClass *PartClass = bGlass ? AEGlass::StaticClass() : AEGameplayObject::StaticClass();
        if (!*part)
            *part = Cast<AEGameplayObject>(
                XLevel->SpawnActor(PartClass, NAME_None, GDefaultVector, FRotator(0, 0, 0)));
        (*part)->SetStaticMesh(info.PartMesh);
        (*part)->SetBase(partBase);
        (*part)->SetRelativeLocation(info.PartTranslation);
        (*part)->SetRelativeRotation(info.PartRotation);
    }
}

// AECar::PostScriptDestroyed: overrides the virtual function in slot 80. The parts go with the car.
void AECar::PostScriptDestroyed()
{
    AEGameplayObject::PostScriptDestroyed();
    if (goFL_Wheel)
        XLevel->DestroyActor(goFL_Wheel);
    if (goFR_Wheel)
        XLevel->DestroyActor(goFR_Wheel);
    if (goRL_Wheel)
        XLevel->DestroyActor(goRL_Wheel);
    if (goRR_Wheel)
        XLevel->DestroyActor(goRR_Wheel);
    if (goFL_Door)
        XLevel->DestroyActor(goFL_Door);
    if (goFR_Door)
        XLevel->DestroyActor(goFR_Door);
    if (goRL_Door)
        XLevel->DestroyActor(goRL_Door);
    if (goRR_Door)
        XLevel->DestroyActor(goRR_Door);
    if (goRear_Door)
        XLevel->DestroyActor(goRear_Door);
    if (goFL_Window)
        XLevel->DestroyActor(goFL_Window);
    if (goFR_Window)
        XLevel->DestroyActor(goFR_Window);
    if (goRL_Window)
        XLevel->DestroyActor(goRL_Window);
    if (goRR_Window)
        XLevel->DestroyActor(goRR_Window);
    if (goFront_Window)
        XLevel->DestroyActor(goFront_Window);
    if (goRear_Window)
        XLevel->DestroyActor(goRear_Window);
    if (goL_Mirror)
        XLevel->DestroyActor(goL_Mirror);
    if (goR_Mirror)
        XLevel->DestroyActor(goR_Mirror);
    if (goFL_Light)
        XLevel->DestroyActor(goFL_Light);
    if (goFR_Light)
        XLevel->DestroyActor(goFR_Light);
    if (goRL_Light)
        XLevel->DestroyActor(goRL_Light);
    if (goRR_Light)
        XLevel->DestroyActor(goRR_Light);
    if (goHood)
        XLevel->DestroyActor(goHood);
    for (INT i = 0; i < goMoreParts.Num(); i++)
        if (goMoreParts(i))
            XLevel->DestroyActor(goMoreParts(i));
    goMoreParts.Empty();
}

// AECar::RefreshAllParts: overrides the virtual function in slot 168. Makes the parts and puts them
// in place.
void AECar::RefreshAllParts()
{
    UpdatePart(&goFL_Wheel, FL_Wheel, this);
    UpdatePart(&goFR_Wheel, FR_Wheel, this);
    UpdatePart(&goRL_Wheel, RL_Wheel, this);
    UpdatePart(&goRR_Wheel, RR_Wheel, this);
    UpdatePart(&goFL_Door, FL_Door, this);
    UpdatePart(&goFR_Door, FR_Door, this);
    UpdatePart(&goRL_Door, RL_Door, this);
    UpdatePart(&goRR_Door, RR_Door, this);
    UpdatePart(&goRear_Door, Rear_Door, this);
    UpdatePart(&goFL_Window, FL_Window, goFL_Door, 1);
    UpdatePart(&goFR_Window, FR_Window, goFR_Door, 1);
    UpdatePart(&goRL_Window, RL_Window, goRL_Door, 1);
    UpdatePart(&goRR_Window, RR_Window, goRR_Door, 1);
    UpdatePart(&goFront_Window, Front_Window, this, 1);
    UpdatePart(&goRear_Window, Rear_Window, this, 1);
    UpdatePart(&goL_Mirror, L_Mirror, goFL_Door);
    UpdatePart(&goR_Mirror, R_Mirror, goFR_Door);
    UpdatePart(&goFL_Light, FL_Light, this);
    UpdatePart(&goFR_Light, FR_Light, this);
    UpdatePart(&goRL_Light, RL_Light, this);
    UpdatePart(&goRR_Light, RR_Light, this);
    UpdatePart(&goHood, Hood, this);
    for (INT i = 0; i < MoreParts.Num(); i++) {
        FsPartInfo Info = MoreParts(i);
        if (goMoreParts.Num() < i + 1) {
            goMoreParts.Insert(i);
            goMoreParts(i) = 0;
        }
        UpdatePart(&goMoreParts(i), Info, this);
    }
}

// AECar::SelectLinked: overrides the virtual function in slot 27. Selects the parts with the car.
void AECar::SelectLinked(TArray<AActor *> &LinkedActors)
{
    AEGameplayObject::SelectLinked(LinkedActors);
    LinkedActors.AddUniqueItem(goFL_Wheel);
    LinkedActors.AddUniqueItem(goFR_Wheel);
    LinkedActors.AddUniqueItem(goRL_Wheel);
    LinkedActors.AddUniqueItem(goRR_Wheel);
    LinkedActors.AddUniqueItem(goFL_Door);
    LinkedActors.AddUniqueItem(goFR_Door);
    LinkedActors.AddUniqueItem(goRL_Door);
    LinkedActors.AddUniqueItem(goRR_Door);
    LinkedActors.AddUniqueItem(goRear_Door);
    LinkedActors.AddUniqueItem(goFL_Window);
    LinkedActors.AddUniqueItem(goFR_Window);
    LinkedActors.AddUniqueItem(goRL_Window);
    LinkedActors.AddUniqueItem(goRR_Window);
    LinkedActors.AddUniqueItem(goFront_Window);
    LinkedActors.AddUniqueItem(goRear_Window);
    LinkedActors.AddUniqueItem(goL_Mirror);
    LinkedActors.AddUniqueItem(goR_Mirror);
    LinkedActors.AddUniqueItem(goFL_Light);
    LinkedActors.AddUniqueItem(goFR_Light);
    LinkedActors.AddUniqueItem(goRL_Light);
    LinkedActors.AddUniqueItem(goRR_Light);
    LinkedActors.AddUniqueItem(goHood);
    for (INT i = 0; i < goMoreParts.Num(); i++)
        LinkedActors.AddUniqueItem(goMoreParts(i));
}
