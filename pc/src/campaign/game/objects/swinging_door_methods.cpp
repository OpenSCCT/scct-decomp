// swinging_door_methods.cpp -- AESwingingDoor: doors that swing
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../../actor/pawns.h"
#include "../../actor/level_infos.h"
#include "../mission/echelon_game_info.h"
#include "../interactions/door_interaction.h"
#include "knob.h"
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
            FVector Dir = GetLocationSide(Other->Location) == eSide_Front ? -Coords.YAxis : Coords.YAxis;
            FVector &Velocity = Other->Velocity;
            FVector Push = Dir * 300.0f;
            Velocity.X += Push.X;
            Velocity.Y += Push.Y;
            Velocity.Z += Push.Z;
            AEchelonGameInfo *Game = (AEchelonGameInfo *)Level->Game;
            UBOOL bFriendlyFire = Game->b_friendlyFire;
            Game->b_friendlyFire = 1;
            Other->eventTakeDamage(Other->bIsPlayerPawn ? 2000 : 0, Instigator, Other->Location, Dir,
                                   Dir * 8000.0f, Other->bIsPlayerPawn ? 8 : 5, 1);
            Game->b_friendlyFire = bFriendlyFire;
            StopRigidBody();
            *(UBOOL *)Result = 1;
        }
    }
}
