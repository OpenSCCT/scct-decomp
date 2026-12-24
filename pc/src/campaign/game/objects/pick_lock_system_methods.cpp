// pick_lock_system_methods.cpp -- AEPickLockSystem: the lock that the player picks
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../interactions/pick_lock_interaction.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "dual_lock.h"
#include "hand_cuffs.h"
#include "pick_lock_system.h"
#include "swinging_door.h"
#include "trap_mover.h"

// AEPickLockSystem::CreatePart: binds one part to its bone and makes it when it is missing.
void AEPickLockSystem::CreatePart(FstLockPickMeshBone *link, UBOOL bSetMesh)
{
    if (!link->Object)
        link->Object = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    link->Object->SetCollision(0);
    link->Object->SetStaticMesh(bSetMesh ? link->Mesh : 0);
    link->Object->bCheckSum = 0;
    AttachToBone(link->Object, link->Bone);
}

// AEPickLockSystem::PostBeginPlay: overrides the virtual function in slot 81. Makes the parts.
void AEPickLockSystem::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    for (INT i = 0; i < LinkedParts.Num(); i++)
        CreatePart(&LinkedParts(i), 1);
}

// AEPickLockSystem::Init: starts to work on the lock of a door, a trap or handcuffs.
void AEPickLockSystem::Init(AEPlayerController *instigator, const AActor *object,
    const FstPickLockInfo &info,
    UBOOL bTelemetric)
{
    PickLocker = instigator;
    PickLocker->Interaction = Interaction;
    PickLockSetting = info;
    CurrentPin = 5;
    bUseTelemetric = bTelemetric;
    CreatePart(&TelemetricBase, bUseTelemetric);
    TelemetricBase.Object->HeatIntensity = 0.7f;
    TelemetricBase.Object->bElectricObject = 1;
    CreatePart(&TelemetricFemale, bUseTelemetric);
    TelemetricFemale.Object->HeatIntensity = 0.7f;
    TelemetricFemale.Object->bElectricObject = 1;
    AEPickLockInteraction *Picking = Cast<AEPickLockInteraction>(Interaction);
    if (object->bIsDoor)
        Picking->PickedDoor = (AESwingingDoor *)object;
    else if (object->bIsTrapMover)
        Picking->PickedTrap = (AETrapMover *)object;
    else if (object->IsA(AEHandCuffs::StaticClass()))
        Picking->PickedCuffs = (AEHandCuffs *)object;
    else if (object->IsA(AEDualLock::StaticClass()))
        Picking->PickedDualLock = (AEDualLock *)object;
    PickLocker->Pawn->PlayActorSound(StartLockPick, 3, 0, 0, 0, 0);
}
