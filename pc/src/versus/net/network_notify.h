// network_notify.h -- FNetworkNotify, whoever a network driver tells about connections and text
#ifndef VERSUS_NET_NETWORK_NOTIFY_H
#define VERSUS_NET_NETWORK_NOTIFY_H

#include "../build.h"
#include "../../unreal_types.h"

class UChannel;
class ULevel;
class UNetConnection;

// The virtual functions are in the order of the class's own table at 0x10c09308, which has five
// pure slots. ULevelBase, FTravelLauncher and FTravelListener derive from it. The result of
// NotifyAcceptingConnection has three values; no code names them.
class FNetworkNotify {
public:
    virtual INT NotifyAcceptingConnection() = 0;
    virtual void NotifyAcceptedConnection(UNetConnection *Connection) = 0;
    virtual UBOOL NotifyAcceptingChannel(UChannel *Channel) = 0;
    virtual ULevel *NotifyGetLevel() = 0;
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text) = 0;
};

#endif // VERSUS_NET_NETWORK_NOTIFY_H
