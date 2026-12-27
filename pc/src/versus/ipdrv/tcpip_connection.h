// tcpip_connection.h -- IpDrv.TcpipConnection, one end of a network game
//
// Class names and sizes come from the retail class registrations; member names are ours unless the
// retail script package has them.
#ifndef VERSUS_IPDRV_TCPIP_CONNECTION_H
#define VERSUS_IPDRV_TCPIP_CONNECTION_H

#include "ipdrv_links.h"
#include "../core/exec.h"
#include "../core/output_device.h"
#include "../engine/url.h"
#include "tcp_net_classes.h"

double appSeconds();


UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

// The other two tables an engine player object carries.
class FLogTarget {
public:
    virtual void VirtualSlot0() = 0;
};

class UNetDriver;

class UChannel;

// Engine.NetConnection: 0x49e0 bytes.

// IpDrv.TcpipConnection: 0x4a04 bytes.
#pragma pack(push, 4)
#pragma pack(pop)

#endif // VERSUS_TCPIP_CONNECTION_H
