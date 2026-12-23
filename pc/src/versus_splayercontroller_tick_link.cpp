// versus_splayercontroller_tick_link.cpp -- functions the player controller's tick calls
//
// Linked beside versus_splayercontroller_tick.cpp, whose code depends on where these functions take
// their arguments. The events are those of the recorded units in versus_script_event_thunks.cpp and
// its siblings, on the classes whose scripts declare them. Never a unit.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_splayercontroller_tick_layout.h"

struct APlayerController_eventPunkBusterCheckPlayer_Parms {
    FString _globalId;
};

// Engine.PlayerController.PunkBusterCheckPlayer, 0x1b2750
void ASPlayerController::eventPunkBusterCheckPlayer(const FString &_globalId)
{
    APlayerController_eventPunkBusterCheckPlayer_Parms Parms;
    Parms._globalId = _globalId;
    ProcessEvent(FindFunctionChecked(NAME_PunkBusterCheckPlayer, 0), &Parms, 0);
}

struct ASPlayerController_eventtravelFinished_Parms {
    INT key1;
    INT key2;
};

// SBase.SPlayerController.travelFinished, 0x1b2720
void ASPlayerController::eventtravelFinished(INT key1, INT key2)
{
    ASPlayerController_eventtravelFinished_Parms Parms;
    Parms.key1 = key1;
    Parms.key2 = key2;
    ProcessEvent(FindFunctionChecked(NAME_travelFinished, 0), &Parms, 0);
}

struct ASPlayerController_eventPlayerAreReady_Parms {
    ASPlayerController *Other;
};

// SBase.SPlayerController.PlayerAreReady, 0x1b26f0
void ASPlayerController::eventPlayerAreReady(ASPlayerController *Other)
{
    ASPlayerController_eventPlayerAreReady_Parms Parms;
    Parms.Other = Other;
    ProcessEvent(FindFunctionChecked(NAME_PlayerAreReady, 0), &Parms, 0);
}

struct UTravelNotify_eventInfoEventLAN_Parms {
    BYTE Info;
};

class UTravelNotify : public UObject {
public:
    void eventInfoEventLAN(BYTE Info);
};

// The travel notice event InfoEventLAN, 0xedce0
__declspec(noinline) void UTravelNotify::eventInfoEventLAN(BYTE Info)
{
    UTravelNotify_eventInfoEventLAN_Parms Parms;
    Parms.Info = Info;
    ProcessEvent(FindFunctionChecked(NAME_InfoEventLAN, 0), &Parms, 0);
}

// SBase.SBasePawn.SendActions, which retail only has inside ASPlayerController::Tick
void ASBasePawn::eventSendActions()
{
    ProcessEvent(FindFunctionChecked(NAME_SendActions, 0), 0, 0);
}

// ASBasePawn::ActionsWereSent, 0x1d67a0
void ASBasePawn::ActionsWereSent()
{
    if (iNbAction > 0) {
        fRepTimeOfLastActionChange = Level->TimeSeconds;
        if (Controller && Controller->RemoteRole != ROLE_AutonomousProxy)
            iNbActionForDistantClient = iNbActionInTable;
        else
            iNbActionForDistantClient = iNbAction;
    }
    iNbActionsSent = iNbActionInTable;
    iNbAction = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_SPlayerTickLink(ASPlayerController *A, UTravelNotify *N, const FString *Text, INT K)
{
    A->eventPunkBusterCheckPlayer(Text[0]);
    A[1].eventPunkBusterCheckPlayer(Text[1]);
    A->eventtravelFinished(K, K + 1);
    A->eventPlayerAreReady(A + 1);
    N->eventInfoEventLAN((BYTE)K);
    A->SBPawn->ActionsWereSent();
}
