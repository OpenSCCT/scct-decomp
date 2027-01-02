// conveyor_objects.cpp -- AEConveyor: switches the belt and puts objects on it
#include "../../engine/editor_globals.h"
#include "../../level/level.h"
#include "conveyor_belt.h"
#include "conveyor_nav_mesh.h"

// AEConveyor::PostLoad: overrides the virtual function in slot 24. The mesh of the belt needs no close check.
void AEConveyor::PostLoad()
{
    if (GIsEditor && AssociatedNavMesh)
        AssociatedNavMesh->bIntenseVerification = 0;
    AEGameplayObject::PostLoad();
}

// AEConveyor::SetPower: overrides the virtual function in slot 174. Chooses the state that belongs to the power.
void AEConveyor::SetPower(UBOOL bOn, APawn *pawnInstigator)
{
    static FName s_On(L"s_On", FNAME_Intrinsic);
    static FName s_Off(L"s_Off", FNAME_Intrinsic);
    AEGameplayObject::SetPower(bOn, pawnInstigator);
    if (bOn)
        GotoState(s_On, 0);
    else
        GotoState(s_Off, 0);
}

// AEConveyor::AttachActor (0x341dd0): puts an actor on the belt, or under it for a belt below the ceiling.
UBOOL AEConveyor::AttachActor(AActor *poActor)
{
    FCheckResult Hit(1.0f);
    UMaterial *Material = 0;
    if (poActor) {
        FVector Place;
        FVector Normal;
        if (!bCeilingSystem)
            Place = FVector(0, 0, -1000.0f);
        else
            Place = FVector(0, 0, 1000.0f);
        AActor *Belt = poActor->TraceCheck(Place, Normal, Location + Place, Location,
            FVector(poActor->CollisionRadius, poActor->CollisionRadius, poActor->CollisionHeight), &Material,
            ETT_AsPlayer, 1);
        if (!Belt)
            return 0;
        GetLevel()->FarMoveActor(poActor, Place);
        GetLevel()->MoveActor(poActor, GDefaultVector, poActor->Rotation, Hit);
        poActor->SetBase(Belt, FVector(0, 0, 1), 1);
    }
    return 1;
}

// AEConveyor::CheckAndSpawnBox (0x3425a0): puts the next object on the belt when its time has come.
UBOOL AEConveyor::CheckAndSpawnBox()
{
    if (iNbSpawned < iNbBoxesToSpawn && iNbSpawned * SpawnDelay < XLevel->TimeSeconds - fInitTime && SpawnClass) {
        AttachActor(GetLevel()->SpawnActor(SpawnClass, NAME_None, Location, Rotation, 0, 0, 0, this));
        iNbSpawned++;
    }
    return 1;
}

// AEConveyor::InitialSetup (0x342660): puts the objects on the belt that lie there from the start.
UBOOL AEConveyor::InitialSetup()
{
    for (INT i = 0; i < InitialObjects.Num(); i++)
        AttachActor(InitialObjects(i));
    return 1;
}
