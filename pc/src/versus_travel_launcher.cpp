// versus_travel_launcher.cpp -- contacting a host before the player travels there
#include "versus_travel.h"

// FTravelLauncher::~FTravelLauncher
FTravelLauncher::~FTravelLauncher()
{
    if (Connection) {
        Connection->Channel->Close();
        delete Connection;
        Connection = 0;
    } else if (bOwnNetDriver) {
        delete NetDriver;
        NetDriver = 0;
    } else if (Actor && Actor->XLevel && NetDriver == Actor->XLevel->NetDriver) {
        if (NetDriver)
            NetDriver->Notify = Actor->XLevel;
    } else if (NetDriver) {
        NetDriver->Notify = 0;
    }
}

// FTravelLauncher::Tick: true once the launcher has done its work.
bool FTravelLauncher::Tick(FLOAT DeltaTime)
{
    DOUBLE Now = appSeconds();
    if (Connection) {
        Connection->Tick();
    } else if ((bMasterDriver && NetDriver->ServerConnection) || bOwnNetDriver) {
        NetDriver->TickDispatch(DeltaTime);
        NetDriver->ServerConnection->Tick();
    }
    if (bAnswered)
        return true;
    if (Now - StartTime > 10.0) {
        GTravelNotifyObject->eventTravelError(TRAVELNOTICE_TimedOut);
        return true;
    }
    return false;
}

// FTravelLauncher::Launch: the host let the player in.
void FTravelLauncher::Launch(INT Key1, INT Key2)
{
    GTravelKey1 = Key1;
    GTravelKey2 = Key2;
    bAnswered = true;
    Actor->eventPreClientTravel();
    Engine->SetClientTravel(Player, *URL, bItems, TravelType);
}

// Scaffolding for the link, not part of the unit.
void Driver_travel_launcher(FTravelLauncher **Launchers, FLOAT DeltaTime)
{
    if (Launchers[0]->Tick(DeltaTime))
        delete Launchers[0];
    if (Launchers[1]->Tick(DeltaTime + 1.0f))
        delete Launchers[1];
    Launchers[2]->Launch(1, 2);
    Launchers[3]->Launch(GTravelKey1, GTravelKey2);
}
