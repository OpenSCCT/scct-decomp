// versus_gameservice_empty_group.cpp -- a group of statistics without players
#include "versus_gameservice.h"

#define LOGON_EVENT_FAILED 1

// UGameServiceSubsystem::SendEmptyGroup
void UGameServiceSubsystem::SendEmptyGroup()
{
    INT Id = SendGroup(0, 0, 4);
    if (Id) {
        TArray<INT> Data;
        Client->AddGroupRequest(Id, 4, Data);
    } else {
        NotifyLogonEvent(LOGON_EVENT_FAILED);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_SendEmptyGroup(UGameServiceSubsystem *Service)
{
    Service->SendEmptyGroup();
}
