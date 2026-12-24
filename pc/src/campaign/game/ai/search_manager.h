// search_manager.h -- UESearchManager, where a character looks for its enemy
#ifndef CAMPAIGN_GAME_AI_SEARCH_MANAGER_H
#define CAMPAIGN_GAME_AI_SEARCH_MANAGER_H

#include "../../object/object.h"

class AActor;
class AEAIController;
class AEInfoPoint;

// Echelon.ESearchManager.SetA: 0x24 bytes
struct FSetA {
    INT iIdx;
    INT iBorderIdx[2];
    FLOAT FlyDist;
    FLOAT WalkDist;
    FVector vClosestLoc;
    DWORD bVisionCheck : 1;
};

// Echelon.ESearchManager: 0xe4 bytes
class UESearchManager : public UObject {
public:
    AEAIController *AI;
    TArrayNoInit<AEInfoPoint *> SearchPointList;
    TArrayNoInit<FSetA> SelectedTriangles;
    TArrayNoInit<FSetA> VisionFailed;
    TArrayNoInit<FSetA> VisionSucceed;
    TArrayNoInit<FSetA> SortedFlyDist;
    TArrayNoInit<FVector> LastMoveLocations;
    INT CurrentStep;
    INT CurrentIndex;
    INT UnderIdx;
    INT NearestIdx;
    FVector UnderLoc;
    FVector NearestLoc;
    FLOAT NearestDist;
    FLOAT UnderDist;
    FLOAT EnemyWalkDist;
    INT EnemyTriIdx;
    DWORD bReachable : 1;
    DWORD bDebugMode : 1;
    FVector LastSearchLocation;
    FVector LastNormal;
    FVector EnemyLocation;
    DWORD bOutOfNavmesh : 1;
    DWORD bFirstTime : 1;
    DWORD bDirSearch : 1;
    FVector SearchDirection;

    DECLARE_LAZY_CLASS_IN(UESearchManager, L"Echelon")

    virtual ~UESearchManager() { ConditionalDestroy(); }

    void Update();
    void BuildSearchPointList(const FVector &StartPoint);
    void BuildSearchPointList(const FVector &StartPoint, const FVector &Direction);
    void ShowDebug(UBOOL bShowDebug);
    void InitManager(AEAIController *_AI);
    void InitSearchState();
    void InitSecondarySearchState();
    void InitSearchRequest();
    INT ReachableSearch(FVector &SearchLocation, AActor *Instigator, FVector &MoveLocation);
    INT UnReachableSearch(FVector &SearchLocation, AActor *Instigator, FVector &MoveLocation);
    INT UpdateSearch(FVector &SearchLocation, FVector &Normal, AActor *Instigator,
        FVector &MoveLocation);
    INT GetPrimarySearchPoint(FVector &SearchLocation, FVector &Normal, AActor *Instigator,
        FVector &MoveLocation);
    INT GetSecondarySearchPoint(FVector &MoveLocation, FVector &Direction, AEInfoPoint **infopoint);
    void UpdateSearchPoints(FVector CurrentPosition);
    void ApplySearchAccuracy(FVector &Dest, FLOAT &CurrentDist, TArray<FVector> &PathVect);
    void CheckRedundancy();
    UBOOL CheckCircularPattern();
};

#endif // CAMPAIGN_GAME_AI_SEARCH_MANAGER_H
