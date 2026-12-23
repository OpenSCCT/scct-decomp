// versus_splayercontroller_hear_players.cpp -- whom a player lying on the ground can hear
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_splayercontroller_tick_layout.h"

#define NUM_CHATS 3     // the size of PCChattingWith

inline FLOAT Dist(const FVector &A, const FVector &B)
{
    return appSqrt((A - B).SizeSquared());
}

struct ASPlayerController_eventHearPC_Parms {
    ASPlayerController *PCToTalkWith;
    UBOOL               bHear;
};

// SBase.SPlayerController.HearPC
inline void ASPlayerController::eventHearPC(ASPlayerController *PCToTalkWith, UBOOL bHear)
{
    ASPlayerController_eventHearPC_Parms Parms;
    Parms.PCToTalkWith = PCToTalkWith;
    Parms.bHear = bHear;
    ProcessEvent(FindFunctionChecked(NAME_HearPC, 0), &Parms, 0);
}

// Whether this player already talks with Other. Name invented; retail only has it inline.
inline UBOOL ASPlayerController::IsChattingWith(ASPlayerController *Other)
{
    for (INT i = 0; i < NUM_CHATS; i++)
        if (PCChattingWith[i] && Other == PCChattingWith[i])
            return 1;
    return 0;
}

// Starts and ends the talks with the players of the other side near this one's pawn, 0x1b11c0.
// Name invented.
void ASPlayerController::UpdatePlayersHeard()
{
    INT i;
    for (i = 0; i < NUM_CHATS; i++) {
        ASPlayerController *Other = PCChattingWith[i];
        if (Other && Other->Pawn && Pawn && Other->SPawnType != SPawnType
                && (Dist(Other->Pawn->Location, Pawn->Location) > fDistToTalkWhenOnGround
                    || !Other->bSpecialsChat)) {
            eventHearPC(Other, 0);
            PCChattingWith[i] = 0;
        }
    }

    for (i = 0; i < XLevel->ActorLists[1].Actors.Num(); i++) {
        ASPlayerController *Other = (ASPlayerController *)XLevel->ActorLists[1].Actors(i);
        if (Other && Other->SPawnType != SPawnType && Other->Pawn && Pawn && Pawn->Health > 0
                && Dist(Other->Pawn->Location, Pawn->Location) < fDistToTalkWhenOnGround
                && Other->bSpecialsChat > 0) {
            if (IsChattingWith(Other))
                continue;
            for (INT j = 0; j < NUM_CHATS; j++)
                if (!PCChattingWith[j]) {
                    PCChattingWith[j] = Other;
                    eventHearPC(Other, 1);
                    break;
                }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_HearPlayers(ASPlayerController *Controller)
{
    Controller->UpdatePlayersHeard();
}
