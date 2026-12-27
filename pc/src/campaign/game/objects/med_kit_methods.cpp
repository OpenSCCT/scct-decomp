// med_kit_methods.cpp -- AEMedKit: a cabinet with medicaments
#include "../../core/compiled_out_check.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../engine/rotation_component.h"
#include "med_kit.h"

// AEMedKit::PostBeginPlay: overrides the function of AEGameplayObject. Puts a medicament in the
// cabinet for each shot and closes it with the door.
void AEMedKit::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    for (INT i = 0; i < Shots; i++) {
        check(XLevel);
        AEGameplayObject *Medicament = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
        FsPartInfo &Info = MedInfos(i % MedInfos.Num());
        Medicament->SetStaticMesh(Info.PartMesh);
        Medicament->SetBase(this);
        Medicament->SetCollisionSize(3.0f, 3.0f, 0);
        Medicament->SetRelativeLocation(Info.PartTranslation);
        Medicament->SetRelativeRotation(Info.PartRotation);
        Medicament->bDamageable = 0;
        Medicaments.AddItem(Medicament);
    }
    check(DoorMesh);
    MyDoor = Cast<AEGameplayObject>(
        XLevel->SpawnActor(AEGameplayObject::StaticClass(), NAME_None, Location, Rotation));
    MyDoor->SetCollision(1);
    MyDoor->SetBase(this);
    MyDoor->SetRelativeLocation(FVector(0, -20.0f, 0));
    MyDoor->SetRelativeRotation(FRotator(0, 0, 0));
    MyDoor->SetStaticMesh(DoorMesh);
    MyDoor->bDamageable = 0;
    memcpy(MyDoor->PerPixelLightsList, PerPixelLightsList, sizeof(PerPixelLightsList));
}

// AEMedKit::TriggerDoor: lets the door turn until it is open or closed.
void AEMedKit::TriggerDoor(bool bOpen)
{
    if (!MyDoor->RotationComponent)
        MyDoor->RotationComponent =
            ConstructObject<URotationComponent>(URotationComponent::StaticClass(), GetOuter());
    MyDoor->RotationComponent->bRotateToDesired = 1;
    MyDoor->RotationComponent->RotationRate = FRotator(0, 50000, 0);
    MyDoor->RotationComponent->DesiredRotation = Rotation;
    if (bOpen)
        MyDoor->RotationComponent->DesiredRotation.Yaw -= 24575;
    MyDoor->SetPhysics(PHYS_Rotating, 0, FVector(0, 0, 1), 0);
}
