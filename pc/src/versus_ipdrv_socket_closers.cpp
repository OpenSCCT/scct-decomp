// versus_ipdrv_socket_closers.cpp -- the IpDrv members that close their sockets
#include "versus_ipdrv_sockets.h"

class AActor : public UObject {
public:
    virtual void Destroy();

    BYTE unk_28[0x2d0];
};

class AInternetLink : public AActor {
public:
    BYTE   LinkMode;                // +0x2f8
    SOCKET Socket;                  // +0x2fc
    INT    Port;                    // +0x300
    SOCKET RemoteSocket;            // +0x304

    virtual void Destroy();
};

class ATcpLink : public AInternetLink {
public:
    virtual void PostScriptDestroyed();
};

class UTcpNetDriver : public UObject {
public:
    virtual void LowLevelDestroy();

    BYTE   unk_28[0x4fc];
    SOCKET Socket;                  // +0x524
};

// UTcpNetDriver::LowLevelDestroy (name inferred from its role)
void UTcpNetDriver::LowLevelDestroy()
{
    if (Socket) {
        closesocket(Socket);
        Socket = 0;
    }
}

// AInternetLink::Destroy
void AInternetLink::Destroy()
{
    if (Socket != INVALID_SOCKET) {
        closesocket(Socket);
        Socket = INVALID_SOCKET;
    }
    AActor::Destroy();
}

// ATcpLink::PostScriptDestroyed (name inferred from its role)
void ATcpLink::PostScriptDestroyed()
{
    if (Socket != INVALID_SOCKET)
        closesocket(Socket);
    if (RemoteSocket != INVALID_SOCKET)
        closesocket(RemoteSocket);
}
