// versus_net_pending_level_constructor.cpp -- starting to join a level over the network
#include "versus_net_pending_level.h"

enum { ENGINE_MIN_NET_VERSION = 2000, ENGINE_VERSION = 2110 };

// An empty text: retail does not pool its literals, and this one lies in the zeroed data
// (0x10c92520).
extern const TCHAR NoErrorText[];

#define GAME_SERVICE_TIMEOUT 45.0f      // in seconds; the name is ours

// UNetPendingLevel::UNetPendingLevel: takes over the driver the game service has a connection on,
// or connects with a new one, and greets the server.
UNetPendingLevel::UNetPendingLevel(UEngine *InEngine, const FURL &InURL)
    : UPendingLevel(InEngine, InURL)
{
    Error = NoErrorText;
    NetDriver = 0;

    if (Engine->GameService && Engine->GameService->Client) {
        FUbiClient *Client = Engine->GameService->Client;
        UNetDriver *AddressDriver = Client->AddressDriver;
        Client->AddressDriver = 0;
        if (AddressDriver) {
            if (Client->unk_930) {
                AddressDriver->ServerConnection->Driver->InitialConnectTimeout = GAME_SERVICE_TIMEOUT;
                AddressDriver->ServerConnection->Driver->ConnectionTimeout = GAME_SERVICE_TIMEOUT;
            }
            NetDriver = AddressDriver;
            NetDriver->Notify = this;
            NetDriver->ServerConnection->Logf(L"HELLO REVISION=0 MINVER=%i VER=%i",
                                              ENGINE_MIN_NET_VERSION, ENGINE_VERSION);
            NetDriver->ServerConnection->FlushNet();
            return;
        }
    }

    UClass *DriverClass = StaticLoadClass(UNetDriver::StaticClass(), 0, NAME_NetDriverPackage,
                                          NAME_None, NAME_NetDriverClass, 0, 1, 0);
    NetDriver = ConstructObject<UNetDriver>(DriverClass, GObjTransientPkg);
    if (NetDriver->InitConnect(this, URL, Error)) {
        NetDriver->ServerConnection->Logf(L"HELLO REVISION=0 MINVER=%i VER=%i REASON=%i",
                                          ENGINE_MIN_NET_VERSION, ENGINE_VERSION, 1);
        NetDriver->ServerConnection->FlushNet();
    } else {
        delete NetDriver;
        NetDriver = 0;
    }
    if (Engine->GameService && NetDriver) {
        if (Engine->GameService->Client && Engine->GameService->Client->unk_930) {
            NetDriver->ServerConnection->Driver->InitialConnectTimeout = GAME_SERVICE_TIMEOUT;
            NetDriver->ServerConnection->Driver->ConnectionTimeout = GAME_SERVICE_TIMEOUT;
        }
    }
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, UNetPendingLevel *Storage) { return Storage; }
inline void operator delete(void *, UNetPendingLevel *) {}
void Driver_NetPendingLevel(UNetPendingLevel *Storage, UEngine *Engine, const FURL &URL)
{
    new (Storage) UNetPendingLevel(Engine, URL);
}
