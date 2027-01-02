// room_calls.h -- what the pages that wait for a match ask of the session and of the online service
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_ROOM_CALLS_H
#define CAMPAIGN_MENUS_ROOM_CALLS_H

#include "lobby_page_views.h"
#include "map_list.h"
#include "match_calls.h"

// A player of the session: his name and how he looks.
// VIEW: to be joined with the structure in in_game_menus.h
struct FSessionPlayer {
    FSessionPlayer();                               // 0x5c930

    TCHAR Name[20];
    BYTE bReady;                                    // 0x28
    BYTE bHasVoice;                                 // 0x29
    BYTE bHost;                                     // 0x2a
    BYTE unk_2b[5];
    BYTE Number;                                    // 0x30
    BYTE bStarted;                                  // 0x31, his game is on its way into the map
    BYTE unk_32[0xb0 - 0x32];
};

void GetLocalPlayer(FSessionPlayer *Player);                                // 0x5f160
UBOOL GetSessionPlayers(TArray<FSessionPlayer> &Players);                   // 0x63370
UBOOL SetPlayerVoice(BYTE bHasVoice, UBOOL bSend);                          // 0x5d960
UBOOL SetPlayerReady(BYTE bReady, UBOOL bSend);                             // 0x5da20
void ForgetSession();                                                       // 0x5d7d0
// Starts the clock that the two games share.
UBOOL StartSessionClock(INT unk_1, INT unk_2, INT unk_3, INT unk_4);        // 0x5dee0
void ClearSessionObjects();                                                 // 0x5d150
UBOOL SynchronizeSession();                                                 // 0x5f180
UBOOL GetHostMatch(INT *Lobby, INT *JoinedLobby, INT *Match);               // 0x5f240
void SetHostMatch(INT Lobby, INT JoinedLobby, INT Match);                   // 0x61400
UBOOL SetHostAddress(const ANSICHAR *Address, const INT *Port);             // 0x62020

// The proof that a player has a CD key.
struct FPlayerProof {
    BYTE Id[20];
};
UBOOL GetPlayerProof(BYTE Number, FPlayerProof *Proof);                     // 0x63b10
bool CheckPlayerProof(const FPlayerProof *Proof);                           // 0x1a48e0

// Each player who enters or leaves the match.
typedef void (*MatchPlayerFunction)(void *Context, const ANSICHAR *Name, INT Match, INT Lobby);
void SetPlayerAddedFunction(void *Context, MatchPlayerFunction Function);   // 0x1a44b0
void SetPlayerRemovedFunction(void *Context, MatchPlayerFunction Function); // 0x1a44d0
bool CloseMatch();                                                          // 0x1a45a0, a guess
bool OpenMatch();                                                           // 0x1a45c0, a guess
bool GetNewHostAddress(ANSICHAR *Address, INT *Port);                       // 0x1a4970
void SetMatchHost(bool bHost);                                              // 0x1a49b0, a guess
bool KickPlayer(const TCHAR *Name);                                         // 0x1a4a10
DWORD GetLobbyCount();                                                      // 0x1a4b70
bool AskForMatches();                                                       // 0x1a43f0
bool JoinLobby(INT Lobby);                                                  // 0x1a4380
const TCHAR *GetAccountName();                                              // 0x1a42a0

extern UBOOL GCoopFramesOff;                        // 0x111f55c0, a guess

// VIEW: part of CMapInfo, to be joined with map_list.h
class CMapInfoText : public CMapInfo {
public:
    FString GetLocalizationName();
    const TCHAR *GetMapName() const;
};

#endif // CAMPAIGN_MENUS_ROOM_CALLS_H
