// ABaseCivilian: what a civilian or soldier does in each tick, and how it tells others of what it saw.

#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../core/compiled_out_check.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../objects/base_door.h"
#include "../objects/gameplay_object.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "civilian_views.h"
#include "goal.h"
#include "nav_mesh_views.h"
#include "pattern.h"
#include "search_manager.h"
#include "mesh_fade_views.h"

// ABaseCivilian::execGetPlayerVisiblePoint (0x3b340): script native 3477, named by the script package.
void ABaseCivilian::execGetPlayerVisiblePoint(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Target);
    P_GET_VECTOR(Src);
    P_GET_VECTOR_REF(Dest);
    P_GET_FLOAT_OPTX(fDistFromSrc, 10000.0f);
    P_FINISH;

TArray<INT> Visible;
    UENavMesh *NavMesh = AI->CurrentNavMesh;
    *(DWORD *)Result = 0;
    TArray<INT> Near;
    TArray<INT> Far;
    TArray<AEPawn *> Members;
    *Dest = GDefaultVector;
    FLOAT Nearest = 10000.0f;
    AI->AIManager->GetVisibleTriangles(NavMesh, AI->CurrentSubNavMesh, (AEPawn *)Target, Src, 150.0f, 0x40000000,
        Visible);
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    if (Visible.Num() > 0) {
        for (INT i = 0; i < Visible.Num(); i++) {
            FVector Center = NavMesh->Triangles(Visible(i)).Center;
            check(AI);
            UBOOL bFree = 1;
            for (INT j = 0; j < Members.Num(); j++) {
                FVector Place = GDefaultVector;
                AEAIController *Member = (AEAIController *)Members(j)->Controller;
                if (Member->GoalList && Member->GoalList->pHead)
                    Place = Member->GoalList->pHead->Location;
                if (Place == GDefaultVector)
                    Place = Member->EPawn->Location;
                if ((Center - Place).Size() < 300.0f)
                    bFree = 0;
            }
            check(AI);
            if (bFree) {
                if ((NavMesh->Triangles(Visible(i)).Center - Src).Size2D() <= fDistFromSrc)
                    Near.AddItem(Visible(i));
                else
                    Far.AddItem(Visible(i));
            }
        }
    }
    for (INT i = 0; i < Near.Num(); i++) {
        FLOAT Distance = (NavMesh->Triangles(Near(i)).Center - AI->EPawn->Location).Size2D();
        if (Distance < Nearest) {
            Nearest = Distance;
            *Dest = NavMesh->Triangles(Near(i)).Center;
        }
    }
    if (*Dest == GDefaultVector) {
        for (INT i = 0; i < Far.Num(); i++) {
            FLOAT Distance = (NavMesh->Triangles(Far(i)).Center - AI->EPawn->Location).Size2D();
            if (Distance < Nearest) {
                Nearest = Distance;
                *Dest = NavMesh->Triangles(Far(i)).Center;
            }
        }
    }
    if (*Dest != GDefaultVector)
        *(DWORD *)Result = 1;
}

// ABaseCivilian::SetSearchAwareness (0x3b920): the method behind the script function of this name.
void ABaseCivilianView::SetSearchAwareness()
{
    static FName ONMShoot(L"ONMShoot", FNAME_Intrinsic);
    static FName IDLookSearchFriend(L"IDLookSearchFriend", FNAME_Intrinsic);

    if (AI->AIManager->IsMyTurn(AI, AI->AIManager->AICtrlAwarenessList, 0) && bInSearch && IsStressed() && !Leader &&
        StateEvent.EventTarget && StateEvent.EventTarget->bIsPlayerPawn && StateEvent.EventType) {
        TArray<AEPawn *> Members;
        FCheckResult Hit(1.0f);
        AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
        if (Members.Num()) {
            if (iCurrentMember >= Members.Num())
                iCurrentMember = 0;
            AEAIController *Member = (AEAIController *)Members(iCurrentMember)->Controller;
            if (Member->Pattern && !Member->Pattern->Leader &&
                (!Member->Pattern->bInSearch || !Member->Pattern->StateEvent.EventType) &&
                !Member->Pattern->bInAttack && CurrentNPCChokeZone == Member->Pattern->CurrentNPCChokeZone &&
                AI->GoalList && AI->GoalList->pHead && !Member->bLadderMode && !Member->bDoorMode) {
                FVector Eye;
                FVector View;
                Member->EPawn->GetEyeInfo(Eye, View);
                const FVector &Place = Member->EPawn->Location;
                const FVector &Event = StateEvent.EventLocation;
                FVector Way(Place.X - Event.X, Place.Y - Event.Y, Place.Z - Event.Z);
if (Way.Size() < 600.0f ||
                    AI->GoalList->pHead->GoalID == ONMShoot ||
                    Member->GoalList->pHead->GoalID == IDLookSearchFriend) {
                    XLevel->SingleLineCheck(Hit, Member->EPawn, StateEvent.EventLocation, Eye, 0x80008, GDefaultVector, 0, 0);
                    if (!Hit.Actor || Hit.Actor == StateEvent.EventTarget) {
                        Member->AIEvent.EventType = 0x9c;
                        Member->AIEvent.EventLocation = StateEvent.EventLocation;
                        Member->AIEvent.EventTarget = StateEvent.EventTarget;
                        Member->AIManager->AIEventCallBack(Member, Member->AIEvent);
                    }
                }
            }
            iCurrentMember++;
        }
    }
}

// ABaseCivilian::Tick (0x3bc20): virtual function 44, named after that of AActor.
UBOOL ABaseCivilian::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    AEPattern::Tick(DeltaTime, TickType);
    if (!AI || AI->bPendingDelete || (AI->EPawn && AI->EPawn->bDisableAI && AI->EPawn->IsReallyDisable()))
        return 1;
    CurrentNPCChokeZone = AI->CurrentNavMesh->FindZoneOfTriangle(AI->CurrentNavIndex, CurrentNPCChokeZone);
    UBOOL bWasStressed = IsStressed();
    AEPawn *Partner = Leader ? Leader : Follower;
    if (Partner) {
        AEAIController *Other = (AEAIController *)Partner->Controller;
        if (Other && Other->Pattern && Other->EPawn && !Other->EPawn->bCannotStress)
            Stress_ReactionStep = Max(Stress_ReactionStep, Other->Pattern->Stress_ReactionStep);
    }
    if (!IsStressed())
        ((ABaseCivilianView *)this)->ShareTeamStress();
    if (!bWasStressed && IsStressed())
        CheckForDrawGun(0);
    if (bInAttack)
        bWasAlreadyInAttack = 1;
    if (LockTimeFocus >= 0.0f)
        LockTimeFocus -= DeltaTime;
    if (AI && AI->EPawn && AI->EPawn->Mesh) {
        USkeletalMeshInstanceFades *Instance =
            (USkeletalMeshInstanceFades *)Cast<USkeletalMeshInstance>(AI->EPawn->Mesh->MeshGetInstance(AI->EPawn));
        if (Instance) {
            if (bInAttack && AI->EPawn->Velocity.Size() > 0.0f) {
                Instance->SetIKFade(10.0f, 10.0f);
                return 1;
            }
            if (!bInAttack && !AI->EPawn->bGunUp) {
                if (bInSearch) {
                    Instance->SetIKFade(5.0f, 5.0f);
                    return 1;
                }
                Instance->SetIKFade(1.0f, 1.0f);
                return 1;
            }
            Instance->SetIKFade(20.0f, 20.0f);
        }
    }
    return 1;
}
