// online_client_servers.cpp -- how the ubi.com client connects to the servers it was told of
//
// All names are invented.
#include "online_client.h"

static INT GAddressConnectRetries;

// COnlineClient::ConnectAddressService: takes the first server that answers. After three attempts
// the client does without.
void COnlineClient::ConnectAddressService()
{
    bool bConnected = false;
    for (INT i = 0; !bConnected && i < NumAddressServers; i++) {
        UbiServer Server;
        strncpy(Server.Name, AddressServers[i].Name, 0x80);
        Server.Port = AddressServers[i].Port;
        bConnected = StartAddressService(&Server, UBI_PORT_ADDRESS, UserName, GOnlineGameName,
                                         GOnlineClientVersion, 0x19) >= 0;
    }
    if (bConnected) {
        AddressState = ADDRESS_Connected;
    } else if (GAddressConnectRetries < 3) {
        AddressState = ADDRESS_Failed;
        GAddressConnectRetries++;
    } else {
        StopAddressThread();
        AddressState = ADDRESS_Off;
    }
}

// COnlineClient::OpenRouters: connects to the first router that answers.
bool COnlineClient::OpenRouters()
{
    bChangePassword = false;
    bool bOpen = false;
    for (INT i = 0; !bOpen && i < NumRouters; i++) {
        EnterCriticalSection(&GOnlineLock);
        bOpen = OpenRouter(Routers[i].Name, Routers[i].Port);
        LeaveCriticalSection(&GOnlineLock);
    }
    if (bOpen) {
        bRouterOpen = true;
    } else {
        bRouterOpen = false;
    }
    return bOpen;
}
