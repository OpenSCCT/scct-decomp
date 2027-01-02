// ai_pawn_transition_starts.cpp -- AEAIPawn: puts the commands of a movement between two ways of walking on the stack
#include <math.h>
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../math/core_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../ai/ai_controller.h"
#include "../ai/pattern.h"
#include "../ai/transition_controller.h"
#include "ai_pawn.h"

// Whether the pattern of a pawn is in an attack. The name is invented.
static inline UBOOL IsInAttack(const AEAIPawn *EPawn)
{
    return EPawn->AI->Pattern ? EPawn->AI->Pattern->bInAttack : 0;
}

// AEAIPawn::GetSwitchAnim: the animation in which two pawns change places, and its speed. The C++ block of the script
// class declares it.
void AEAIPawn::GetSwitchAnim(MoveFlags eCurrentMoveFlag, AEAIPawn *pOther, FLOAT &out_fRate, FName &out_Anim)
{
    UBOOL bAttack = 0;
    if (pOther)
        bAttack = IsInAttack(this) || IsInAttack(pOther);
    UBOOL bRun = eCurrentMoveFlag == MOVE_StandJog || eCurrentMoveFlag == MOVE_CombatFastJog;
    if ((HandItem == (AEGameplayObject *)CurrentWeapon && AI && AI->Pattern && AI->Pattern->IsStressed()) || bRun
        || bAttack)
        out_Anim = AWalkStGDSw;
    else
        out_Anim = AWalkStNmSw;
    if (bRun || bAttack)
        out_fRate = 1.5f;
    else
        out_fRate = 1.0f;
}

// AEAIPawn::PushTurnOnSpotCommands: a turn on the spot towards a direction. The C++ block of the script class declares
// it.
void AEAIPawn::PushTurnOnSpotCommands(AEAIPawn *EPawn, const FVector &vWantedDirection,
    const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag)
{
    UETransitionController *Controller = EPawn->AI->m_pTransitionController;
    UBOOL bRight = 0;
    FCoords Coords = FCoords(GMath.UnitCoords) /= EPawn->Rotation;
    FVector Local = vWantedDirection.TransformVectorBy(Coords);
    if (Local.Y > 0.0f)
        bRight = 1;
    Controller->PushAnimationCommand(vCurrentDirection, bRight ? eatTurnOnSpotRight : eatTurnOnSpotLeft, 1.0f, 0.0001f);
    Controller->m_CommandStack.Last().m_vVector2 = vWantedDirection;
    Controller->PushRotateCommand((FVector &)vWantedDirection, (FVector &)vCurrentDirection);
}

// AEAIPawn::PushTurnOnSpotTransition: a turn on the spot as a transition of its own. The C++ block of the script class
// declares it.
void AEAIPawn::PushTurnOnSpotTransition(AEAIPawn *EPawn, const FVector &vWantedDirection,
    const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag, UBOOL &bCurrentTransitionCanBeInterupted,
    FLOAT fFloat1, FLOAT fFloat2)
{
    if (EPawn && EPawn->AI) {
        PushTurnOnSpotCommands(EPawn, vWantedDirection, vCurrentDirection, eCurrentMoveFlag);
        bCurrentTransitionCanBeInterupted = 1;
        EPawn->AI->m_pTransitionController->IncrementTransitionCounter();
    }
}

// AEAIPawn::PushStartWalkCommands: a turn into the walk, with the cylinder of the pawn set ahead of it. The C++ block of
// the script class declares it.
void AEAIPawn::PushStartWalkCommands(AEAIPawn *EPawn, UBOOL bTurningRight, const FVector &vNormalizedDir,
    const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag, FLOAT fTargetMovementRatio,
    const FVector &vDestination)
{
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)EPawn->MeshInstance;
    if (Instance) {
        UETransitionController *Controller = EPawn->AI->m_pTransitionController;
        FLOAT fRate = 1.0f;
        if (eCurrentMoveFlag != MOVE_StandWalkSearch && eCurrentMoveFlag != MOVE_StandWalk
            && eCurrentMoveFlag != MOVE_StandWalkStressed && fTargetMovementRatio > 0.0f)
            fRate = fTargetMovementRatio * 0.625f + 1.0f;
        Controller->PushWaitCommand((eCommandAction)1, (eCommandEndCondition)4, 0.0f);
        Controller->PushReserveCylinderCommand(vDestination, 1);
        FLOAT fStartFrame;
        if (bTurningRight)
            fStartFrame = EPawn->m_AnimSetA.m_fStRWalkAnimStartPos;
        else
            fStartFrame = EPawn->m_AnimSetA.m_fStLWalkAnimStartPos;
        Controller->PushAnimationCommand(vCurrentDirection, bTurningRight ? eatTurnRightWalk : eatTurnLeftWalk, 1.0f,
            fStartFrame, 0.15f, fRate);
        Controller->PushReserveCylinderCommand(vDestination, 0);
        FVector Speed = vNormalizedDir;
        EPawn->MovementRatio = 0.0f;
        Speed *= 1000.0f;
        FVector Offset = bTurningRight ? EPawn->m_AnimSetA.m_vStRRootPos : EPawn->m_AnimSetA.m_vStLRootPos;
        Controller->PushTeleportCommand(Offset, Speed);
        Controller->PushSetTweenCommand(0.0f);
        if (eCurrentMoveFlag == MOVE_StandWalkSearch || eCurrentMoveFlag == MOVE_StandWalk
            || eCurrentMoveFlag == MOVE_SearchApproach) {
            FName &Anim = EPawn->AI->bFlashlight ? EPawn->AWalkStNmRS_Light : EPawn->AWalkStNmRS;
            Controller->PushOverlayAnimCommand(Anim, EPawn->GetMoveSpeed(2), 1.2f, 0.0f, 1.0f, 0.474f);
        }
        if (eCurrentMoveFlag == MOVE_FollowerSearchStressed) {
            FName &Anim = EPawn->AI->bFlashlight ? EPawn->AWalkGD_Light : EPawn->AWalkGD;
            Controller->PushOverlayAnimCommand(Anim, EPawn->GetMoveSpeed(4), 1.2f, 0.0f, 1.0f, 0.469f);
        }
        Instance->AnimBlendToAlpha(10, 0.0f, 1.0f, 1);
    }
}

// AEAIPawn::PushStartWalkTransition: turns into the walk when there is room for it, else on the spot. The C++ block of
// the script class declares it.
void AEAIPawn::PushStartWalkTransition(AEAIPawn *EPawn, const FVector &vWantedDirection,
    const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag, UBOOL &bCurrentTransitionCanBeInterupted,
    FLOAT fTargetMovementRatio, FLOAT f2DDistanceToDest)
{
    if (EPawn->m_AnimSetA.m_StandTurnRightA != NAME_None && EPawn->m_AnimSetA.m_StandTurnLeftA != NAME_None) {
        UETransitionController *Controller = EPawn->AI->m_pTransitionController;
        UBOOL bRight = 0;
        FCoords Coords = FCoords(GMath.UnitCoords) /= EPawn->Rotation;
        FVector Local = vWantedDirection.TransformVectorBy(Coords);
        if (Local.Y > 0.0f)
            bRight = 1;
        FVector Direction = vWantedDirection;
        FLOAT Dot = Clamp(Direction | vCurrentDirection, -1.0f, 1.0f);
        FVector Place;
        if (TestDestination(EPawn, bRight ? eatTurnRightWalk : eatTurnLeftWalk, acos(Dot), f2DDistanceToDest, Place))
            PushStartWalkCommands(EPawn, bRight, Direction, vCurrentDirection, eCurrentMoveFlag, fTargetMovementRatio,
                Place);
        else
            PushTurnOnSpotCommands(EPawn, vWantedDirection, vCurrentDirection, eCurrentMoveFlag);
        bCurrentTransitionCanBeInterupted = 1;
        Controller->IncrementTransitionCounter();
    }
}

// AEAIPawn::PushSwitchPosTransition: lets a pawn change places with another one that is in its way. The C++ block of the
// script class declares it.
void AEAIPawn::PushSwitchPosTransition(AEAIPawn *EPawn, AEAIPawn *pOther, MoveFlags eCurrentMoveFlag)
{
    UETransitionController *Controller = EPawn->AI->m_pTransitionController;
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)EPawn->MeshInstance;
    FCoords Coords = FCoords(GMath.UnitCoords) /= EPawn->Rotation;
    FVector Forward = Coords.XAxis;
    FVector Way = pOther->Location - EPawn->Location;
    Way.Z = 0.0f;
    Way.Normalize();
    FLOAT fRate = 0.0f;
    if (Instance) {
        FName Anim;
        EPawn->GetSwitchAnim(eCurrentMoveFlag, pOther, fRate, Anim);
        EPawn->PlayAnimOnly(Anim, 1.0f, 0.2f, 0, 0, 0, 1);
        Instance->PauseAnim(0, 1);
    }
    EPawn->Velocity = GDefaultVector;
    EPawn->Acceleration = GDefaultVector;
    EPawn->GroundSpeed = 0.0f;
    Controller->PushRotateCommand(Way, Forward, 0.2f);
    Controller->PushSynchCommand(pOther);
    Controller->PushSetCollisionCommand(0, 5.0f, EPawn->CollisionHeight);
    Controller->PushReserveCylinderCommand(pOther->Location, 1);
    Controller->PushAnimationCommand(Way, eatSwitchPos, 1.0f, 0.05f, 0.0f, fRate);
    Controller->PushSynchCommand(pOther, 1);
    Controller->PushReserveCylinderCommand(pOther->Location, 0);
    Controller->PushSetCollisionCommand(1, EPawn->CollisionRadius, EPawn->CollisionHeight);
    FLOAT Height = EPawn->CollisionHeight - pOther->CollisionHeight;
    FVector Speed = GDefaultVector;
    FVector Place = pOther->Location + FVector(0, 0, 1) + FVector(0, 0, Height);
    Controller->PushTeleportCommand(Place, Speed, 1, 1);
    Controller->m_bDelayUntilNextTestTransitions = 1;
    Controller->m_bCurrentTransitionCanBeInterupted = 0;
    Controller->IncrementTransitionCounter();
    EPawn->AI->LastAvoidObject = 0;
}
