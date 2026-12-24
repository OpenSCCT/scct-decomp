// sbase_pawn_basic_actions.cpp -- the animations an SBasePawn starts a way of moving with

#include "sbase_pawn_mesh_channels.h"
#include "sbase_pawn_actions.h"
#include "sbase_pawn_moves.h"

// How a pawn holds a horizontal pipe, with the names of the SBase script enumeration PipHFire_.
enum { NOPipH, NoPipHFire, PipH4, PipH2, PipH4NoFire };

// The first value of the SBase script enumeration IK_Type_.
enum { IKT_WEAPONLOADED };

// ASBasePawn::PlayWalkingAction: puts the pawn back on the ground and selects the animations it
// waits, walks, runs and turns with.
void ASBasePawn::PlayWalkingAction(INT Action)
{
    PipHFire = NOPipH;
    FLOAT TweenTime = .25f;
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
    UBOOL bJumping = Current == AJumpForwardR || Current == AJumpForwardL;
    if (bJumping) {
        BlendChangeTime = .1f;
        TweenTime = .1f;
    } else {
        BlendChangeTime = .25f;
    }
    if (OldBTW)
        TweenTime = .3f;
    OldBTW = 0;

    switch (Action) {
    case SA_GRAB:
        RightAnim = NAME_GrabStSpRt0;
        TurnAnim = NAME_GrabStSpRt0;
        fWalkSpeedLimit = 150000.f;
        fRunSpeedLimit = 150000.f;
        ForwardAnim = NAME_GrabStAlFd0;
        fBlendCoeffWalkAnim = 57.f;
        RunAnim = NAME_GrabStAlFd0;
        fBlendCoeffRunAnim = 57.f;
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
        IK_Type = IKT_WEAPONLOADED;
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
        fBlendCoeffWalkAnim = 130.f;
        fBlendCoeffRunAnim = 160.f;
        TurnAnim = AWalkCrTurnRt2;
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
        TurnAnim = AWalkStTurnRt2;
        fBlendCoeffWalkAnim = 120.6f;
        if (SPawnType == SPAWNOFFENSE) {
            ForwardAnim = AWalkStFd2;
            RightAnim = AWalkStRt2;
            RunAnim = ARunStFd2;
            fWalkSpeedLimit = 190.f;
            fRunSpeedLimit = 290.f;
            fBlendCoeffRunAnim = 192.5f;
        } else {
            ForwardAnim = AWalkStFd2;
            RightAnim = AWalkStRt2;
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

// ASBasePawn::execInitializeBasicActions: script native InitializeBasicActions(). Selects the
// animations that go with how the pawn moves now.
void ASBasePawn::execInitializeBasicActions(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    switch (Physics) {
    case PHYS_OnPipe:
        bIsLeftPart = 0;
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        fBlendCoeffWalkAnim = 131.f;
        ForwardAnim = NAME_PipVStAlUpRL;
        PlayAnim(0, NAME_PipVStAlNtL, 1.f, 0.f, 1, 0, 0, 1);
        break;
    case PHYS_OnLadder:
        bIsLeftPart = 0;
        bIsStopped = 1;
        bCanStop = 1;
        bBeginSpecial12Anim = 1;
        fOldFrame = 0.f;
        fBlendCoeffWalkAnim = 128.f;
        ForwardAnim = NAME_LaddStAlUpLR;
        PlayAnim(0, NAME_LaddStAlNtL, 1.f, .2f, 1, 0, 0, 1);
        break;
    case PHYS_Ledge:
        PlayAnim(0, NAME_LedgStAlNt0, 1.f, 0.f, 1);
        BlendChangeTime = .15f;
        bBeginSpecial12Anim = 1;
        fBlendCoeffWalkAnim = 80.f;
        RightAnim = NAME_LedgStAlRt0;
        LeftAnim = NAME_LedgStAlLt0;
        break;
    case PHYS_OnVerticalPlane:
        PlayAnim(0, NAME_FencStAlNt0, 1.f, 0.f, 1);
        SetFenceAnimations();
        break;
    case PHYS_OnPipeH:
        fBlendCoeffWalkAnim = 126.f;
        ForwardAnim = NAME_PipHStAlFdRL;
        PlayAnim(0, NAME_PipHStAlNt0, 1.f, 0.f, 1);
        switch (PipHFire) {
        case PipH4NoFire:
            fBlendCoeffWalkAnim = 113.f;
            ForwardAnim = NAME_PipHPrAlFd0;
            PlayAnim(0, NAME_PipHPrAlNt0, 1.f, 0.f, 1);
            break;
        case PipH2:
            bWeaponTransit = 0;
            RunAnim = NAME_PipHStAlUL1;
            ForwardAnim = NAME_PipHStAlUR1;
            LeftAnim = NAME_PipHStAlDL1;
            RightAnim = NAME_PipHStAlDR1;
            PlayAnim(0, NAME_PipHStSpNt1, 1.f, 0.f, 1);
            break;
        case PipH4:
            RunAnim = NAME_PipHPrAlUL1;
            ForwardAnim = NAME_PipHPrAlUR1;
            LeftAnim = NAME_PipHPrAlDL1;
            RightAnim = NAME_PipHPrAlDR1;
            PlayAnim(0, NAME_PipHStSpNt2, 1.f, 0.f, 1);
            break;
        }
        break;
    default:
        if (!BTW) {
            if (!PipHFire) {
                if (bIsCrouched) {
                    if (SPawnType == SPAWNOFFENSE) {
                        if (!WeaponLoaded)
                            PlayWalkingAction(SA_WALK_CR_0H);
                        else
                            PlayWalkingAction(SA_WALK_CR_2H);
                    } else {
                        PlayWalkingAction(SA_WALK_CR_2H);
                    }
                } else {
                    if (SPawnType == SPAWNOFFENSE) {
                        if (!WeaponLoaded)
                            PlayWalkingAction(SA_WALK_ST_0H);
                        else
                            PlayWalkingAction(SA_WALK_ST_2H);
                    } else {
                        PlayWalkingAction(SA_WALK_ST_2H);
                    }
                }
            } else {
                setPhysics(PHYS_OnPipeH, 0, GMath_UnitZ);
                fBlendCoeffWalkAnim = 126.f;
                ForwardAnim = NAME_PipHStAlFdRL;
            }
        } else {
            eventAnimateBTW();
        }
        break;
    }
}

// Link context, not a unit: it gives the calls the register conventions retail uses.

// The link reads the functions below as context. Other sources record them.

// ASBasePawn::SetFenceAnimations (recorded elsewhere).
__declspec(noinline) void ASBasePawn::SetFenceAnimations()
{
    fBlendCoeffWalkAnim = 120.f;
    fRunSpeedLimit = fWalkSpeedLimit = 1000.f;
    RightAnim = NAME_FencStAlRt0;
    ForwardAnim = NAME_FencStAlUp0;
}

void Escape(void *);

// Lets the link see that code elsewhere may change where the up vector is.
void Driver_BasicActions()
{
    Escape((void *)&GMath_UnitZ);
}
