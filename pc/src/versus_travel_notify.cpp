// versus_travel_notify.cpp -- the texts that reach the two sides of travelling
//
// Both classes override the last slot of FNetworkNotify with a call of their own reader. The full
// layouts are in versus_travel.h; only what the forwarders need is declared here.
#include "versus_build.h"
#include "unreal_types.h"

class UNetConnection;

class FNetworkNotify {
public:
    virtual void NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection();
    virtual void NotifyAcceptingChannel();
    virtual void NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);
};

class FTravelLauncher : public FNetworkNotify {
public:
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);
    bool ReceivedText(UNetConnection *From, const TCHAR *Text);
};

class FTravelListener : public FNetworkNotify {
public:
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);
    bool ReceivedText(const TCHAR *ServerURL, UNetConnection *From, const TCHAR *Text);
};

// FTravelLauncher::NotifyReceivedText
void FTravelLauncher::NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text)
{
    ReceivedText(Connection, Text);
}

// FTravelListener::NotifyReceivedText
void FTravelListener::NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text)
{
    ReceivedText(0, Connection, Text);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_travel_notify()
{
    static FTravelLauncher Launcher;
    static FTravelListener Listener;
    Escape(&Launcher);
    Escape(&Listener);
}
