// lan_client_traffic.cpp -- how the script class SBase.SLANClientLink reads the answers of
// the servers on the local network

#include "lan_links.h"

// ASLANClientLink::FindServer: the index of a server in the list, which grows when bAdd is set.
INT ASLANClientLink::FindServer(INT Addr, INT Port, UBOOL *bFound, bool bAdd)
{
    for (INT i = 0; i < NbServers; i++) {
        if (GLanServers(i).Addr == Addr && GLanServers(i).Port == Port) {
            *bFound = 1;
            return i;
        }
    }
    if (bAdd) {
        GLanServers.Insert(NbServers);
        GLanServers(NbServers).PingSum = -1;
        GLanServers(NbServers).PingCount = 0;
        GLanServers(NbServers).AveragePing = -1;
        GLanServers(NbServers).LastSeenTime = (FLOAT)appSeconds();
        NbServers++;
        *bFound = 0;
        return NbServers - 1;
    }
    return -1;
}

// ASLANClientLink::IsKnownNonce: whether the client sent these bytes with a recent request.
bool ASLANClientLink::IsKnownNonce(BYTE *Nonce)
{
    for (INT i = 0; i < nbNonceToRemember; i++) {
        if (memcmp(&sentNonce[i * NONCE_BYTES], Nonce, NONCE_BYTES) == 0)
            return true;
    }
    return 0;
}

// ASLANClientLink::execReceivedBinary: a server answered or stopped.
void ASLANClientLink::execReceivedBinary(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FIpAddr, Addr);
    P_GET_INT(Count);
    P_GET_ARRAY_REF(BYTE, B, 255);
    P_FINISH;

    DOUBLE Time = XLevel->TimeSeconds;
    FLanServerInfo *Info = (FLanServerInfo *)B;
    UBOOL bFound;
    if (Info->NonceSize == NONCE_BYTES) {
        if (appStrncmp(Info->Tag, L"SSRVINFO", appStrlen(L"SSRVINFO")) == 0) {
            if (IsKnownNonce(Info->Nonce) && Info->Platform == GetPlateFormCPP()) {
                DOUBLE Ping = (Time - Info->PingSendTime
                               - (currentFrameTime * 0.5f + Info->ProcessTime)) * 1000.0;
                if (Ping < 0.0)
                    Ping = 0.0;
                INT Index = FindServer(Addr.Addr, Addr.Port, &bFound, true);
                GLanServers(Index).LastSeenTime = (FLOAT)appSeconds();
                GLanServers(Index).MaxPlayers = Info->MaxPlayers;
                GLanServers(Index).NbPlayers = Info->NbPlayers;
                GLanServers(Index).PBEnabled = Info->PBEnabled;
                GLanServers(Index).TimeLimit = Info->TimeLimit;
                GLanServers(Index).bMatchHasBegun = Info->bMatchHasBegun;
                GLanServers(Index).bGamesInARowPlaying = Info->bGamesInARowPlaying;
                appStrcpy(GLanServers(Index).LevelName, Info->LevelName);
                appStrcpy(GLanServers(Index).LevelPublicName, Info->LevelPublicName);
                GLanServers(Index).Addr = Addr.Addr;
                GLanServers(Index).Port = Addr.Port;
                GLanServers(Index).GamePort = Info->GamePort;
                GLanServers(Index).EngineVersion = Info->EngineVersion;
                appStrcpy(GLanServers(Index).PlayerName, Info->PlayerName);
                if (GLanServers(Index).PingSum == -1) {
                    GLanServers(Index).PingSum = (INT)Ping;
                    GLanServers(Index).PingCount = 1;
                } else {
                    GLanServers(Index).PingSum += (INT)Ping;
                    GLanServers(Index).PingCount++;
                    if (GLanServers(Index).PingCount > 5) {
                        GLanServers(Index).AveragePing = GLanServers(Index).PingSum
                            / GLanServers(Index).PingCount;
                        GLanServers(Index).PingSum = 0;
                        GLanServers(Index).PingCount = 0;
                    }
                }
                if (bFound == 1)
                    eventEventSLANClientLink(EVTSLANClientLink_SERVER_UPDATED);
                else
                    eventEventSLANClientLink(EVTSLANClientLink_SERVER_ADDED);
            }
        } else if (appStrncmp(Info->Tag, L"SSRVSTOP", appStrlen(L"SSRVSTOP")) == 0) {
            INT Index = FindServer(Addr.Addr, Addr.Port, &bFound, false);
            if (Index != -1) {
                GLanServers.Remove(Index);
                NbServers--;
                eventEventSLANClientLink(EVTSLANClientLink_SERVER_DELETED);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LanClient(Native *Natives)
{
    Escape(GNatives);
    Natives[0] = (Native)&ASLANClientLink::execReceivedBinary;
}

// The link reads the functions below as context. Other sources record them.

// ASLANClientLink::eventEventSLANClientLink
__declspec(noinline) void ASLANClientLink::eventEventSLANClientLink(BYTE EventType)
{
    SLANClientLink_eventEventSLANClientLink_Parms Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_EventSLANClientLink), &Parms, 0);
}
