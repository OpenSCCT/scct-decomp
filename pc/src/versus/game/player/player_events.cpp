// player_events.cpp -- two script events of the player controllers
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "../objects/devices_layout.h"

struct APlayerController_eventPunkBusterCheckPlayer_Parms {
    FString _globalId;
};

// Engine.PlayerController.PunkBusterCheckPlayer
void APlayerController::eventPunkBusterCheckPlayer(const FString &_globalId)
{
    APlayerController_eventPunkBusterCheckPlayer_Parms Parms;
    Parms._globalId = _globalId;
    ProcessEvent(FindFunctionChecked(NAME_PunkBusterCheckPlayer, 0), &Parms, 0);
}

struct ASPlayerController_eventScriptBigServerMove_Parms {
    FLOAT   TimeStamp;
    FVector InAccel;
    FVector ClientLoc;
    FVector Vel;
    INT     View;
    BYTE    DiversInfos;
    INT     Action1;
    INT     Action2;
    INT     Action3;
    INT     Action4;
    INT     Action5;
    INT     Action6;
    INT     NbAction;
};

// SBase.SPlayerController.ScriptBigServerMove
void ASPlayerController::eventScriptBigServerMove(FLOAT TimeStamp, FVector InAccel,
                                                  FVector ClientLoc, FVector Vel, INT View,
                                                  BYTE DiversInfos, INT Action1, INT Action2,
                                                  INT Action3, INT Action4, INT Action5,
                                                  INT Action6, INT NbAction)
{
    ASPlayerController_eventScriptBigServerMove_Parms Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.InAccel = InAccel;
    Parms.ClientLoc = ClientLoc;
    Parms.Vel = Vel;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.Action1 = Action1;
    Parms.Action2 = Action2;
    Parms.Action3 = Action3;
    Parms.Action4 = Action4;
    Parms.Action5 = Action5;
    Parms.Action6 = Action6;
    Parms.NbAction = NbAction;
    ProcessEvent(FindFunctionChecked(NAME_ScriptBigServerMove, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_ControllerEvents(ASPlayerController *Player, const FString *Id, const FVector *V, INT N)
{
    Player->eventPunkBusterCheckPlayer(Id[0]);
    Player[1].eventPunkBusterCheckPlayer(Id[1]);
    Player->eventScriptBigServerMove(V[0].X, V[1], V[2], V[3], N, (BYTE)N, N, N, N, N, N, N, N);
    Player[1].eventScriptBigServerMove(V[4].X, V[1], V[2], V[3], 0, 0, N, N, N, N, N, N, 1);
}
