// ai_controller_action_views.h -- what the sources of the characters' actions need beside ai_controller.h
#ifndef CAMPAIGN_GAME_AI_AI_CONTROLLER_ACTION_VIEWS_H
#define CAMPAIGN_GAME_AI_AI_CONTROLLER_ACTION_VIEWS_H

#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "pattern.h"

class USkeletalMeshInstance;

// VIEW: part of AEPawn, to be joined with ../pawn/echelon_pawn.h
class AEPawnPoseView : public AEPawn {
public:
    void UpdateRelaxPose(USkeletalMeshInstance *Instance);                                          // 0x27ff90
};

// VIEW: part of AEAIController, to be joined with ai_controller.h. Names without a script native of the same name are
// invented.
class AEAIControllerView : public AEAIController {
public:
    // Whether the pattern says that the character is stressed. Retail has it only inside its callers.
    UBOOL IsPatternStressed() { return Pattern ? Pattern->IsStressed() : 0; }

    UBOOL IsFocusValid();                                                                           // 0x29f430
    UBOOL WillPassPlace(FVector Place, const FVector &Way, AEPawn *Mover);                          // 0x2a0e40
    UBOOL IsInDoorway(AEPawn *Other, AEBaseDoor *Door);                                             // 0x2a1140
    UBOOL ReachChair(FVector Place, AEFurniture *Furniture);                                        // 0x2a1c90
    UBOOL ReachBed(FVector Place, AEFurniture *Furniture);                                          // 0x2a1ff0
    UBOOL FindSpecialTriangle(INT &TriangleIdx, INT &PathIndex);                                    // 0x2a4120
    INT AvoidObjects(FVector &From, FVector &To, FVector &Point, INT &Count, UBOOL bLeft,           // 0x2a7ff0
        AActor *Avoided, INT Depth, FTangeantInfo *Other);
    INT AvoidOnSide(FVector &Point, FVector &From, FVector &To, INT &Count, UBOOL bLeft);           // 0x2a9130
    UBOOL LeaveFurniture(FVector Place, AEFurniture *Furniture);                                    // 0x2a9350
    UBOOL GetSpecialEdge(FVector &Point, FLOAT &Distance, const FVector &Place);                    // 0x2a9e80
    FLOAT GetPathLength(const FVector &From, const FVector &To, TArray<INT> &Path,                  // 0x2a9f50
        TArray<FVector> &Points, UBOOL bUnknown);
    UBOOL Wait(FVector FocusPlace, UBOOL bUnknown2, FName AnimName, UBOOL bUnknown4,                // 0x2abcb0
        FVector TurnTo, INT iUnknown6, INT iUnknown7);
    UBOOL GoToDoorOpener(FVector &Destination);                                                     // 0x2ace30
    void Shoot(AActor *Target, INT Mode, UBOOL bUnknown3, UBOOL bUnknown4, UBOOL bUnknown5,         // 0x2adbe0
        UBOOL bUnknown6);
    FLOAT GoalDistanceOnPath();                                                                     // 0x2aed80
    UBOOL UseMachinery(UEGoal *Goal);                                                               // 0x2b1640
    INT ChooseSideAround(FVector &Point, FVector &From, FVector &To);                               // 0x2b2a30
    INT StartPatrol(UEGoal *Goal);                                                                  // 0x2b4100
    void ChoosePatrolPoint(UEGoal *Goal, INT Index, UBOOL bUnknown);                                // 0x2a6400
    void UpdateFocus(UBOOL bMayUseGun);                                                             // 0x2b4310
    UBOOL ChooseFocusPoint(FVector &Focus, UBOOL bUnknown);                                         // 0x2a6b60
    void LookAhead(FVector &Focus);                                                                 // 0x29f7a0
    UBOOL StartDoor(INT TriangleA, INT TriangleB, FVector Place, UBOOL &bUsesDoor);                 // 0x2b3300
    UBOOL FindDoor(FVector &Place, UBOOL &bUnknown);                                                // 0x2b1e10
    INT RateVisibility(AEPawn *EnemyPawn, const FVector &From, const FVector &Place,                // 0x2b2210
        INT EnemyIndex, FLOAT Attenuation);
    void LookForEnemy(INT EnemyIndex);                                                              // 0x2b3ef0
    UBOOL CheckEnemyBones(INT EnemyIndex);                                                          // 0x2b3b40
    void CheckMirrors(INT EnemyIndex);                                                              // 0x2b3750
    UBOOL FindMirrorPoint(FSMirror *Mirror);                                                        // 0x29cc40
    void GetPointsToSee(AEPawn *EnemyPawn, TArray<FVector> &Points);                                // 0x29a730
    UBOOL IsPlayerWalkingClose(INT EnemyIndex);                                                     // 0x29e5c0
    UBOOL IsGrabbing(AActor *Grabber, UBOOL bUnknown, INT EventType);                               // 0x29d4a0
    INT WaitForGoal(UEGoal *Goal);                                                                  // 0x2b8210
    INT FollowPatrol(UEGoal *Goal);                                                                 // 0x2b9c50
    INT PlayGoalAnim(UEGoal *Goal);                                                                 // 0x2af6d0
    INT MoveToGoal(UEGoal *Goal);                                                                   // 0x2ba5e0
    INT ShootAtGoal(UEGoal *Goal);                                                                  // 0x2b0fd0
    INT ThrowGoalGrenade(UEGoal *Goal);                                                             // 0x2aacd0
    void CloseDoorBehind(AEBaseDoor *Door);                                                         // 0x2a9a90
    virtual void GetTimerText(FString &Text);                                                       // 0x2ae940
    INT Move(FVector Destination, INT MoveFlag, UBOOL bUnknown3, UBOOL bUnknown4, UBOOL bUnknown5,   // 0x2b5470
        FLOAT TargetRatio, FVector Way, UBOOL bStop, UBOOL bUnknown9, UBOOL bUnknown10);
    INT MoveToPatrolPoint(UEGoal *Goal, const FVector &Focus);                                      // 0x2b9050
    UBOOL WaitForLockedTriangle(TArray<INT> &Path);                                                 // 0x2b7460
    UBOOL PassNarrowEdge(FVector EdgeA, FVector EdgeB);                                             // 0x2b2ed0
    INT FindJumpTarget();                                                                           // 0x2aeb20
    void AdvanceOnPatrol(UEGoal *Goal, FLOAT MinDistance);                                         // 0x2a67a0
    void RunGoal();                                                                                 // 0x2bb050
    void FindCloseControllers();                                                                    // 0x2bb1e0
    void CloseDoorInWay();                                                                          // 0x2b2cf0
    void LeaveCloseControllers();                                                                   // 0x2bc020
};

#endif // CAMPAIGN_GAME_AI_AI_CONTROLLER_ACTION_VIEWS_H
