// lan_server.h -- one entry of the list of servers on the local network
//
// The layout comes from the natives that fill and read the list; the names are invented.
#ifndef VERSUS_GAME_LAN_LAN_SERVER_H
#define VERSUS_GAME_LAN_LAN_SERVER_H

#include "../../build.h"
#include "../../../unreal_types.h"

// One server a client link has heard of.
struct FLanServer {
    INT   MaxPlayers;
    INT   NbPlayers;
    INT   TimeLimit;
    INT   bMatchHasBegun;
    INT   bGamesInARowPlaying;
    TCHAR LevelName[8];
    TCHAR LevelPublicName[32];
    TCHAR PlayerName[16];
    INT   Addr;
    INT   GamePort;
    INT   Port;
    INT   EngineVersion;
    INT   PingSum;
    INT   PingCount;
    INT   AveragePing;
    FLOAT LastSeenTime;
    INT   PBEnabled;
};

#endif // VERSUS_GAME_LAN_LAN_SERVER_H
