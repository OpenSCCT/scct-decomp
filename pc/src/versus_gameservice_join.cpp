// versus_gameservice_join.cpp -- leaving and locking a match
#include "versus_gameservice_match.h"
#include "versus_lan_settings.h"

// UGameServiceSubsystem::UnlockMatch
void UGameServiceSubsystem::UnlockMatch()
{
    ANSICHAR Password[0x80];
    Password[0] = 0;
    Client->MatchInfo.bPassword = 0;
    Client->ClearGamePassword();
    Client->UnkFunc_10b3cba0(Client->unk_83c, Client->GetLobbyId(), -1, -1, -1, -1, -1, Password,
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
        Client->MatchInfo.bPassword = 1;
        Client->RestoreGamePassword();
        Client->UnkFunc_10b3cba0(Client->unk_83c, Client->GetLobbyId(), -1, -1, -1, -1, -1,
                                 Password, &Client->MatchInfo, sizeof(Client->MatchInfo), 0, 0);
        server_locked = 1;
    }
}

// UGameServiceSubsystem::UpdateMatch
void UGameServiceSubsystem::UpdateMatch()
{
    ANSICHAR Password[0x80];
    if (Client->unk_157c == UBI_LADDER_MATCH) {
        Client->GetGamePassword(Password);
        Client->UnkFunc_10b3cba0(Client->unk_83c, Client->GetLobbyId(), -1, -1, -1, -1, -1,
                                 Password, &Client->MatchInfo, sizeof(Client->MatchInfo), 0, 0);
    }
}

// UGameServiceSubsystem::MatchQueryLeaveMatch
void UGameServiceSubsystem::MatchQueryLeaveMatch()
{
    if (Client->unk_c4c) {
        Client->LeaveRoom();
        Client->unk_c4c = 0;
    }
    GameInfo = 0;
    ResultsTimeout = GNever;
    if (Client->unk_157c == UBI_LADDER_MATCH)
        Client->CheckWaitingCDKeys();
    memset(Client->unk_644, 0, sizeof(Client->unk_644));
    Client->unk_62c.Empty(4);
    Client->unk_157c = 0;
    Client->unk_6a4 = 0xff;
    Client->unk_6a5 = 0xff;
    Client->unk_6a6 = 0xff;
    Client->unk_6a7 = 0xff;
    Client->unk_6a8 = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_Join(UGameServiceSubsystem *Service)
{
    Service->UGameServiceSubsystem::LockMatch();
    Service->UGameServiceSubsystem::UnlockMatch();
    Service->UGameServiceSubsystem::UpdateMatch();
    Service->UGameServiceSubsystem::MatchQueryLeaveMatch();
}
