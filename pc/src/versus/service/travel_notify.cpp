// travel_notify.cpp -- the texts that reach the two sides of travelling
//
// Both classes override the last slot of FNetworkNotify with a call of their own reader. The full
// layouts are in engine/travel.h; only what the forwarders need is declared here.
#include "../build.h"
#include "../../unreal_types.h"
#include "travel_classes.h"

class UNetConnection;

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
void Driver_travel_notify(UPlayer *Player, FString *URL, UEngine *Engine)
{
    static FTravelLauncher Launcher(Player, *URL, 0, TRAVEL_Absolute, Engine, 0);
    static FTravelListener Listener(true);
    Escape(&Launcher);
    Escape(&Listener);
}
