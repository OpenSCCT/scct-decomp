// versus_internet_link_close.cpp -- IpDrv.InternetLink closes its socket when scripts destroy it
#include "versus_ipdrv_sockets.h"

class AActor : public UObject {
public:
    BYTE unk_28[0x2d0];

    virtual void PostScriptDestroyed();
};

class AInternetLink : public AActor {
public:
    BYTE   LinkMode;                // +0x2f8
    SOCKET Socket;                  // +0x2fc

    virtual void PostScriptDestroyed();
};

// AInternetLink::PostScriptDestroyed (name inferred from its role)
void AInternetLink::PostScriptDestroyed()
{
    if (Socket != INVALID_SOCKET)
        closesocket(Socket);
}
