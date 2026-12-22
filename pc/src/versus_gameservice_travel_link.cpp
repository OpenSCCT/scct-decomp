// versus_gameservice_travel_link.cpp -- the travel launcher's constructor as link context
//
// This file is never a unit of its own. It shows the link which arguments the constructor uses.
// That gives the call its register convention.
#include "versus_gameservice_travel.h"

extern INT GServerPort;             // 0x10cbca54

// Code outside link-time code generation may store the port.
INT *GServerPortLinkAddress = &GServerPort;

// The URL of the travel, read against the last one of the engine.
void ParseTravelURL(FString *Host, UEngine *Engine, const TCHAR *URL, ETravelType Type);
UObject *FindTravelDriver(APlayerController *Actor, ULevel *&Level);
UObject *ConnectTo(FTravelLauncher *Launcher, UObject *Driver, const FString &Host);

// FTravelLauncher::FTravelLauncher
// FAKEMATCH: the original (0x184060) has the driver search and the connection in place. The calls
// to ParseTravelURL, FindTravelDriver and ConnectTo are invented and stand for that code.
FTravelLauncher::FTravelLauncher(UPlayer *InPlayer, FString InURL, UBOOL bInItems,
                                 ETravelType InTravelType, UEngine *InEngine, UBOOL bExtra)
{
    bOwnNetDriver = 0;
    unk_2d = 0;
    Player = InPlayer;
    URL = InURL;
    bItems = bInItems;
    TravelType = InTravelType;
    Engine = InEngine;
    unk_28 = bExtra;
    Actor = InPlayer->Actor;
    Connection = 0;
    bMasterDriver = 0;
    NetDriver = 0;
    Level = 0;
    FString Host;
    ParseTravelURL(&Host, InEngine, *InURL, InTravelType);
    NetDriver = FindTravelDriver(Actor, Level);
    if (!NetDriver) {
        bOwnNetDriver = 1;
        unk_2d = 1;
        NetDriver = FindTravelDriver(Actor, Level);
    }
    Connection = ConnectTo(this, NetDriver, Host);
}
