// pattern_reaction.cpp -- how a pattern reacts to an AI event
#include "pattern_reaction.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "goal.h"
#include "transition_controller.h"
#include "../objects/dummy_actor.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "../../actor/level_infos.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../math/vector_axis_turn.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../navigation/nav_mesh.h"

// The angle between two directions of length one, in degrees. The name is invented.
static __forceinline FLOAT AngleBetween(const FVector &A, const FVector &B)
{
    return (FLOAT)(appAcos(A | B) * (180.0 / PI));
}

// FAKEMATCH: most likely (Facing ^ ToFocus).Z in the caller below. That spelling, and the same
// difference written out there, both load the products of the following dot product in another
// order. This one fills in only the upright part of the cross product. Its name is invented.
static __forceinline FVector UprightCross(const FVector &A, const FVector &B)
{
    return FVector(0.0f, 0.0f, A.X * B.Y - A.Y * B.X);
}

// AEPattern::GetStressLevel (0x28e1f0) -- recorded from pattern_methods.cpp. It stands here as
// well because the compiler read this body for the callers below.
INT AEPattern::GetStressLevel()
{
    INT StressLevel = 0;
    switch (Stress_ReactionStep) {
    case S_Casual:
        StressLevel = 0;
        break;
    case S_NormalA:
    case S_NormalB:
        StressLevel = 1;
        break;
    case S_Repetition:
        StressLevel = 2;
        break;
    case S_HighStressA:
    case S_HighStressB:
        StressLevel = 3;
        break;
    }
    return StressLevel;
}

// AEPattern::CanPlayReaction (0x292a30) -- whether the walk stored in the animation ends on free
// ground at the height of the character. EndLocation receives the end. The name is invented.
UBOOL AEPatternReactions::CanPlayReaction(const FName &Anim, FVector &EndLocation)
{
    if (AI && AI->EPawn) {
        USkeletalMeshInstance *Mesh = (USkeletalMeshInstance *)AI->EPawn->MeshInstance;
        if (Mesh) {
            FVector Place;
            FQuat Turn;
            FVector Point;
            INT Triangle;
            Mesh->GetRootPlace(Anim, 1.0f, Place, Turn);
            AI->CurrentNavMesh->FindTriangle(AI->CurrentSubNavMesh, Place, Triangle, Point,
                AI->CurrentNavIndex, 1, 0, 0, 0x1001);
            if (Triangle != -1 && !(AI->CurrentNavMesh->Triangles(Triangle).Flags & 0x200)
                && !(AI->CurrentNavMesh->Triangles(AI->CurrentNavIndex).Flags & 0x200)) {
                FVector StartPoint;
                AI->CurrentNavMesh->FindTriangle(AI->CurrentSubNavMesh, AI->EPawn->Location,
                    Triangle, StartPoint, AI->CurrentNavIndex, 1, 0, 0, 0x1001);
                if (Abs(StartPoint.Z - Point.Z) < 10.0f) {
                    FVector HitLocation, HitNormal;
                    Place.Z = AI->EPawn->Location.Z;
                    EndLocation = Place;
                    return !AI->EPawn->TraceCheck(HitLocation, HitNormal, Place,
                        AI->EPawn->Location,
                        FVector(AI->EPawn->CollisionRadius - 0.1f,
                            AI->EPawn->CollisionRadius - 0.1f,
                            AI->EPawn->CollisionHeight - 32.0f), 0, 1, 0, 0, 0);
                }
            }
        }
    }
    return 0;
}

// AEPattern::Reaction (0x2940a0) -- looks at an event, flinches or turns to it: picks the
// animation from the stress level, the angle and the kind of event, then adds the goals for it.
void AEPatternReactions::Reaction(const FEAIEvent &AIEvent)
{
    static FName s_ReacStNmFd2(L"ReacStNmFd2", FNAME_Intrinsic);

    if (AI->bChairMode || AI->bBedMode || !AI->CanStandHere() || bProne || AI->bLadderMode)
        return;

    FName LookAnim = NAME_None;
    FName AdditiveAnim = NAME_None;
    INT EventType = AIEvent.EventType;
    FVector Focus = AIEvent.EventLocation;
    AActor *Target = AIEvent.EventTarget;
    FVector MirrorFocus = AIEvent.EventGenericUsage;
    INT StressLevel = GetStressLevel();
    INT Priority = 30;
    FLOAT StartFraction = 0.0f;
    UBOOL bOneHanded = 0;
    FCheckResult Hit(1.0f);
    FVector Start, End;
    FName Anim = NAME_None;

    switch (EventType) {
    case AI_CHANGED_DEAD:
    case AI_CHANGED_UNCONSCIOUS:
        Anim = AI->EPawn->ALookForward;
        break;
    case AI_CHANGED_LIGHT_OUT:
    case AI_CHANGED_LIGHT_SWITCHED:
        Anim = AI->EPawn->ALookUpwards;
        break;
    case AI_SHOT_JUST_MISSED:
    case AI_HEAR_RICOCHET:
        if (bInAttack)
            return;
    case AI_HEAR_EXPLOSION:
        AdditiveAnim = AI->EPawn->AReactExplo;
        Anim = AI->EPawn->AReactExploB;
        Priority = 50;
        Focus = AI->EPawn->Location + AI->EPawn->Rotation.Vector() * 100.0f;
        switch (AI->AIManager->ExplosionReactIdx % 5) {
        case 0:
            StartFraction = 0.0f;
            break;
        case 1:
            StartFraction = 1.0f;
            break;
        case 2:
            StartFraction = 0.25f;
            break;
        case 3:
            StartFraction = 0.75f;
            break;
        case 4:
            StartFraction = 0.5f;
            break;
        }
        AI->AIManager->ExplosionReactIdx++;
        break;
    case AI_SPRINKLER_WET:
        Anim = AI->EPawn->AReacSpWt;
        break;
    case AI_RAIN_WET:
        Anim = AI->EPawn->AReacRnWt;
        break;
    case AI_SEE_ENEMY_SHADOW:
    case AI_SEE_ENEMY_MIRROR: {
        Start = FVector(AI->EPawn->Location.X, AI->EPawn->Location.Y,
            AI->EPawn->Location.Z + AI->EPawn->CollisionHeight * 0.5f);
        End = Focus;
        XLevel->SingleLineCheck(Hit, AI->EPawn, End, Start, 0x80000, GDefaultVector, 0, 0);
        if (Hit.Actor && Hit.Actor != Target) {
            Anim = AI->EPawn->ALookForward;
            Focus = MirrorFocus;
        } else {
            LookAnim = AI->EPawn->ALookForward;
            Anim = s_ReacStNmFd2;
            if (LookAnim != NAME_None) {
                if (AI->GoalList)
                    AI->GoalList->ResetReactions();
                UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
                Goal->GoalID = NAME_DefaultReact;
                Goal->eType = GOAL_Anim;
                Goal->Priority = 31;
                Goal->Location = AI->EPawn->Location;
                Goal->Anim = LookAnim;
                Goal->Target = Target;
                Goal->Focus = MirrorFocus;
                Goal->IndexB = -1;
                Goal->IndexC = 1;
                Goal->MoveFlag = MOVE_StandWalk;
                LastReactionTime = Level->TimeSeconds;
                AI->AddGoal(Goal, 0);
            }
        }
        break;
    }
    case AI_TAKE_DAMAGE:
        return;
    }

    if (Anim != NAME_None) {
        if (AI->GoalList && LookAnim == NAME_None)
            AI->GoalList->ResetReactions();
        UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
        Goal->GoalID = NAME_DefaultReact;
        Goal->eType = GOAL_Anim;
        Goal->Priority = Priority;
        Goal->Location = AI->EPawn->Location;
        Goal->Anim = Anim;
        Goal->AnimB = AdditiveAnim;
        Goal->Target = Target;
        Goal->Focus = Focus;
        Goal->IndexB = -1;
        Goal->IndexC = 1;
        Goal->fValueF = StartFraction;
        Goal->fValueD = 0.0f;
        Goal->bFlagI = 0;
        Goal->bFlagC = 1;
        Goal->MoveFlag = MOVE_StandWalk;
        if (EventType == AI_CHANGED_UNCONSCIOUS || EventType == AI_CHANGED_DEAD) {
            Goal->fValueD = 0.5f;
            AI->bFocusWithGun = 1;
        }
        LastReactionTime = Level->TimeSeconds;
        AI->AddGoal(Goal, 0);
        if (!bIsCivilian && (EventType == AI_CHANGED_UNCONSCIOUS || EventType == AI_CHANGED_DEAD)
            && AI->EPawn->HandItem == AI->EPawn->CurrentWeapon) {
            UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
            Goal->GoalID = NAME_DefaultReact;
            Goal->eType = GOAL_Anim;
            Goal->Priority = 29;
            Goal->Location = AI->EPawn->Location;
            Goal->Anim = AI->EPawn->AReactStressedFront;
            Goal->bFlagI = AI->EPawn->WeaponHandedness == 1 ? true : false;
            Goal->Target = Target;
            Goal->Focus = Focus;
            Goal->IndexB = -1;
            Goal->bFlag = 1;
            Goal->bFlagC = 1;
            Goal->IndexC = 1;
            LastReactionTime = Level->TimeSeconds;
            AI->AddGoal(Goal, 0);
        }
        return;
    } else {
        static FName s_ReacWait(L"ReacWait", FNAME_Intrinsic);
        FName ReactAnim = NAME_None;
        FName WaitAnim = NAME_None;
        FName FastAnim = NAME_None;
        FName RightAnim, LeftAnim;
        if (AI->bFlashlight) {
            RightAnim = AI->EPawn->AReactRight_Light;
            LeftAnim = AI->EPawn->AReactLeft_Light;
        } else {
            RightAnim = AI->EPawn->AReactRight;
            LeftAnim = AI->EPawn->AReactLeft;
        }
        UBOOL bPlayAnim = 0;
        UBOOL bNormalRate = 0;
        UBOOL bKeepFocus = 0;
        UBOOL bUseEnd = 0;
        UBOOL bLookDuring = 0;
        UBOOL bFirstReaction = 0;
        UBOOL bAdditive = 0;
        FLOAT WaitTime = 1.0f;

        FVector ToFocus = Focus - AI->EPawn->Location;
        FVector Direction = ToFocus;
        ToFocus.Z = 0.0f;
        ToFocus = ToFocus.SafeNormal();
        FVector Facing = AI->EPawn->Rotation.Vector();
        Facing = Facing.SafeNormal();
        UBOOL bRight = UprightCross(Facing, ToFocus).Z > 0.0f;
        FLOAT Angle = (FLOAT)(appAcos(ToFocus | Facing) * (180.0 / PI));
        FLOAT Alpha;
        if (StressLevel == 1 || StressLevel == 2) {
            if (Angle < 90.0f) {
                Alpha = Angle / 90.0f;
                StartFraction = Alpha * 0.3f;
            } else {
                Alpha = (Angle - 90.0f) / 90.0f;
                StartFraction = Alpha * 0.66f + 0.3f;
            }
        } else {
            StartFraction = 0.0f;
        }

        UBOOL bSteep = 0;
        if (AI->bFlashlight) {
            FVector Flat = Direction;
            Flat.Z = AI->EPawn->Location.Z;
            FLOAT Slope = AngleBetween(Direction.SafeNormal(), Flat.SafeNormal());
            bSteep = Abs(Slope) > 35.0f ? true : false;
        }
        UBOOL bInTransition = 0;
        if (AI->m_pTransitionController->IsInTransition()) {
            INT Type = AI->m_pTransitionController->m_CommandStack(0).m_eCurrentTransitionType;
            if (Type == etcTurnOnSpot || Type == etcStartWalk || Type == etcStartRun
                || Type == etc180Turn)
                bInTransition = 1;
        }

        switch (StressLevel) {
        case 0: {
            bPlayAnim = 0;
            bNormalRate = 1;
            bKeepFocus = 0;
            bUseEnd = 0;
            bFirstReaction = 1;
            WaitTime = 2.0f;
            FVector Side;
            if (bRight)
                Side = ((FVectorAxisTurn &)Facing).TurnAroundAxis((FLOAT)(PI / 4),
                    FVector(0, 0, 1.0f));
            else
                Side = ((FVectorAxisTurn &)Facing).TurnAroundAxis((FLOAT)(-PI / 4),
                    FVector(0, 0, 1.0f));
            Focus = AI->EPawn->Location + Side * 500.0f;
            Focus.Z += 200.0f;
            USkeletalMeshInstance *Mesh = (USkeletalMeshInstance *)AI->EPawn->MeshInstance;
            if (Mesh) {
                FLOAT Alpha4 = Mesh->GetBlendAlpha(4);
                FLOAT Alpha15 = Mesh->GetBlendAlpha(15);
                if (!(AI->EPawn->Velocity.SizeSquared2D() > 10.0f
                        && (Alpha4 > 0.0f || Alpha15 > 0.0f))
                    && AI->EPawn->bAdditiveSet) {
                    StartFraction = Mesh->GetActiveAnimFrame(0);
                    WaitAnim = Mesh->GetActiveAnimSequence(0);
                    bAdditive = 1;
                }
            }
            if (AI->GoalList->pHead->eType == GOAL_Patrol) {
                AI->GoalList->pHead->bDontReinitializeGoal = 1;
                AI->GoalList->pHead->Direction = AI->EPawn->Location;
            }
            break;
        }
        case 1:
            if (!bIsCivilian)
                bPlayAnim = 1;
            bNormalRate = 1;
            bKeepFocus = 0;
            if (Angle < 45.0f || bInTransition) {
                ReactAnim = AI->EPawn->AReactFront;
                StartFraction = 0.0f;
                bLookDuring = 1;
                if (bSteep)
                    WaitTime = 3.0f;
            } else {
                Focus = GDefaultVector;
                ReactAnim = bRight ? RightAnim : LeftAnim;
                WaitAnim = ReactAnim;
            }
            bUseEnd = 0;
            break;
        case 2:
            if (!bIsCivilian)
                bPlayAnim = 1;
            bNormalRate = 0;
            bKeepFocus = 0;
            if (Angle < 45.0f || bInTransition) {
                ReactAnim = AI->EPawn->AReactFront;
                StartFraction = 0.0f;
                if (bSteep)
                    WaitTime = 3.0f;
            } else {
                Focus = GDefaultVector;
                ReactAnim = bRight ? RightAnim : LeftAnim;
                WaitAnim = ReactAnim;
            }
            bUseEnd = 0;
            break;
        case 3:
            bPlayAnim = 1;
            bNormalRate = 1;
            bKeepFocus = 1;
            if (AI->EPawn->WeaponHandedness == 1)
                bOneHanded = 1;
            if (Angle < 45.0f || bInTransition && bIsCivilian)
                ReactAnim = AI->EPawn->AReactStressedFront;
            else if (Angle > 135.0f)
                ReactAnim = AI->EPawn->AReactStressedBack;
            else if (bRight)
                ReactAnim = AI->EPawn->AReactStressedRight;
            else
                ReactAnim = AI->EPawn->AReactStressedLeft;
            FastAnim = AI->EPawn->AReactFast;
            if (bSteep)
                WaitTime = 3.0f;
            bUseEnd = 1;
            break;
        }

        if (AI->GoalList && LookAnim == NAME_None)
            AI->GoalList->ResetReactions();
        if (bPlayAnim) {
            FVector EndLocation;
            if (bUseEnd && !CanPlayReaction(ReactAnim, EndLocation)) {
                if (FastAnim == NAME_None)
                    return;
                ReactAnim = FastAnim;
                bUseEnd = 0;
                if (AI->EPawn->CurrentWeapon && AI->EPawn->HandItem != AI->EPawn->CurrentWeapon) {
                    AI->GoalList->AbsolutelyResetGoal(FName(L"IDTransition"), GOAL_Anim,
                        AI->EPawn->AReacStGDFd);
                    AI->GoalList->AbsolutelyResetGoal(FName(L"IDTransition"), GOAL_Anim,
                        AI->EPawn->AReacStGDFd_Light);
                    AI->EPawn->eventAttachWeaponToHand(0);
                }
            } else if (StressLevel == 3) {
                if (AI && AI->GoalList) {
                    AI->GoalList->AbsolutelyResetGoal(FName(L"IDTransition"), GOAL_Anim,
                        AI->EPawn->AReacStGDFd);
                    AI->GoalList->AbsolutelyResetGoal(FName(L"IDTransition"), GOAL_Anim,
                        AI->EPawn->AReacStGDFd_Light);
                }
            }
            UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
            Goal->GoalID = NAME_DefaultReact;
            Goal->eType = GOAL_Anim;
            Goal->Priority = 30;
            Goal->Anim = ReactAnim;
            Goal->Target = Target;
            Goal->Focus = Focus;
            Goal->IndexB = -1;
            Goal->bFlagF = 1;
            Goal->bFlagJ = bInTransition;
            Goal->bFlagI = bOneHanded;
            Goal->bFlagG = bLookDuring;
            Goal->fValueD = StartFraction;
            Goal->fValueC = bNormalRate ? 1.0f : 3.0f;
            Goal->bFlag = bUseEnd;
            Goal->IndexC = 1;
            if (Flare && !Flare->bHidden) {
                Goal->AnimB = AI->EPawn->AFlareArmUp;
                Goal->TagF = AI->EPawn->FlareBlendBone;
                Goal->fValueF = 1.0f;
                Goal->IndexD = 18;
            }
            Goal->bFlagC = 1;
            if (AI->EPawn->bIsCrouched)
                Goal->fValueE = 0.4f;
            else
                Goal->fValueE = 0.2f;
            AI->EPawn->m_pDummy->eventClearLocation();
            if (bUseEnd) {
                Goal->bFlagM = 1;
                Goal->FocusB = EndLocation;
            }
            AI->AddGoal(Goal, 0);
        } else if (bIsCivilian && !bInTransition && !bAdditive) {
            UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
            Goal->GoalID = FName(L"IDTransition");
            Goal->eType = GOAL_Wait;
            Goal->Priority = 31;
            Goal->fValue = 0.1f;
            Goal->Focus = AIEvent.EventLocation;
            Goal->WaitFlag = MOVE_StandWalk;
            Goal->MoveFlag = MOVE_StandWalk;
            AI->AddGoal(Goal, 0);
            return;
        }

        UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
        Goal->GoalID = s_ReacWait;
        Goal->eType = GOAL_Wait;
        Goal->Priority = 29;
        Goal->Focus = Focus;
        Goal->fValue = WaitTime;
        Goal->fValueD = StartFraction;
        Goal->Anim = WaitAnim;
        Goal->bFlagF = 1;
        Goal->bFlagC = bKeepFocus;
        Goal->bFlagH = bFirstReaction;
        if (Flare && !Flare->bHidden) {
            Goal->AnimB = AI->EPawn->AFlareArmUp;
            Goal->Tag = AI->EPawn->FlareBlendBone;
            Goal->IndexD = 18;
        }
        AI->AddGoal(Goal, 0);
    }
}

// AEPattern::execReaction (0x295480) -- script native 1485.
void AEPatternReactions::execReaction(FFrame &Stack, void *const Result)
{
    FEAIEvent AIEventT;
    GPropAddr = 0;
    Stack.Step(Stack.Object, &AIEventT);
    FEAIEvent *AIEvent = GPropAddr ? (FEAIEvent *)GPropAddr : &AIEventT;
    P_FINISH;

    Reaction(*AIEvent);
}
