// versus_gameservice_join.cpp -- leaving and locking a match
#include "versus_gameservice_match.h"
#include "versus_lan_settings.h"

// UGameServiceSubsystem::UnlockMatch
void UGameServiceSubsystem::UnlockMatch()
{
    ANSICHAR Password[0x80];
    Password[0] = 0;
    Client->MatchInfo.bLocked = 0;
    Client->ClearGamePassword();
    Client->UnkFunc_10b3cba0(Client->Room.GroupId, Client->GetLobbyId(), -1, -1, -1, -1, -1, Password,
                             &Client->MatchInfo, sizeof(Client->MatchInfo), 0, 0);
    server_locked = 0;
}

// UGameServiceSubsystem::LockMatch
void UGameServiceSubsystem::LockMatch()
{
    ANSICHAR Password[0x80];
    Client->GetSavedPassword(Password);
    INT Length = strlen(Password);
    if (Length) {
        Client->MatchInfo.bLocked = 1;
        Client->RestoreGamePassword();
        Client->UnkFunc_10b3cba0(Client->Room.GroupId, Client->GetLobbyId(), -1, -1, -1, -1, -1,
                                 Password, &Client->MatchInfo, sizeof(Client->MatchInfo), 0, 0);
        server_locked = 1;
    }
}

// UGameServiceSubsystem::UpdateMatch
void UGameServiceSubsystem::UpdateMatch()
{
    ANSICHAR Password[0x80];
    if (Client->State == UBI_LADDER_MATCH) {
        Client->GetGamePassword(Password);
        Client->UnkFunc_10b3cba0(Client->Room.GroupId, Client->GetLobbyId(), -1, -1, -1, -1, -1,
                                 Password, &Client->MatchInfo, sizeof(Client->MatchInfo), 0, 0);
    }
}

// UGameServiceSubsystem::MatchQueryLeaveMatch
void UGameServiceSubsystem::MatchQueryLeaveMatch()
{
    if (Client->Room.unk_410) {
        Client->LeaveRoom();
        Client->Room.unk_410 = 0;
    }
    GameInfo = 0;
    ResultsTimeout = GNever;
    if (Client->State == UBI_LADDER_MATCH)
        Client->CheckWaitingCDKeys();
    memset(&Client->AuthId, 0, sizeof(Client->AuthId) + sizeof(Client->OwnAddresses));
    Client->Players.Empty(4);
    Client->State = 0;
    Client->QueryHandles[0] = 0xff;
    Client->QueryHandles[1] = 0xff;
    Client->QueryHandles[2] = 0xff;
    Client->QueryHandles[3] = 0xff;
    Client->QueryRoom = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_Join(UGameServiceSubsystem *Service)
{
    Service->UGameServiceSubsystem::LockMatch();
    Service->UGameServiceSubsystem::UnlockMatch();
    Service->UGameServiceSubsystem::UpdateMatch();
    Service->UGameServiceSubsystem::MatchQueryLeaveMatch();
}
