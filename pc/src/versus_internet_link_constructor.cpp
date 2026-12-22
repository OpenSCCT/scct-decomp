// versus_internet_link_constructor.cpp -- the constructor of IpDrv.InternetLink
#include "versus_ipdrv_sockets.h"

// Engine.Actor, as far as its constructor shows it: 0x2f8 bytes with Engine.Info and
// Engine.InternetInfo, which add nothing.
class AActor : public UObject {
public:
    AActor();
    virtual ~AActor();

    BYTE unk_28[0x2d0];
};

class AInternetLink : public AActor {
public:
    BYTE   LinkMode;                // +0x2f8
    SOCKET Socket;                  // +0x2fc
    INT    Port;                    // +0x300
    SOCKET RemoteSocket;            // +0x304
    void  *PrivateResolveInfo;      // +0x308
    INT    DataPending;             // +0x30c
    BYTE   ReceiveMode;             // +0x310

    AInternetLink();
    virtual ~AInternetLink();
};

enum { STATE_Initialized = 0 };

class ATcpLink : public AInternetLink {
public:
    BYTE LinkState;                 // +0x314

    ATcpLink() { LinkState = STATE_Initialized; }
    virtual ~ATcpLink();
    static void InternalConstructor(void *X);
};

// Placement in the storage the object system allocated.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

enum { MODE_Text = 0 };
enum { RMODE_Manual = 0, RMODE_Event = 1 };

// AInternetLink::AInternetLink
AInternetLink::AInternetLink()
{
    FString Error;
    InitSockets(Error);
    LinkMode = MODE_Text;
    ReceiveMode = RMODE_Event;
    DataPending = 0;
    Port = 0;
    Socket = INVALID_SOCKET;
    RemoteSocket = INVALID_SOCKET;
}

// ATcpLink::InternalConstructor: builds an object in the storage the object system hands it.
void ATcpLink::InternalConstructor(void *X)
{
    new ((EInternal *)X) ATcpLink;
}

// Scaffolding for the link, not part of the unit.
void Driver_links(void *X)
{
    ATcpLink::InternalConstructor(X);
    ATcpLink::InternalConstructor((char *)X + 4);
}
