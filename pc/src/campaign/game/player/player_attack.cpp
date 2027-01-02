// player_attack.cpp -- how AEPlayerController finds somebody or something to strike in front of the player
#include "player_controller_view.h"
#include "../../actor/actor_to_world_inline.h"
#include "../../actor/level_infos.h"
#include "../../math/vector_add.h"
#include "../objects/gameplay_object.h"

// AEPlayerController::CheckAttackSpace (0x2bee20) -- traces to the front, then to the right and to the left. It starts
// the attack when a person is there, or breaks the object there.
UBOOL AEPlayerController::CheckAttackSpace(const FVector &Front, const FVector &Right)
{
    FVector Start(0, 0, 0), End(0, 0, 0), HitLocation(0, 0, 0), HitNormal(0, 0, 0);
    FVector Extent(12.0f, 12.0f, 12.0f);
    Start = EPawn->Location;
    if (EPawn->bIsCrouched)
        Start.Z += 20.0;
    End = Start + Front * (EPawn->CollisionRadius + 50.0f);

    AActor *Hit = EPawn->TraceCheck(HitLocation, HitNormal, End, Start, GDefaultVector, 0, 3, 0, 0,
    0);
    if (Hit && Hit->bIsGamePlayObject && ((AEGameplayObject *)Hit)->bDamageable
        && ((AEGameplayObject *)Hit)->bPunchable) {
        m_targetObject = Hit;
        GotoState(FName(L"s_BreakObject", FNAME_Find));
        GotoLabel(FName(L"begin", FNAME_Find), 0, 0);
        return 1;
    }

    AActor *HighHit = EPawn->TraceCheck(HitLocation, HitNormal, End + FVector(0.0f, 0.0f, 30.0f),
    Start + FVector(0.0f, 0.0f, 30.0f), GDefaultVector, 0, 3, 0, 0, 0);
    if (HighHit && HighHit->bIsGamePlayObject && ((AEGameplayObject *)HighHit)->bDamageable
        && ((AEGameplayObject *)HighHit)->bPunchable) {
        m_targetObject = HighHit;
        GotoState(FName(L"s_BreakObject", FNAME_Find));
        GotoLabel(FName(L"begin", FNAME_Find), 0, 0);
        return 1;
    }

    AEPawn *Target;
    if (HighHit && HighHit->bIsPawn) {
        Target = (AEPawn *)HighHit;
    } else {
        AddVector(Start, Right * 10.0f);
        AddVector(End, Right * 40.0f);
        AActor *RightHit = EPawn->TraceCheck(HitLocation, HitNormal, End, Start, Extent, 0, 3, 0,
        0, 0);
        if (RightHit && RightHit->bIsPawn) {
            Target = (AEPawn *)RightHit;
        } else {
            Start -= Right * 20.0f;
            End -= Right * 80.0f;
            AActor *LeftHit = EPawn->TraceCheck(HitLocation, HitNormal, End, Start, Extent, 0, 3,
            0, 0, 0);
            if (LeftHit && LeftHit->bIsPawn)
                Target = (AEPawn *)LeftHit;
            else
                return 0;
        }
    }

    if (Level && !Level->LevelSpecs && !Target->bIsPlayerPawn && !Target->bIsMorgenholt
        && !Target->bIsFriendly
        && (!Target->Base || !Target->Base->bIsPlayerPawn)
        && !Target->IsInState(FName(L"s_Unconscious", FNAME_Find))
        && !Target->IsInState(FName(L"s_Dying", FNAME_Find))) {
        m_AttackTarget = Target;
        GotoState(FName(L"s_ShortRangeAttack", FNAME_Find));
        GotoLabel(FName(L"begin", FNAME_Find), 0, 0);
        return 1;
    }
    return 0;
}

// AEPlayerController::execCheckAttack (0x2ca780) -- script native 1298.
void AEPlayerController::execCheckAttack(FFrame &Stack, void *const Result)
{
    P_FINISH;

    UBOOL bCanAttack = 0;
    if (!bInTransition && !bInGunTransition) {
        FCoords Coords = GMath.UnitCoords * EPawn->Rotation;
        FVector Front = FVector(1.0f, 0.0f, 0.0f).TransformVectorBy(Coords);
        FVector Side = FVector(0.0f, 1.0f, 0.0f).TransformVectorBy(Coords);
        bCanAttack = CheckAttackSpace(Front, Side);
    }
    *(DWORD *)Result = bCanAttack;
}
