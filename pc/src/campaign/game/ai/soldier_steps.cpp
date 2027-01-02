// soldier_steps.cpp -- what ABaseSoldier does between the states of its patterns
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../core/compiled_out_check.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../interactions/interact_object.h"
#include "../objects/base_door.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"
#include "soldier_views.h"

// ABaseSoldier::ForgetCorner (0x430e0): drops the corner the soldier was working with and notes the time. The name is
// invented; the members come from the script package.
void ABaseSoldierView::ForgetCorner()
{
    PollWorkDataCorner.Vect = GDefaultVector;
    PollWorkDataCorner.Normal = GDefaultVector;
    PollWorkDataCorner.Focus = GDefaultVector;
    PollResult = 0;
    StopPolling();
    LastTimeCoverFailed = Level->TimeSeconds;
}

// ABaseSoldier::CanHandleChokeDoor (0x43170): opens a closed door of a choke zone once. The script native of the same
// name has this work in it.
UBOOL ABaseSoldierView::CanHandleChokeDoor(AEBaseDoor *Door)
{
    if (Door && (Door->eStatus == DST_Closed || Door->eStatus == DST_Closing)) {
        if (Door->IsLocked(AI->EPawn) || !bFirstTimeChokeDoor)
            return 0;
        bFirstTimeChokeDoor = 0;
        AEInteractObject *Interaction = Door->GetInteraction(AI->EPawn);
        if (Interaction) {
            if (Door->DoorType == DTY_Swinging)
                Interaction->SetActionIdx(0);
            else
                Interaction->SetActionIdx(1);
            Interaction->Interact(AI);
        }
    }
    return 1;
}

// ABaseSoldier::PollWaitPartner (0x437c0): the latent part of the script native WaitPartner, number 1413. The name follows
// that native.
void ABaseSoldierView::PollWaitPartner(FFrame &Stack, void *const Result)
{
    if (WaitPartnerTimer < 0.0f) {
        PollResult = 0;
        GetStateFrame()->LatentAction = 0;
    } else if (AI->AISPartner->AI && ((ABaseSoldier *)AI->AISPartner->AI->Pattern)->CurrentStep >= 0) {
        if (bWaitDontCheckDistance) {
            PollResult = 1;
            GetStateFrame()->LatentAction = 0;
        } else if ((AI->AISPartner->Location - AI->EPawn->Location).Size() < 250.0f
            && AI->CurrentNavMesh->IsWayFree(AI->CurrentSubNavMesh, AI->AISPartner->Location, AI->EPawn->Location,
                GDefaultVector, 1, -1, -1)) {
            PollResult = 1;
            GetStateFrame()->LatentAction = 0;
        }
    }
}

// ABaseSoldier::ResetPattern (0x44300): virtual function 169. The name is that of the base class.
void ABaseSoldier::ResetPattern()
{
    ABaseCivilian::ResetPattern();
    if (bInAttack && AI->EPawn->KillerActor && AI->EPawn->KillerActor->bIsPlayerPawn)
        AI->UpdateEnemy(AI->EPawn->KillerActor, 0, 1, 0, 0);
    if (AI && AI->AIManager) {
        if (AI->AIManager->GrenadeThrower == AI->EPawn)
            AI->AIManager->GrenadeThrower = 0;
        AI->AIManager->SetCoverFireMode(0, AI);
    }
}

// ABaseSoldier::GetPeekView (0x443e0): virtual function 172, where the soldier looks from and to. While it fires around a
// corner the place stands one metre to the side or above. The name is invented.
void ABaseSoldierView::GetPeekView(FVector &Place, FVector &Direction)
{
    static FName PeekFire(L"s_PeekFire", FNAME_Intrinsic);
    if (AI && AI->EPawn) {
        Place = AI->EPawn->Location;
        Direction = AI->EPawn->Rotation.Vector();
    }
    if (bInAttack && IsInState(PeekFire)) {
        if (PeekCorner.bBTW)
            Direction = -Direction;
        INT Side = StateEvent.iValueB;
        if (Side == 0)
            Place += (Direction ^ FVector(0.0f, 0.0f, 1.0f)) * 100.0f;
        else if (Side == 1)
            Place += (-Direction ^ FVector(0.0f, 0.0f, 1.0f)) * 100.0f;
        else
            Place += FVector(0.0f, 0.0f, 100.0f);
    }
}

// ABaseSoldier::IsEnemyRoomFrom (0x44ca0): whether no room parts a place from where the enemy was last known. The name is
// invented.
UBOOL ABaseSoldierView::IsEnemyRoomFrom(FVector Place)
{
    for (INT i = 0; i < Level->Rooms.Num(); i++) {
        UBOOL bPlace = Level->Rooms(i)->Encompasses(Place);
        UBOOL bEnemy = Level->Rooms(i)->Encompasses(AI->EnemyInfo(AI->iEnemy).LastKnownEnemyLocation);
        UBOOL bTrace = Level->Rooms(i)->Encompasses(AI->EnemyInfo(AI->iEnemy).LastHitLocTrace);
        if (bPlace && bTrace && !bEnemy || !bPlace && !bTrace && bEnemy)
            return 0;
    }
    return 1;
}
