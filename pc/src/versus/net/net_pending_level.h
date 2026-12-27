// net_pending_level.h -- a level being joined over the network, as its constructor sees it
//
// Class names are the engine's own registrations. Offsets come from the retail code at 0xca160 and
// 0xf4e30. Member names are the ones net/net_connection_types.h and service/travel_launch.h use.
#ifndef VERSUS_NET_NET_PENDING_LEVEL_H
#define VERSUS_NET_NET_PENDING_LEVEL_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../engine/url.h"
#include "network_notify.h"
#include "net_driver.h"
#include "../object/uclass.h"

class UPackageMap;


template <class T> inline T *ConstructObject(UClass *Class, UObject *Outer, FName Name = NAME_None,
                                             DWORD SetFlags = 0)
{
    UObject *Result = UObject::StaticAllocateObject(Class, Outer, Name, SetFlags, 0, GError, 0, 0);
    if (Result)
        Class->ClassConstructor(Result);
    return (T *)Result;
}

class UChannel;
class ULevel;

// The ubi.com client keeps a driver of its own for address queries.
class FUbiClient {
public:
    BYTE        unk_0[0x730];
    UNetDriver *AddressDriver;      // +0x730
    BYTE        unk_734[0x930 - 0x734];
    UBOOL       unk_930;            // +0x930
};

class UGameServiceSubsystem : public UObject {
public:
    BYTE        unk_28[0x8];
    FUbiClient *Client;             // +0x30
};

class UEngine : public UObject {
public:
    BYTE                   unk_28[0x40 - 0x28];
    UGameServiceSubsystem *GameService;     // +0x40
};

class ULevelBase : public UObject, public FNetworkNotify {
public:
    ULevelBase(UEngine *InEngine, const FURL &InURL);       // 0xf4e30
    virtual ~ULevelBase();
    virtual INT NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection(UNetConnection *Connection);
    virtual UBOOL NotifyAcceptingChannel(UChannel *Channel);
    virtual ULevel *NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);

    BYTE        unk_2c[0xec - 0x2c];
    UNetDriver *NetDriver;          // +0xec
    UEngine    *Engine;             // +0xf0
    FURL        URL;                // +0xf4
};

class UPendingLevel : public ULevelBase {
public:
    UPendingLevel(UEngine *InEngine, const FURL &InURL) : ULevelBase(InEngine, InURL) {}

    BYTE    unk_138[0x148 - 0x138];
    FString Error;                  // +0x148
};

class UNetPendingLevel : public UPendingLevel {
public:
    UNetPendingLevel(UEngine *InEngine, const FURL &InURL);
    virtual ~UNetPendingLevel();
    virtual INT NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection(UNetConnection *Connection);
    virtual UBOOL NotifyAcceptingChannel(UChannel *Channel);
    virtual ULevel *NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);
};

#endif // VERSUS_NET_PENDING_LEVEL_H
