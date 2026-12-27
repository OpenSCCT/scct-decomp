// slan_links.h -- the two ends of a game on the local network
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// FindServer, IsKnownNonce.
#ifndef VERSUS_GAME_LAN_SLAN_LINKS_H
#define VERSUS_GAME_LAN_SLAN_LINKS_H

#include "../../ipdrv/internet_links.h"
#include "../../script/script_delegate.h"
#include "../../core/string_no_init.h"

class ASPlayerController;

// SBase.SLANClientLink, 0x358 bytes
class ASLANClientLink : public AUdpLink {
public:
    enum SLANClientLinkEvent {
        EVTSLANClientLink_SERVER_ADDED,
        EVTSLANClientLink_SERVER_DELETED,
        EVTSLANClientLink_SERVER_UPDATED
    };

    virtual ~ASLANClientLink();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT FindServer(INT Addr, INT Port, UBOOL *bFound, bool bAdd);
    bool IsKnownNonce(BYTE *Nonce);

    // Events: each calls the script function of its name.
    void eventEventSLANClientLink(BYTE EventType);

    // Functions that scripts call.
    void execClearServerList(FFrame &Stack, void *const Result);
    void execGetGamePort(FFrame &Stack, void *const Result);
    void execGetIpAsString(FFrame &Stack, void *const Result);
    void execGetNbPlayerInGame(FFrame &Stack, void *const Result);
    void execGetPBEnabled(FFrame &Stack, void *const Result);
    void execGetPingTime(FFrame &Stack, void *const Result);
    void execGetServerEngineVersion(FFrame &Stack, void *const Result);
    void execGetbGamesInARowPlaying(FFrame &Stack, void *const Result);
    void execGetbMatchHasBegun(FFrame &Stack, void *const Result);
    void execPingServers(FFrame &Stack, void *const Result);
    void execReceivedBinary(FFrame &Stack, void *const Result);
    void execgetLevelName(FFrame &Stack, void *const Result);
    void execgetLevelPublicName(FFrame &Stack, void *const Result);
    void execgetMaxPlayers(FFrame &Stack, void *const Result);
    void execgetPlayerName(FFrame &Stack, void *const Result);
    void execgetTimeLimit(FFrame &Stack, void *const Result);
    void execregisterSecureKey(FFrame &Stack, void *const Result);

    INT NbServers;
    BYTE sentNonce[24];
    BYTE nonceId;
    BYTE nbNonceToRemember;
    INT nbSentNonce;
    FScriptDelegate __OnEvent__Delegate;
};

// SBase.SLANServerLink, 0x368 bytes
class ASLANServerLink : public AUdpLink {
public:
    virtual ~ASLANServerLink();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    FString eventgetPlayerName();
    FString eventgetLevelPublicName();
    FString eventgetLevelName();
    INT eventGetServerPort();
    UBOOL eventgetMatchHasBegun();
    INT eventgetMaxPlayers();
    INT eventgetNbPlayers();
    INT eventgetPBServerSetting();
    INT eventgetTimeLimit();
    void eventrefreshInfos();

    // Functions that scripts call.
    void execInit(FFrame &Stack, void *const Result);
    void execReceivedBinary(FFrame &Stack, void *const Result);
    void execStopServer(FFrame &Stack, void *const Result);

    INT MaxPlayers;
    INT nbPlayers;
    INT TimeLimit;
    BITFIELD matchHasBegun : 1;
    BITFIELD bGamesInARowPlaying : 1;
    FStringNoInit PlayerName;
    FStringNoInit LevelName;
    FStringNoInit levelPublicName;
    INT Port;
    ASPlayerController *Controller;
};

#endif
