// versus_ubi_globals.h -- the online client and its connections
#ifndef VERSUS_UBI_GLOBALS_H
#define VERSUS_UBI_GLOBALS_H

#include "unreal_types.h"

class FGameServiceClient;
class FUbiClient;

extern FUbiClient *GUbiClient;
extern FGameServiceClient *GSocketClient;
extern unsigned int GSpareSockets[];
extern TCHAR GUbiAccountsDir[];
extern ANSICHAR GServiceVersion[];
extern _WORD GListenPort;

struct FLANPartyPacket;
class FLanServerList;
class FString;
extern int GCdKeyRequest;
extern FLOAT GRequestRetryDelays[];
extern FLOAT GRequestTimeouts[];
extern FLOAT GLadderRequestTimeout;
extern FLOAT GGroupRequestTimeout;
extern INT GTravelKey1;
extern UBOOL GConnectionAsServerOnly;    // the host itself does not play
extern bool GMatchCancelled;
extern FLANPartyPacket *LANPartyPacket;
extern FString GServerAddress;
extern FString GKnownMapName;
extern FString GKnownServerName;
extern FLanServerList GLanServers;

extern const FLOAT GStandingsInterval;
extern INT GMatchAfterLobby;

#endif
