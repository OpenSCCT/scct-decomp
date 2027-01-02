// soldier_views.h -- methods of ABaseSoldier and its controller that their shared headers do not declare
#ifndef CAMPAIGN_GAME_AI_SOLDIER_VIEWS_H
#define CAMPAIGN_GAME_AI_SOLDIER_VIEWS_H

#include "ai_controller.h"
#include "base_soldier.h"

// VIEW: part of ABaseSoldier, to be joined with base_soldier.h
// It adds no members. The names of the methods are invented where no script native has them.
class ABaseSoldierView : public ABaseSoldier {
public:
    // 0x430e0
    void ForgetCorner();
    // 0x43170
    UBOOL CanHandleChokeDoor(AEBaseDoor *Door);
    // 0x437c0
    void PollWaitPartner(FFrame &Stack, void *const Result);
    // 0x443e0
    void GetPeekView(FVector &Place, FVector &Direction);
    // 0x44af0
    UBOOL SwitchWithOtherEnemy(AEPawn *OtherEnemy);
    // 0x44ca0
    UBOOL IsEnemyRoomFrom(FVector Place);
    // 0x2d4c0: a method of ABasePattern or ABaseCivilian
    void GetCornerDistance(const FVector &EdgeDir, const FVector &TargetDir, FLOAT &Distance, UBOOL bMoving,
        UBOOL bUnknown5);
    // 0x47410
    UBOOL IsCornerVertexUsable(INT Index);
    // 0x47520
    UBOOL FindCoverEvent(INT Vertex, INT &EventIdx);
    // 0x478a0
    UBOOL AreEnemiesLost();
    // 0x46860
    void FindOpening(const FVector &HitLoc, const FVector &KnownLoc, INT &HitZone, INT &KnownZone, FVector &Opening,
        FLOAT &Distance, INT &Unknown7);
    // 0x48960
    void UpdateChokeZone(INT EnemyIdx);
    // 0x48a70
    void FindOtherEnemy();
    // 0x49220
    UBOOL IsHitNearEnemyRoom(FVector Place);
    // 0x53b50
    void RestartCornerSearch();
    // 0x53c00
    INT CountContoursTo(FVector Place, INT Unused);
    // 0x53cd0
    FLOAT GetGroupCornerDistance();
};

// VIEW: part of AEAIController, to be joined with ai_controller.h
class AEAIControllerView : public AEAIController {
public:
    // 0x29e450; the name is invented
    INT GetEnemyInfoIndex(AActor *EnemyPawn);
};

// VIEW: part of ANavMeshActor, to be joined with navigation/nav_mesh_actor.h
class ANavMeshActorView : public AActor {
public:
    BYTE unk_2b4[0x98];
    class UENavMesh *NavMesh;       // 0x34c
};

#endif // CAMPAIGN_GAME_AI_SOLDIER_VIEWS_H
