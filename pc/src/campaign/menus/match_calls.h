// match_calls.h -- what the menus ask of the online service about the matches of a lobby
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_MATCH_CALLS_H
#define CAMPAIGN_MENUS_MATCH_CALLS_H

#include "match_settings.h"

// A match that the online service found.
struct FFoundSettings {
    INT bPassword;
    FMatchSettings Settings;                        // 0x04
    INT Ping;                                       // 0x8d0
};

// What went wrong: the part of the service and the number of the error there.
struct FOnlineError {
    INT Source;
    INT Number;
};

enum {
    ERRORSOURCE_Service = 4,
    ERROR_Disconnected = 2,                         // of the service
    ERROR_MatchGone = 38
};

// The online service calls these for each match of the lobby. Context is what the page registered.
typedef void (*MatchFoundFunction)(void *Context, INT Match, INT Lobby, const ANSICHAR *Name, INT PlayerCount,
                                   const FFoundSettings *Found, const ANSICHAR *Version);
typedef void (*MatchRemovedFunction)(void *Context, INT Match);

void SetMatchFoundFunction(void *Context, MatchFoundFunction Function);         // 0x1a4450
void SetMatchRemovedFunction(void *Context, MatchRemovedFunction Function);     // 0x1a4470
bool GetJoinedMatch(INT *Match, INT *unk_2, INT *unk_3, ANSICHAR **Name, FMatchSettings *Settings);     // 0x1a4510
bool JoinOnlineMatch(INT Match, const ANSICHAR *Password);                      // 0x1a4540
void LeaveOnlineMatch(INT Match, bool bForGood);                                // 0x1a4560
// The addresses of the host as the internet and as his own network know them.
bool GetMatchAddresses(INT Match, ANSICHAR *Address, ANSICHAR *LocalAddress);   // 0x1a4990
void GetProgramVersion(ANSICHAR *Version);                                      // 0x1a49d0

bool GetOnlineError(FOnlineError *Error);                                       // 0x1a40d0
void GetOnlineErrorText(INT Source, INT Number, TCHAR *Text);                   // 0x1a4110
void ClearOnlineError();                                                        // 0x1a4100
bool IsOnlineServiceBusy();                                                     // 0x1a4160
bool LeaveLobby();                                                              // 0x1a43a0
void DisconnectOnlineService();                                                 // 0x1a4920

extern bool GMatchSearchRunning;                    // 0x111fa6e2, the first match that fits is joined

#endif // CAMPAIGN_MENUS_MATCH_CALLS_H
