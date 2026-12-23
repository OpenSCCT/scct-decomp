// lan_client_ping.cpp -- how the script class SBase.SLANClientLink asks for the servers on
// the local network
#include "lan_links.h"
#include "../../core/array_destroy.h"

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
    Ping.SendTime = Level->TimeSeconds;
    sendData(&Ping, sizeof(Ping), BroadcastAddr, LAN_PORT);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LanClient(Native *Natives)
{
    Escape(GNatives);
    Natives[0] = (Native)&ASLANClientLink::execPingServers;
}
