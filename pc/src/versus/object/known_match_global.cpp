// known_match_global.cpp -- what the game knows of the online match it joins, constructed
// at startup
//
// Recorded functions reach the members as separate globals (GKnownRoom, GKnownLobby, GKnownGroup,
// GServerAddress, GKnownMapName, GKnownServerName). One constructor for all three strings shows
// that they belong to one object. The class name and the object name are invented.
#include "../static_mesh/static_mesh_arrays.h"
#include "../core/containers.h"

struct FKnownMatch {
    INT     Room;
    INT     Lobby;
    INT     Group;
    BYTE    unk_c[0x14 - 0xc];
    FString ServerAddress;
    FString MapName;
    FString ServerName;
};

FKnownMatch GKnownMatchInfo;            // RVA 0x3bca48
