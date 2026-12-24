// swinging_door_methods.cpp -- AESwingingDoor: doors that swing
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../../actor/pawns.h"
#include "../../actor/level_infos.h"
#include "../../engine/rotation_component.h"
#include "../../level/level.h"
#include "../../mesh/static_mesh.h"
#include "../mission/echelon_game_info.h"
#include "../interactions/door_interaction.h"
#include "../player/echelon_player_controller.h"
#include "knob.h"
#include "key_pad.h"
#include "swinging_door.h"

// AESwingingDoor::execIsLinked: script native. Whether something opens the door from afar.
void AESwingingDoor::execIsLinked(FFrame &Stack, void *const Result)
{
    P_FINISH;
    *(UBOOL *)Result = FrontOpener || BackOpener;
}

// AESwingingDoor::execCheckEncroachedObject: script native. The door touches an object while it
// moves. A door that is kicked open hurts a character and throws it back.
void AESwingingDoor::execCheckEncroachedObject(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Other);
    P_FINISH;
    *(UBOOL *)Result = 0;
    if (Other && Other->bIsPawn) {
        if (Other->bIsPlayerPawn) {
            LastTimePlayerEncroach = Level->TimeSeconds;
            EncroachedPawn = (AEPawn *)Other;
        }
        if (Instigator && Other == Instigator && Instigator->bIsNPCPawn) {
            *(UBOOL *)Result = 1;
            return;
        }
        if (Instigator && Other != Instigator && eStatus == DST_Closing) {
            eventMakeGroupReturn(Other);
            return;
        }
        if (bInterpolating && eStatus == DST_Opening && handle->Interaction
            && Cast<AEDoorInteraction>(handle->Interaction)->MyActionType == DACT_Bash) {
            FCoords Coords = ToWorld();
            FVector Dir = GetLocationSide(Other->Location) == eSide_Front ? -Coords.YAxis
                : Coords.YAxis;
            FVector &Velocity = Other->Velocity;
            FVector Push = Dir * 300.0f;
            Velocity.X += Push.X;
            Velocity.Y += Push.Y;
            Velocity.Z += Push.Z;
            AEchelonGameInfo *Game = (AEchelonGameInfo *)Level->Game;
            UBOOL bFriendlyFire = Game->b_friendlyFire;
            Game->b_friendlyFire = 1;
            Other->eventTakeDamage(Other->bIsPlayerPawn ? 2000 : 0, Instigator, Other->Location,
                Dir,
                                   Dir * 8000.0f, Other->bIsPlayerPawn ? 8 : 5, 1);
            Game->b_friendlyFire = bFriendlyFire;
            StopRigidBody();
            *(UBOOL *)Result = 1;
        }
    }
}

// AESwingingDoor::PostBeginPlay: overrides the function of AEBaseDoor. Hangs the handle on the
// door.
void AESwingingDoor::PostBeginPlay()
{
    AEBaseDoor::PostBeginPlay();

    handle = (AEKnob *)XLevel->SpawnActor(
        AEKnob::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0), 0, 0, 0, this);
    handle->SetStaticMesh(HandleType == 0 ? HandleMesh : 0);

    UStaticMesh *Mesh = CollisionPrimitive ? CollisionPrimitive : StaticMesh;
    FBox Box = Mesh->GetRenderBoundingBox(this);
    handle->SetLocation(ToWorld(FVector(100.0f, 0, Box.Min.Z * DrawScale * DrawScale3D.Z + 95.0f)));
    handle->SetRotation(Rotation);
    handle->SetBase(this);
    handle->RotationComponent =
        ConstructObject<URotationComponent>(URotationComponent::StaticClass(), handle->GetOuter());
    handle->RotationComponent->RotationRate = FRotator(75000, 75000, 75000);
    handle->RotationComponent->bRotateToDesired = 1;
}

// AESwingingDoor::GetActions: overrides the virtual function in slot 191. Says what a character can
// do with the door: open it, open it quietly, bash it, break the lock, close it, pick the lock and
// look below it.
void AESwingingDoor::GetActions(APawn *pawn, stDoorAction &op, stDoorAction &st, stDoorAction &ba,
    stDoorAction &br,
    stDoorAction &cl, stDoorAction &pi, stDoorAction &opt)
{
    eDoorSide Side = GetLocationSide(pawn->Location);
    AEPlayerController *EPC = pawn && pawn->bIsPlayerPawn
        && pawn->Controller ? (AEPlayerController *)pawn->Controller : 0;
    static FName s_Carry(L"s_Carry", FNAME_Intrinsic);
    UBOOL bCarry = EPC && EPC->IsInState(s_Carry);
    switch (eStatus) {
    case DST_Closed:
        if (!IsLocked((AEPawn *)pawn)) {
            op.bDoAction = 1;
            st.bDoAction = !NoStealthOpening;
            ba.bDoAction = Usable;
            if (bCarry) {
                ba.bDoAction = 0;
                st.bDoAction = 0;
            }
        } else {
            UBOOL bPickable = LockPickRestriction == eSide_None ? 1 : Side == LockPickRestriction;
            pi.bDoAction = bPickable;
            br.bDoAction = bPickable;
            if (bCarry)
                br.bDoAction = 0;
        }
        if (EPC && (EPC->bStripped || EPC->m_useTarget)) {
            opt.bDoAction = 0;
            pi.bDoAction = 0;
            br.bDoAction = 0;
        } else if (bCarry)
            opt.bDoAction = 0;
        else
            opt.bDoAction = !NoOpticCable;
        break;
    case DST_Opened:
        cl.bDoAction = 1;
        break;
    case DST_Closing:
        op.bDoAction = 1;
        break;
    case DST_Opening:
        op.bDoAction = ba.bDoAction = Physics == 6;
        cl.bDoAction = Physics != 6;
        break;
    }
}

// AESwingingDoor::UpdateOpeners: the door has docks when a key pad opens it.
void AESwingingDoor::UpdateOpeners()
{
    if (FrontOpener && FrontOpener->IsA(AEKeyPad::StaticClass()) ||
        BackOpener && BackOpener->IsA(AEKeyPad::StaticClass())) {
        UpdateDock(&PrimDockStation, PrimDockMesh, 1);
        UpdateDock(&SecDockStation, SecDockMesh, 0);
        HandleType = 1;
        return;
    }
    if (PrimDockStation) {
        XLevel->DestroyActor(PrimDockStation);
        PrimDockStation = 0;
    }
    if (SecDockStation) {
        XLevel->DestroyActor(SecDockStation);
        SecDockStation = 0;
    }
    if (HandleType == 1)
        HandleType = 0;
}
