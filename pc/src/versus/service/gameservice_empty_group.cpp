// gameservice_empty_group.cpp -- a group of statistics without players
#include "gameservice.h"


// UGameServiceSubsystem::SendEmptyGroup
void UGameServiceSubsystem::SendEmptyGroup()
{
    INT Id = SendGroup(0, 0, 4);
    if (Id) {
        TArray<INT> Data;
        Client->AddGroupRequest(Id, 4, Data);
    } else {
        NotifyLogonEvent(EVTLIVE_LOGON_LOGGEDIN);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_SendEmptyGroup(UGameServiceSubsystem *Service)
{
    Service->SendEmptyGroup();
}
