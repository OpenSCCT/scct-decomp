// client_link.cpp -- the script class SBase.SLANClientLink: the list of the servers on
// the local network, how the client asks for them and how it reads their answers
#include "lan_links.h"
#include "../../core/array_destroy.h"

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

// AUdpLink::sendData
inline void AUdpLink::sendData(void *data, int dataSize, DWORD addr, DWORD port)
{
    if (GetSocket() != INVALID_SOCKET) {
        sockaddr_in Addr;
        Addr.sin_family = AF_INET;
        Addr.sin_port = htons(Port);
        Addr.sin_addr.S_un.S_addr = htonl(addr);
        INT SentBytes = sendto(GetSocket(), (char *)data, dataSize, 0, (sockaddr *)&Addr,
            sizeof(Addr));
        if (SentBytes == SOCKET_ERROR)
            SocketErrorText(WSAGetLastError());
    }
}

// The found field when it is a function, otherwise nothing. Name invented; game/lan/lan_links.h has
// the same test as one expression, which leaves other registers to the loop below.
inline UFunction *AsFunction(UObject *Found)
{
    if (Found && (Found->Class->ClassFlags & CLASS_IsAUFunction))
        return (UFunction *)Found;
    return 0;
}

// UObject::FindFunctionChecked: finds a script function in the object's state, then in its class.
inline UFunction *UObject::FindFunctionChecked(FName InName, INT Global)
{
    if (!GIsScriptable)
        return 0;
    return AsFunction(FindObjectField(InName, Global));
}

// ASLANClientLink::eventEventSLANClientLink
inline void ASLANClientLink::eventEventSLANClientLink(BYTE EventType)
{
    SLANClientLink_eventEventSLANClientLink_Parms Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_EventSLANClientLink), &Parms, 0);
}

// ASLANClientLink::execPingServers: forgets the servers not heard of for two seconds, then asks all
// servers to answer.
void ASLANClientLink::execPingServers(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    BYTE bDeleted = 0;
    INT Count, i;
    do {
        Count = GLanServers.Num();
        for (i = 0; i < GLanServers.Num(); i++) {
            if (appSeconds() - GLanServers(i).LastSeenTime > 2.0) {
                GLanServers.Remove(i);
                NbServers--;
                bDeleted = 1;
                break;
            }
        }
    } while (i != Count);
    if (bDeleted) {
        eventEventSLANClientLink(EVTSLANClientLink_SERVER_DELETED);
    }

    FLanPing Ping;
    appStrcpy(Ping.Tag, L"SCLIPING");
    for (DWORD j = 0; j < NONCE_BYTES; j++)
        Ping.Nonce[j] = appRand();
    appMemcpy(&sentNonce[nonceId * NONCE_BYTES], Ping.Nonce, NONCE_BYTES);
    nonceId = (nonceId + 1) % nbNonceToRemember;
    nbSentNonce++;
    Ping.NonceSize = NONCE_BYTES;
    Ping.SendTime = XLevel->TimeSeconds;
    sendData(&Ping, sizeof(Ping), BroadcastAddr, LAN_PORT);
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_LanClient(Native *Natives)
{
    Escape(GNatives);
    Natives[0] = (Native)&ASLANClientLink::execPingServers;
}
