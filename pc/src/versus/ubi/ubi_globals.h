// ubi_globals.h -- the online client and its connections
#ifndef VERSUS_UBI_UBI_GLOBALS_H
#define VERSUS_UBI_UBI_GLOBALS_H

#include "../../unreal_types.h"

class FUbiClient;

extern FUbiClient *GUbiClient;
extern FUbiClient *GReportedClient;
extern unsigned int GSpareSockets[];
extern TCHAR GUbiAccountsDir[];
extern ANSICHAR GServiceVersion[];
extern _WORD GListenPort;

struct FLANPartyPacket;
class FString;
struct FLanServer;
template<class T> class TArray;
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
extern TArray<FLanServer> GLanServers;

extern const FLOAT GStandingsInterval;
extern INT GMatchAfterLobby;

#endif
