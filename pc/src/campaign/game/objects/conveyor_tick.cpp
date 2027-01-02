// conveyor_tick.cpp -- AEConveyor: moves what lies on the belt
#include "../../level/level.h"
#include "conveyor_belt.h"
#include "conveyor_nav_mesh.h"

// AEConveyor::Tick: overrides the virtual function in slot 44. Moves what is attached to the mesh of the belt.
UBOOL AEConveyor::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    FCheckResult Hit(1.0f);
    static FName s_Off(L"s_Off", FNAME_Intrinsic);
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (GetStateName() != s_Off && AssociatedNavMesh && AssociatedNavMesh->NavMesh) {
        if (!bInitialized) {
            InitialSetup();
            bInitialized = 1;
        }
        CheckAndSpawnBox();
        FRotator NewRotation;
        for (INT i = 0; i < AssociatedNavMesh->Attached.Num(); i++) {
            AActor *Object = AssociatedNavMesh->Attached(i);
            FVector Speed;
            FVector Up;
            if (Object && GetSpeedDirection(&Object->Location, &Speed, &Up)) {
                FVector Delta = Speed * (DeltaTime * FSpeed);
                if (!Object->bIsPawn) {
                    NewRotation = Object->Rotation;
                    NewRotation = FindSlopeRotation(Up, Object->Rotation);
                    NewRotation = InterpolateRotator(1.0f - (FLOAT)(DeltaTime * 10.0f), Object->Rotation,
                        NewRotation);
                } else if (bMovePawns)
                    NewRotation = Object->Rotation;
                if (!Object->bIsPawn || bMovePawns) {
                    FVector OldLocation = Object->Location;
                    XLevel->MoveActor(Object, Delta, NewRotation, Hit);
                    Object->VirtualSlot77(OldLocation, *(const FCoords *)&Object->Location);
                }
            }
        }
    }
    return 1;
}
