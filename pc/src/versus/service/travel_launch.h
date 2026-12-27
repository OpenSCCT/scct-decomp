// travel_launch.h -- what a travel launcher uses to open its connection
//
// Offsets come from the retail code at 0x184060. Class names come from the class registrations;
// member names are ours unless engine/travel.h or the script packages have them.
#ifndef VERSUS_SERVICE_TRAVEL_LAUNCH_H
#define VERSUS_SERVICE_TRAVEL_LAUNCH_H

#include "../engine/travel.h"
#include "../ipdrv/ipdrv_sockets.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../engine/url.h"
#include "../ipdrv/tcp_net_classes.h"

class UPackageMap;

extern UObject       *GObjTransientPkg;
extern SOCKET         GSpareSockets[];

// Guessed from the class they load: the package and the name of the configured driver.

UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName, FName GroupName,
                        FName ObjectName, const TCHAR *Filename, DWORD LoadFlags,
                        UPackageMap *Sandbox);
UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

class UChannel;

// IpDrv.TcpipConnection: 0x4a04 bytes.

// The ubi.com client keeps a driver of its own for address queries.
class FUbiClient {
public:
    BYTE        unk_0[0x730];
    UNetDriver *AddressDriver;      // +0x730
};

class UGameServiceSubsystem : public UObject {
public:
    BYTE        unk_28[0x8];
    FUbiClient *Client;             // +0x30
};

class UGameEngine : public UEngine {
public:
    BYTE                   unk_28[0x18];
    UGameServiceSubsystem *GameService;     // +0x40
    BYTE                   unk_44[0xf4];
    ULevel                *GLevel;          // +0x138
    FURL                   LastURL;         // +0x13c
};

extern UGameEngine *GEngine;        // 0x10c923c0; the name is ours

#endif // VERSUS_TRAVEL_LAUNCH_H
