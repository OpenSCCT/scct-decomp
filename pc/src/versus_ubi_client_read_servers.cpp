// versus_ubi_client_read_servers.cpp -- the ubi.com client reads the list of its servers
//
// Class, method and member names are ours. The names of the server kinds come from the keys the
// configuration reader asks for (versus_server_address_config.cpp).
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"

// The configuration reader of the ubi.com library. The names of the kinds are those of its keys.
enum EUbiServerKind { UBISERVER_Router = 0, UBISERVER_CDKeyServer = 1, UBISERVER_NATServer = 3 };
bool __stdcall UnkFunc_10b70480(const ANSICHAR **Text);
bool __stdcall Unk_10b704d0(int Kind, int Index, char *Address, unsigned short *Port);
void UbiDestroySharedInstance();

// FUbiClient::ReadServers: takes the servers from the answer of the start page.
void FUbiClient::ReadServers(const ANSICHAR *Text)
{
    ANSICHAR Address[0x81];
    _WORD Port;
    INT Index;
    UnkFunc_10b70480(&Text);
    for (INT i = 0; i < 10; i++) {
        if (Unk_10b704d0(UBISERVER_Router, i, Address, &Port)) {
            Index = Routers.FArray::Add(1, sizeof(FUbiServer));
            strncpy(Routers(Index).Address, Address, sizeof(Address));
            Routers(Index).Port = Port;
        }
        if (Unk_10b704d0(UBISERVER_NATServer, i, Address, &Port)) {
            Index = NATServers.FArray::Add(1, sizeof(FUbiServer));
            strncpy(NATServers(Index).Address, Address, sizeof(Address));
            NATServers(Index).Port = Port;
        }
        if (Unk_10b704d0(UBISERVER_CDKeyServer, i, Address, &Port)) {
            strncpy(CDKeyServer.Address, Address, sizeof(Address));
            CDKeyServer.Port = Port;
        }
    }
    UbiDestroySharedInstance();
}

// Scaffolding for the link, not part of the unit.
void Driver_ReadServers(FUbiClient *Client, const ANSICHAR **Texts)
{
    Client[0].ReadServers(Texts[0]);
    Client[1].ReadServers(Texts[1]);
}
