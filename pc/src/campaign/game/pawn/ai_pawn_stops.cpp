// ai_pawn_stops.cpp -- AEAIPawn: whether a walk or a run ends at the goal with a stop animation, and the room of a turn
#include <math.h>
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../math/core_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../ai/ai_controller.h"
#include "../ai/pattern.h"
#include "../ai/transition_controller.h"
#include "ai_pawn.h"

// VIEW: part of AEAIPawn, to be joined with ai_pawn.h: slot 204 returns a value. The names are invented.
#define TEN_SLOTS(Ten) \
    virtual void Slot##Ten##0(); \
    virtual void Slot##Ten##1(); \
    virtual void Slot##Ten##2(); \
    virtual void Slot##Ten##3(); \
    virtual void Slot##Ten##4(); \
    virtual void Slot##Ten##5(); \
    virtual void Slot##Ten##6(); \
    virtual void Slot##Ten##7(); \
    virtual void Slot##Ten##8(); \
    virtual void Slot##Ten##9();

class FPawnLight {
public:
    TEN_SLOTS(0) TEN_SLOTS(1) TEN_SLOTS(2) TEN_SLOTS(3) TEN_SLOTS(4) TEN_SLOTS(5) TEN_SLOTS(6) TEN_SLOTS(7)
    TEN_SLOTS(8) TEN_SLOTS(9) TEN_SLOTS(10) TEN_SLOTS(11) TEN_SLOTS(12) TEN_SLOTS(13) TEN_SLOTS(14) TEN_SLOTS(15)
    TEN_SLOTS(16) TEN_SLOTS(17) TEN_SLOTS(18) TEN_SLOTS(19)
    virtual void Slot200();
    virtual void Slot201();
    virtual void Slot202();
    virtual void Slot203();
    virtual UBOOL IsFlashlightOn();  // 204: 0x318620
};

// FVector::Normalize: makes the vector one unit long. Returns 0 for a vector that is too short. It is inline here because
// retail's compiler knew its body: retail keeps the copy at 0x2d230.
inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1e-8) {
        FLOAT Scale = 1.0 / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// AEAIPawn::ComputeAnimPercent: the frame at which an animation goes on where the walk is. It is inline here because
// retail's compiler knew its body: retail keeps the copy at 0x31b8f0, which ai_pawn_methods.cpp has as GetStartFrame.
inline FLOAT AEAIPawn::ComputeAnimPercent(FName &SmallStepAnim, FLOAT fInitialSpeed, FLOAT fFinalSpeed,
    FLOAT fStopDistance, FLOAT &fStopTime)
{
    fStopTime = (fStopDistance + fStopDistance) / (fInitialSpeed + fFinalSpeed);
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    FLOAT Ratio = GetAnimTime(AWalk) / GetAnimTime(AJogg) * MovementRatio + (1.0f - MovementRatio);
    FLOAT Average = (GetAnimTime(AWalk) / GetAnimTime(SmallStepAnim) + Ratio) * 0.5f;
    FLOAT ChannelRate = Instance->GetChannelRate(0);
    FLOAT Current = Instance->GetActiveAnimFrame(0);
    Current = Instance->GetChannelFrames(0) * Current;
    FLOAT Frame = (ChannelRate * fStopTime * Average + Current) / Instance->GetChannelFrames(0);
    return Frame - floor(Frame);
}

// AEAIPawn::TestRunStopFeet: whether a run that stops now ends on the right foot. The C++ block of the script class
// declares it.
UBOOL AEAIPawn::TestRunStopFeet(FName &SmallStepAnim, FLOAT fInitialSpeed, FLOAT fFinalSpeed, FLOAT fDistance,
    FLOAT &fStopTime, UBOOL bRight)
{
    return TestRunFinalFrame(ComputeAnimPercent(SmallStepAnim, fInitialSpeed, fFinalSpeed, fDistance, fStopTime),
        bRight, fDistance);
}

// AEAIPawn::TestWalkStopFeet: whether a walk that stops now ends on the right foot. The C++ block of the script class
// declares it.
UBOOL AEAIPawn::TestWalkStopFeet(FName &SmallStepAnim, FLOAT fInitialSpeed, FLOAT fFinalSpeed, FLOAT fDistance,
    FLOAT &fStopTime, UBOOL bRight)
{
    return TestWalkFinalFrame(ComputeAnimPercent(SmallStepAnim, fInitialSpeed, fFinalSpeed, fDistance, fStopTime),
        bRight, fDistance);
}

// AEAIPawn::TestForRunStop: a run ends with a stop animation when the goal lies straight ahead, 70 to 140 units away. The
// C++ block of the script class declares it.
UBOOL AEAIPawn::TestForRunStop(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
    const FVector &vOldDestination, const FVector &vCurrentDestination, const FVector &vCurrentDirection,
    const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture)
{
    if ((eCurrentMoveFlag == MOVE_CombatFastJog || eCurrentMoveFlag == MOVE_StandJog) && EPawn && EPawn->AI
        && EPawn->HandItem == (AEGameplayObject *)EPawn->CurrentWeapon) {
        UBOOL bResult = 0;
        if (!eOrigin && bNeedToStopAtGoal && !EPawn->m_bDontStopForThisDestination) {
            UETransitionController *Controller = EPawn->AI->m_pTransitionController;
            FVector Direction = vDistToGoal;
            Direction.Z = 0.0f;
            Direction.Normalize();
            if ((Direction | vCurrentDirection) > 0.99f) {
                FLOAT Distance = vDistToGoal.Size2D();
                if (Distance < 140.0f && Distance > 70.0f) {
                    FLOAT fSpeed = (1.0 - EPawn->MovementRatio) * EPawn->m_AnimSetA.m_fMoveStandSpeed
                        + EPawn->m_AnimSetB.m_fMoveStandSpeed * EPawn->MovementRatio;
                    FLOAT fStopTime;
                    UBOOL bRight = 1;
                    bResult = EPawn->TestRunStopFeet(((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AJoggStNmEd1_Light : EPawn->AJoggStNmEd,
                        fSpeed, 88.3f, Distance - 35.85f, fStopTime, 1);
                    if (!bResult) {
                        bRight = 0;
                        bResult = EPawn->TestRunStopFeet(
                            ((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AJoggStNmEd1_Light : EPawn->AJoggStNmEd, fSpeed, 88.3f,
                            Distance - 32.85f, fStopTime, 0);
                    }
                    if (bResult) {
                        FVector HitLocation, HitNormal;
                        FVector End = EPawn->Location + Direction * Distance;
                        if (!EPawn->TraceCheck(HitLocation, HitNormal, EPawn->Location, End,
                                FVector(EPawn->CollisionRadius - 0.1f, EPawn->CollisionRadius - 0.1f,
                                    EPawn->CollisionHeight - 32.0f), 0, 2, 0, 0, 0)) {
                            Controller->PushOverlayAnimCommand(
                                ((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AJoggStNmEd1_Light : EPawn->AJoggStNmEd, 88.3f, 0.0f, 1.0f,
                                0.0f, 0.0f);
                            FLOAT fStopDistance = bRight ? 35.85f : 32.85f;
                            Controller->PushNormalStopCommand(1.0f / fStopTime, fStopTime, EPawn->Location + vDistToGoal,
                                fStopDistance, 88.3f);
                            FTransitionCommand &Command = Controller->m_CommandStack.Last();
                            Command.m_bBlockNormalMoveProcessing = 0;
                            Controller->PushAnimationCommand(vWantedDirection, bRight ? eatRunStopRight : eatRunStopLeft,
                                1.0f, 0.0f, 0.1f, 1.0f);
                            Controller->m_CommandStack.Last().m_vVector1 = EPawn->Location + vDistToGoal;
                            Controller->PushRotateCommand((FVector &)vWantedDirection, (FVector &)vCurrentDirection);
                            Controller->m_bCurrentTransitionCanBeInterupted = 1;
                            EPawn->AI->m_bFreezeMovementRatio = 1;
                            Controller->IncrementTransitionCounter();
                        } else
                            bResult = 0;
                    }
                }
            }
        }
        return bResult;
    }
    return 0;
}

// AEAIPawn::TestForWalkStop: a walk ends with a stop animation when the goal lies straight ahead, up to 120 units away.
// The C++ block of the script class declares it.
UBOOL AEAIPawn::TestForWalkStop(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
    const FVector &vOldDestination, const FVector &vCurrentDestination, const FVector &vCurrentDirection,
    const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture)
{
    if ((eCurrentMoveFlag == MOVE_StandWalk || eCurrentMoveFlag == MOVE_StandWalkSlow
            || eCurrentMoveFlag == MOVE_StandWalkStressed || eCurrentMoveFlag == MOVE_SearchApproach
            || eCurrentMoveFlag == MOVE_SearchApproachStressed) && EPawn && EPawn->AI) {
        if (eCurrentMoveFlag == MOVE_StandWalk && EPawn->m_bOverlayAnimActive
            && EPawn->m_OverlayAnimName == (EPawn->AI->bFlashlight ? EPawn->AWalkStNmRS_Light : EPawn->AWalkStNmRS))
            return 0;
        UBOOL bResult = 0;
        if (!eOrigin && bNeedToStopAtGoal && !EPawn->m_bDontStopForThisDestination) {
            UETransitionController *Controller = EPawn->AI->m_pTransitionController;
            FVector Direction = vDistToGoal;
            Direction.Z = 0.0f;
            Direction.Normalize();
            UBOOL bGun = (eCurrentMoveFlag == MOVE_SearchApproach
                    && EPawn->HandItem == (AEGameplayObject *)EPawn->CurrentWeapon)
                || eCurrentMoveFlag == MOVE_SearchApproachStressed || eCurrentMoveFlag == MOVE_StandWalkStressed;
            if ((Direction | vCurrentDirection) > 0.99f) {
                FLOAT Distance = vDistToGoal.Size2D();
                FLOAT fMinDistance = bGun ? 40.0f : 30.0f;
                if (Distance < 120.0f && Distance > fMinDistance) {
                    UBOOL bRight = 1;
                    FLOAT fSpeed = (1.0 - EPawn->MovementRatio) * EPawn->m_AnimSetA.m_fMoveStandSpeed
                        + EPawn->m_AnimSetB.m_fMoveStandSpeed * EPawn->MovementRatio;
                    FLOAT fStopTime;
                    FName Anim;
                    FLOAT fStopDistance;
                    if (bGun) {
                        Anim = ((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AWalkStGDEd1_Light : EPawn->AWalkStGDEd;
                        fStopDistance = bGoingToFurniture ? 5.0f : 34.2f;
                    } else {
                        Anim = ((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AWalkStNmEd1_Light : EPawn->AWalkStNmEd;
                        fStopDistance = bGoingToFurniture ? 5.0f : 19.18f;
                    }
                    bResult = EPawn->TestWalkStopFeet(Anim, fSpeed, 36.079f, Distance - fStopDistance, fStopTime, 1);
                    if (!bResult) {
                        if (bGun) {
                            Anim = ((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AWalkStGDEd1_Light : EPawn->AWalkStGDEd;
                            fStopDistance = bGoingToFurniture ? 5.0f : 5.16f;
                        } else {
                            Anim = ((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AWalkStNmEd1_Light : EPawn->AWalkStNmEd;
                            fStopDistance = bGoingToFurniture ? 5.0f : 18.66f;
                        }
                        bRight = 0;
                        bResult = EPawn->TestWalkStopFeet(Anim, fSpeed, 36.079f, Distance - fStopDistance, fStopTime, 0);
                    }
                    if (bResult) {
                        FVector HitLocation, HitNormal;
                        FVector End = EPawn->Location + Direction * Distance;
                        if (!EPawn->TraceCheck(HitLocation, HitNormal, EPawn->Location, End,
                                FVector(EPawn->CollisionRadius - 0.1f, EPawn->CollisionRadius - 0.1f,
                                    EPawn->CollisionHeight - 32.0f), 0, 2, 0, 0, 0)) {
                            FLOAT fAnimDistance;
                            if (bGoingToFurniture) {
                                EPawn->AI->bStopRightFoot = bRight;
                                fAnimDistance = 5.0f;
                            } else if (bGun)
                                fAnimDistance = bRight ? 34.2f : 5.16f;
                            else
                                fAnimDistance = bRight ? 19.18f : 18.66f;
                            if (bGun)
                                Anim = ((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AWalkStGDEd1_Light : EPawn->AWalkStGDEd;
                            else
                                Anim = ((FPawnLight *)EPawn)->IsFlashlightOn() ? EPawn->AWalkStNmEd1_Light : EPawn->AWalkStNmEd;
                            Controller->PushOverlayAnimCommand(Anim, 36.079f, 0.0f, 1.0f, 0.0f, 0.0f);
                            Controller->PushNormalStopCommand(1.0f / fStopTime, fStopTime, EPawn->Location + vDistToGoal,
                                fAnimDistance, 36.079f, !bGoingToFurniture);
                            FTransitionCommand &Command = Controller->m_CommandStack.Last();
                            Command.m_bBlockNormalMoveProcessing = 0;
                            if (!bGoingToFurniture) {
                                if (bGun)
                                    Controller->PushAnimationCommand(vWantedDirection,
                                        bRight ? eatWalkStressedStopRight : eatWalkStressedStopLeft, 1.0f, 0.0f, 0.1f, 1.0f);
                                else
                                    Controller->PushAnimationCommand(vWantedDirection,
                                        bRight ? eatWalkStopRight : eatWalkStopLeft, 1.0f, 0.0f, 0.1f, 1.0f);
                                Controller->m_CommandStack.Last().m_vVector1 = EPawn->Location + vDistToGoal;
                            }
                            Controller->m_bCurrentTransitionCanBeInterupted = 1;
                            EPawn->AI->m_bFreezeMovementRatio = 1;
                            Controller->IncrementTransitionCounter();
                        } else
                            bResult = 0;
                    }
                }
            }
        }
        return bResult;
    }
    return 0;
}

// AEAIPawn::GetTurnAnims: the two animations of a turn by an angle. The C++ block of the script class declares it.
void AEAIPawn::GetTurnAnims(eCommandAnimType eAnimType, FLOAT fAngle, AEPawn *EPawn, FName &out_Anim1, FName &out_Anim2)
{
    UBOOL bRight = eAnimType == eatTurnRightWalk || eAnimType == eatTurnRightRun || eAnimType == eatTurnOnSpotRight;
    if (eAnimType != eatTurnOnSpotRight && eAnimType != eatTurnOnSpotLeft) {
        if (fAngle > 2.0943951f) {
            out_Anim1 = bRight ? EPawn->m_AnimSetA.m_StandTurnRightB : EPawn->m_AnimSetA.m_StandTurnLeftB;
            out_Anim2 = bRight ? EPawn->m_AnimSetA.m_StandTurnRightC : EPawn->m_AnimSetA.m_StandTurnLeftC;
        } else if (fAngle > 1.0471976f) {
            out_Anim1 = bRight ? EPawn->m_AnimSetA.m_StandTurnRightA : EPawn->m_AnimSetA.m_StandTurnLeftA;
            out_Anim2 = bRight ? EPawn->m_AnimSetA.m_StandTurnRightB : EPawn->m_AnimSetA.m_StandTurnLeftB;
        } else {
            out_Anim1 = bRight ? EPawn->m_AnimSetA.m_StandTurnRightD : EPawn->m_AnimSetA.m_StandTurnLeftD;
            out_Anim2 = bRight ? EPawn->m_AnimSetA.m_StandTurnRightA : EPawn->m_AnimSetA.m_StandTurnLeftA;
        }
    } else {
        if (fAngle > 2.0943951f) {
            out_Anim1 = bRight ? EPawn->m_AnimSetA.m_TurnOnSpotRightB : EPawn->m_AnimSetA.m_TurnOnSpotLeftB;
            out_Anim2 = bRight ? EPawn->m_AnimSetA.m_TurnOnSpotRightC : EPawn->m_AnimSetA.m_TurnOnSpotLeftC;
        } else if (fAngle > 1.0471976f) {
            out_Anim1 = bRight ? EPawn->m_AnimSetA.m_TurnOnSpotRightA : EPawn->m_AnimSetA.m_TurnOnSpotLeftA;
            out_Anim2 = bRight ? EPawn->m_AnimSetA.m_TurnOnSpotRightB : EPawn->m_AnimSetA.m_TurnOnSpotLeftB;
        } else {
            out_Anim2 = EPawn->m_AnimSetA.m_WaitStand;
            out_Anim1 = bRight ? EPawn->m_AnimSetA.m_TurnOnSpotRightA : EPawn->m_AnimSetA.m_TurnOnSpotLeftA;
        }
    }
}

// AEAIPawn::TestDestination: where a turn into the walk leads to, and whether there is floor and room. The C++ block of
// the script class declares it.
UBOOL AEAIPawn::TestDestination(AEAIPawn *EPawn, eCommandAnimType eAnimType, FLOAT fAngle, FLOAT f2DDistanceToDest,
    FVector &out_TestLocation)
{
    if (!EPawn || !EPawn->AI)
        return 0;
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)EPawn->MeshInstance;
    if (!Instance)
        return 0;
    FName Anim1, Anim2;
    EPawn->GetTurnAnims(eAnimType, fAngle, EPawn, Anim1, Anim2);
    FVector Place1, Place2;
    FQuat Turn;
    Instance->GetRootPlace(Anim1, 1.0f, Place1, Turn);
    Instance->GetRootPlace(Anim2, 1.0f, Place2, Turn);
    FLOAT fAlpha;
    if (fAngle > 2.0943951f)
        fAlpha = fAngle - 2.0943951f;
    else if (fAngle > 1.0471976f)
        fAlpha = fAngle - 1.0471976f;
    else
        fAlpha = fAngle;
    fAlpha *= 0.95492966f;
    FVector TestLocation = Place1 * (1.0f - fAlpha) + Place2 * fAlpha;
    TestLocation.Z = EPawn->Location.Z;
    out_TestLocation = TestLocation;
    if ((TestLocation - EPawn->Location).Size2D() < f2DDistanceToDest) {
        INT Triangle;
        FVector Floor1, Floor2;
        EPawn->AI->CurrentNavMesh->FindTriangle(EPawn->AI->CurrentSubNavMesh, EPawn->Location, Triangle, Floor1,
            EPawn->AI->CurrentNavIndex, 1, 0, 0, 0x1001);
        if (Triangle != -1) {
            EPawn->AI->CurrentNavMesh->FindTriangle(EPawn->AI->CurrentSubNavMesh, out_TestLocation, Triangle, Floor2,
                EPawn->AI->CurrentNavIndex, 1, 0, 0, 0x1001);
            if (Triangle != -1 && Abs(Floor1.Z - Floor2.Z) < 5.0f) {
                FVector HitLocation, HitNormal;
                return !EPawn->TraceCheck(HitLocation, HitNormal, TestLocation, EPawn->Location,
                    FVector(EPawn->CollisionRadius - 0.1f, EPawn->CollisionRadius - 0.1f,
                        EPawn->CollisionHeight - 32.0f), 0, 2, 0, 0, 0);
            }
        }
    }
    return 0;
}
