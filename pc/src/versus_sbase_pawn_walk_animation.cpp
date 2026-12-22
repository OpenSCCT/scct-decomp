// versus_sbase_pawn_walk_animation.cpp -- the standing and walking animations of an SBasePawn
#include "versus_sbase_pawn_moves.h"
#include "versus_mesh_instance_types.h"
#include "versus_skeletal_animation_types.h"
#include "versus_sbase_pawn_actions.h"

// ASBasePawn::PlayWalkingAction: puts the pawn back on the ground and selects the animations it
// waits, walks, runs and turns with.
// FAKEMATCH: the original is ASBasePawn::PlayWalkingAction, 0x1de840, as in
// versus_sbase_pawn_basic_actions.cpp. This earlier, inexact body is only link context.
void ASBasePawn::PlayWalkingAction(INT Action)
{
    FLOAT TweenTime = 0.25f;

    PipHFire = 0;
    setPhysics(PHYS_Walking, 0, GMath_UnitZ);
    if (Controller)
        ((ASPlayerController *)Controller)->bBlockControlForJump = 0;
    LastZipP = FVector(-10000000.f, 0.f, -10000000.f);
    fWalkSpeedLimit = 200.f;
    fRunSpeedLimit = 250.f;
    if (OldPhysics == PHYS_RootMotion || OldPhysics == PHYS_Falling)
        TweenTime = 0.f;

    FName Current = NAME_None;
    if (Mesh) {
        Mesh->MeshGetInstance(this);
        Current = MeshInstance->GetActiveAnimSequence(0);
    }
    if (Current == AJumpForwardR || Current == AJumpForwardL) {
        BlendChangeTime = 0.1f;
        TweenTime = 0.1f;
    } else {
        BlendChangeTime = 0.25f;
    }
    if (OldBTW)
        TweenTime = 0.3f;
    OldBTW = 0;

    switch (Action) {
    case SA_GRAB:
        TurnAnim = RightAnim = NAME_GrabStSpRt0;
        fRunSpeedLimit = fWalkSpeedLimit = 150000.f;
        fBlendCoeffRunAnim = fBlendCoeffWalkAnim = 57.f;
        RunAnim = ForwardAnim = NAME_GrabStAlFd0;
        PlayAnim(0, NAME_GrabStAlNt0, 1.f, TweenTime, 1);
        break;
    case SA_GRABBED:
        fRunSpeedLimit = fWalkSpeedLimit = 150000.f;
        fBlendCoeffRunAnim = fBlendCoeffWalkAnim = 57.f;
        ForwardAnim = NAME_GrbdStAlFd0;
        RightAnim = NAME_GrbdStAlRt0;
        LeftAnim = NAME_GrbdStAlLt0;
        PlayAnim(0, NAME_GrbdStAlNt0, 1.f, TweenTime, 1);
        break;
    case SA_WALK_CR_0H:
    case SA_WALK_CR_2Hto0H:
    case SA_WAIT_ST2CR_0H:
        bStillGrabbed = 0;
        SetCollision(1, 1, 1);
        bLyingOnGround = 0;
        fWalkSpeedLimit = LowLimitForSlowCrouchOnly;
        fRunSpeedLimit = HighLimitForFastCrouchOnly;
        ForwardAnim = AWalkCrFd0;
        RightAnim = AWalkCrRt0;
        TurnAnim = AWalkCrTurnRt0;
        RunAnim = AJoggCrFd0;
        fBlendCoeffWalkAnim = 60.f;
        fBlendCoeffRunAnim = 90.f;
        PlayAnim(0, AWaitCr0, 1.f, TweenTime, 1);
        break;
    case SA_WALK_CR_2H:
    case SA_WALK_CR_0Hto2H:
    case SA_WAIT_ST2CR_2H:
        bStillGrabbed = 0;
        SetCollision(1, 1, 1);
        bLyingOnGround = 0;
        IK_Type = 0;
        ForwardAnim = AWalkCrFd2;
        RightAnim = AWalkCrRt2;
        if (SPawnType == SPAWNDEFENSE) {
            LeftAnim = NAME_WalkCrSpLt2;
            fWalkSpeedLimit = 125.f;
            fRunSpeedLimit = 150.f;
            RunAnim = AJoggCrFd2;
        } else {
            fWalkSpeedLimit = 200.f;
            fRunSpeedLimit = 800.f;
            RunAnim = AWalkCrFd2;
        }
        TurnAnim = AWalkCrTurnRt2;
        fBlendCoeffWalkAnim = 130.f;
        fBlendCoeffRunAnim = 160.f;
        PlayAnim(0, AWaitCr2, 1.f, TweenTime, 1);
        break;
    case SA_WALK_ST_0H:
    case SA_WAIT_CR2ST_0H:
    case SA_WALK_ST_2Hto0H:
        bStillGrabbed = 0;
        bLyingOnGround = 0;
        ForwardAnim = AWalkStFd0;
        RightAnim = AWalkStRt0;
        TurnAnim = AWalkStTurnRt0;
        RunAnim = ARunStFd0;
        fWalkSpeedLimit = LowLimitForWalkOnly;
        fRunSpeedLimit = HighLimitForRunOnly;
        fBlendCoeffWalkAnim = 120.6f;
        fBlendCoeffRunAnim = 250.f;
        PlayAnim(0, AWaitSt0, 1.f, TweenTime, 1);
        break;
    case SA_WAIT_CR2ST_2H:
    case SA_WALK_ST_2H:
    case SA_WALK_ST_0Hto2H:
        bStillGrabbed = 0;
        SetCollision(1, 1, 1);
        bCollideWorld = 1;
        bLyingOnGround = 0;
        ForwardAnim = AWalkStFd2;
        RightAnim = AWalkStRt2;
        TurnAnim = AWalkStTurnRt2;
        fBlendCoeffWalkAnim = 120.6f;
        if (SPawnType == SPAWNOFFENSE) {
            RunAnim = ARunStFd2;
            fWalkSpeedLimit = 190.f;
            fRunSpeedLimit = 290.f;
            fBlendCoeffRunAnim = 192.5f;
        } else {
            LeftAnim = AWalkStLt2;
            fWalkSpeedLimit = 1000.f;
            fRunSpeedLimit = 2000.f;
        }
        PlayAnim(0, AWaitSt2, 1.f, TweenTime, 1);
        break;
    case SA_RUN_ST_2H:
        bStillGrabbed = 0;
        RightAnim = NAME_JoggStAlRt2;
        LeftAnim = NAME_JoggStAlLt2;
        ForwardAnim = NAME_JoggStAlFd2;
        fWalkSpeedLimit = 1000.f;
        fRunSpeedLimit = 2000.f;
        fBlendCoeffWalkAnim = 327.f;
        TurnAnim = AWalkStTurnRt2;
        PlayAnim(0, AWaitSt2, 1.f, TweenTime, 1);
        break;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PlayWalkingAction(ASBasePawn *A, ASBasePawn *B)
{
    Escape(&GMath_UnitZPtr);
    Escape(&GMath_ZeroPtr);
    A->PlayWalkingAction(SA_WALK_ST_0H);
    B->PlayWalkingAction(SA_WALK_ST_2H);
}
