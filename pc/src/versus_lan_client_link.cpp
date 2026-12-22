// versus_lan_client_link.cpp -- the script class SBase.SLANClientLink: the list of the servers on
// the local network, how the client asks for them and how it reads their answers
#include "versus_lan_links.h"

// ASLANClientLink::execGetPingTime: the average of the measured round trips, -1 before the first.
void ASLANClientLink::execGetPingTime(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers) {
        INT Ping = GLanServers(i).AveragePing;
        if (Ping == -1) {
            if (GLanServers(i).PingCount)
                *(INT *)Result = Max(0, GLanServers(i).PingSum / GLanServers(i).PingCount);
            else
                *(INT *)Result = -1;
        } else
            *(INT *)Result = Max(0, Ping);
    } else
        *(INT *)Result = 0;
}

// ASLANClientLink::execGetbMatchHasBegun
void ASLANClientLink::execGetbMatchHasBegun(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers)
        *(INT *)Result = GLanServers(i).bMatchHasBegun;
    else
        *(INT *)Result = 0;
}

// ASLANClientLink::execgetMaxPlayers
void ASLANClientLink::execgetMaxPlayers(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers)
        *(INT *)Result = GLanServers(i).MaxPlayers;
    else
        *(INT *)Result = 0;
}

// ASLANClientLink::execGetNbPlayerInGame
void ASLANClientLink::execGetNbPlayerInGame(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers)
        *(INT *)Result = GLanServers(i).NbPlayers;
    else
        *(INT *)Result = 0;
}

// ASLANClientLink::execGetPBEnabled
void ASLANClientLink::execGetPBEnabled(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers)
        *(INT *)Result = GLanServers(i).PBEnabled;
    else
        *(INT *)Result = 0;
}

// ASLANClientLink::execGetIpAsString
void ASLANClientLink::execGetIpAsString(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers) {
        INT &Addr = GLanServers(i).Addr;
        *(FString *)Result = FString::Printf(L"%i.%i.%i.%i", (BYTE)(Addr >> 24),
                                             (BYTE)(Addr >> 16), (BYTE)(Addr >> 8), (BYTE)Addr);
    } else
        *(FString *)Result = FString::Printf(L"0.0.0.0");
}

// ASLANClientLink::execGetGamePort: nothing is returned for an unknown server.
void ASLANClientLink::execGetGamePort(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers)
        *(INT *)Result = GLanServers(i).GamePort;
}

// ASLANClientLink::execgetLevelName
void ASLANClientLink::execgetLevelName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers && i >= 0)
        *(FString *)Result = FString::Printf(L"%s", GLanServers(i).LevelName);
    else
        *(FString *)Result = FString::Printf(L"serverdeleted");
}

// ASLANClientLink::execgetLevelPublicName
void ASLANClientLink::execgetLevelPublicName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers)
        *(FString *)Result = FString::Printf(L"%s", GLanServers(i).LevelPublicName);
    else
        *(FString *)Result = FString::Printf(L"serverdeleted");
}

// ASLANClientLink::execgetPlayerName
void ASLANClientLink::execgetPlayerName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers)
        *(FString *)Result = FString::Printf(L"%s", GLanServers(i).PlayerName);
    else
        *(FString *)Result = FString::Printf(L"serverdeleted");
}

// ASLANClientLink::execGetServerEngineVersion: whether the server runs this engine version.
void ASLANClientLink::execGetServerEngineVersion(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;

    if (i < NbServers)
        *(INT *)Result = GLanServers(i).EngineVersion == LAN_ENGINE_VERSION;
    else
        *(INT *)Result = 0;
}

// ASLANClientLink::execClearServerList
void ASLANClientLink::execClearServerList(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    NbServers = 0;
    GLanServers.Empty();
    nonceId = 0;
    nbSentNonce = 0;
    nbNonceToRemember = 3;
}
