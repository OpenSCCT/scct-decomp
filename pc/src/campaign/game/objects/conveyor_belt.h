// conveyor_belt.h -- AEConveyor
//
// VIEW: AEConveyor, to be joined with conveyor.h: the same class. No compiler accepts that header, because it declares
// UBOOL as a class.
#ifndef CAMPAIGN_GAME_OBJECTS_CONVEYOR_BELT_H
#define CAMPAIGN_GAME_OBJECTS_CONVEYOR_BELT_H

#include "gameplay_object.h"

class UClass;
class AActor;
class ANavMeshActor;
class APawn;
class AStaticMeshActor;

// EchelonIngredient.EConveyor.PREV_TRI_CACHE: 0x8 bytes
struct FPREV_TRI_CACHE {
    INT iTri;
    INT iPrev;
};

// EchelonIngredient.EConveyor: 0x464 bytes, 180 virtual functions
class AEConveyor : public AEGameplayObject {
public:
    FLOAT FSpeed;
    ANavMeshActor *AssociatedNavMesh;
    INT iNbBoxesToSpawn;
    FLOAT SpawnDelay;
    INT iCacheIndex;
    UClass *SpawnClass;  // class<Engine.Actor>
    FPREV_TRI_CACHE iPrevTriCache[4];
    FLOAT fInitTime;
    INT iNbSpawned;
    DWORD bCeilingSystem : 1;
    DWORD bInitialized : 1;
    DWORD bMovePawns : 1;
    TArrayNoInit<AActor *> InitialObjects;
    TArrayNoInit<AStaticMeshActor *> OnMeshes;
    TArrayNoInit<AStaticMeshActor *> OffMeshes;

    virtual ~AEConveyor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void SetPower(UBOOL bOn, APawn *pawnInstigator);

    UBOOL GetPreviousTriangle(INT iCurrentTriangle, INT *piPrevTri);
    UBOOL GetNextTriangle(INT iCurrentTriangle, INT *piNextTri);
    UBOOL GetPreviousTriangleLinear(INT iCurrentTriangle, INT *piPrevTri);
    UBOOL GetSpeedDirection(FVector *poLocation, FVector *poSpeed, FVector *poRotation);
    UBOOL FindPrevCache(INT iTri, INT *piResult);
    UBOOL AddPrevCache(INT iTri, INT iResult);
    UBOOL CheckAndSpawnBox();
    UBOOL InitialSetup();
    UBOOL AttachActor(AActor *poActor);
    UBOOL IsInCircularPart(INT iTri, UBOOL *pbResult);

    DECLARE_LAZY_CLASS_IN(AEConveyor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CONVEYOR_BELT_H
