// in_game_session.h -- what the menus of a running game ask of the session over the network
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_IN_GAME_SESSION_H
#define CAMPAIGN_MENUS_IN_GAME_SESSION_H

#include "../core/containers.h"

struct FMatchSettings;
struct FSessionPlayer;

// What the two games tell each other: the number of the message and the data behind it.
enum ECoopMessage {
    COOP_Pause = 3,
    COOP_Save = 4,
    COOP_Restart = 5,
    COOP_Quit = 6,
    COOP_StartMap = 8,
    COOP_Left = 11,
    COOP_ConfirmQuit = 13
};
struct FPlayerMessage {
    _WORD Number;
};
struct FConfirmMessage {
    INT bConfirm;
    _WORD Number;
};

BYTE GetPlayerNumber();                                         // 0x5ba60, a guess
INT GetSessionRequest();                                        // 0x5b870, what RequestSession asked last
void RequestSession(const FMatchSettings *Settings, INT Request);       // 0x5d7b0
void ForgetSession();                                           // 0x5d7d0, a guess
void SendCoopMessage(INT Message, void *Data);                  // 0x5e000
void PauseCoopGame(UBOOL bPause);                               // 0x5e450
// Tell the partner how a key is used.
void SendBinding(INT Key, const FString *Command);              // 0x5e3b0
void SendBindingsEnd();                                         // 0x5e420
void ReceiveBindings(FString *Commands);                        // 0x636d0
void GetLocalPlayer(FSessionPlayer *Player);                     // 0x5f160
void GetRemotePlayer(FSessionPlayer *Player);                    // 0x63290
UBOOL IsPlayerReady(INT Player);                                // 0x639e0, to go on with the game
void SetPlayerReady(UBOOL bReady);                              // 0x5bb10
UBOOL GetSessionPlayers(TArray<FSessionPlayer> &Players);        // 0x63370

#endif // CAMPAIGN_MENUS_IN_GAME_SESSION_H
