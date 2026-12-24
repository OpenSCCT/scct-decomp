// controller_moves.cpp -- script natives of AController and APlayerController that move the pawn and choose targets
#include "../engine/game_info_class.h"
#include "../level/level.h"
#include "../math/app_math.h"
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "../script/script_frame.h"
#include "../script/script_params.h"
#include "controllers.h"
#include "info_points.h"
#include "latent_actions.h"
#include "level_infos.h"
#include "pawns.h"

// Whether a pawn still has a way to go to its end. The name is invented.
bool IsPawnMoving(APawn *Pawn);                                             // 0x184de0

// EvaluateRandomDest: rates a navigation point for AController::FindRandomDest. Dead ends win. The name is invented.
FLOAT EvaluateRandomDest(ANavigationPoint *Point)
{
    FLOAT Weight = appFrand();
    if (Point->bEndPoint)
        Weight += 1000.0f;
    return Weight;
}

// APlayerController::GetPeerEPC: the other player of a game for two, or none. The name is that of the native.
APlayerController *APlayerController::GetPeerEPC()
{
    for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++) {
        if (Level->Game->pPlayerList(i) != this)
            return Level->Game->pPlayerList(i);
    }
    return 0;
}

// APlayerController::execGetPeerEPC: the other player of a game for two. The name comes from the
// native table.
void APlayerController::execGetPeerEPC(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(APlayerController **)Result = GetPeerEPC();
}

// AController::execPickAnyTarget: the thing nearest to the line of fire that shots can hit, pawns
// apart. The name comes from the native table.
void AController::execPickAnyTarget(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(bestAim);
    P_GET_FLOAT_REF(bestDist);
    P_GET_VECTOR(FireDir);
    P_GET_VECTOR(projStart);
    P_FINISH;

    AActor *BestTarget = 0;
    for (INT i = 0; i < GetLevel()->Actors.Num(); i++) {
        AActor *Actor = GetLevel()->Actors(i);
        if (Actor && Actor->ColFlagProj && !Actor->bIsPawn) {
            FLOAT NewAim = FireDir | (Actor->Location - projStart);
            if (NewAim > 0.0f) {
                FLOAT FireDist = (Actor->Location - projStart).SizeSquared();
                if (FireDist < 4000000.0f) {
                    FireDist = appSqrt(FireDist);
                    NewAim = NewAim / FireDist;
                    if (NewAim > *bestAim && LineOfSightTo(Actor, 0)) {
                        BestTarget = Actor;
                        *bestAim = NewAim;
                        *bestDist = FireDist;
                    }
                }
            }
        }
    }
    *(AActor **)Result = BestTarget;
}

// AController::execFindRandomDest: some navigation point that the pawn can reach. The name comes from
// the native table.
void AController::execFindRandomDest(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL_OPTX(bClearPaths, 1);
    P_FINISH;

    if (Pawn) {
        if (bClearPaths)
            Pawn->ClearPaths();
        ANavigationPoint *Dest = 0;
        if (Pawn->findPathToward(0, GDefaultVector, &EvaluateRandomDest, 1, 0) > 0.0f)
            Dest = Cast<ANavigationPoint>(RouteGoal);
        *(ANavigationPoint **)Result = Dest;
    }
}

// AController::execMoveToDestination: turns and moves the pawn to the end that it was given. The name
// comes from the native table.
void AController::execMoveToDestination(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(speed);
    P_GET_UBOOL(walking);
    P_GET_NAME(inAnimToPlay);
    P_GET_FLOAT_OPTX(inAngularSpeed, 80000.0f);
    P_GET_FLOAT_OPTX(inTweening, 0.1f);
    P_FINISH;

    Pawn->AngularSpeed = inAngularSpeed;
    bWalkingBehaviour = walking;
    Pawn->LinearSpeed = speed;
    if (Pawn->Controller && (IsPawnMoving(Pawn)
        || Abs((Pawn->Rotation.Yaw & 0xffff) - (Pawn->m_orientationEnd.Yaw & 0xffff)) >= 5)) {
        GetStateFrame()->LatentAction = LATENT_MoveToDestination;
        if (inAnimToPlay != NAME_None) {
            USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Pawn->MeshInstance;
            if (Instance)
                Instance->SetChannelBone(10, NAME_None);
            Pawn->PlayAnim(10, inAnimToPlay, 1.0f, inTweening, 0, 0, 0, 0);
            Pawn->AnimBlendToAlpha(10, 1.0f, inTweening);
        }
    } else {
        Pawn->Acceleration = GDefaultVector;
        GetStateFrame()->LatentAction = 0;
        bWalkingBehaviour = 0;
    }
}
