// game_service_queries.cpp -- UGameServiceSubsystem's one-line questions and small setters
#include "gameservice.h"

// UGameServiceSubsystem::GetLoggedInUserName: the name of the account in use, if there is one
FString UGameServiceSubsystem::GetLoggedInUserName()
{
    if (CurrentAccount != -1)
        return Accounts(CurrentAccount).Name;
    return "";
}

// UGameServiceSubsystem::MatchQueryGetServerName
FString UGameServiceSubsystem::MatchQueryGetServerName(INT Index, INT Unused)
{
    return FString(Matches(Index).Name);
}

// UGameServiceSubsystem::MatchQueryGetMapName
FString UGameServiceSubsystem::MatchQueryGetMapName(INT Index, INT Unused)
{
    return FString(Matches(Index).MapName);
}

// UGameServiceSubsystem::GetResultPlayerName
FString UGameServiceSubsystem::GetResultPlayerName(INT Index)
{
    return FString(Results(Index).Name);
}

// UGameServiceSubsystem::Serialize
void UGameServiceSubsystem::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (Client && Client->AddressDriver)
        Ar << (UObject *&)Client->AddressDriver;
}

// UGameServiceSubsystem::GetUserName
FString UGameServiceSubsystem::GetUserName(INT Index)
{
    return Accounts(Index).Name;
}

// UGameServiceSubsystem::SetAccountPassword
void UGameServiceSubsystem::SetAccountPassword(INT Index, const FString &Password)
{
    Accounts(Index).Password = Password;
}

// UGameServiceSubsystem::ChangePassword
void UGameServiceSubsystem::ChangePassword(INT Account, const FString &InName,
    const FString &InPassword)
{
    NewName = InName;
    NewPassword = InPassword;
    Client->LogonPurpose = LOGONFOR_NewPassword;
}

// UGameServiceSubsystem::SetAccountFlag
void UGameServiceSubsystem::SetAccountFlag(INT Index, INT bSet)
{
    if (bSet)
        Accounts(Index).Flags |= 1;
    else
        Accounts(Index).Flags &= ~1;
}

// UGameServiceSubsystem::IsLoggedOn
INT UGameServiceSubsystem::IsLoggedOn()
{
    return Client && Client->IsLoggedOn();
}

// UGameServiceSubsystem::IsUserPasscodeNeeded
UBOOL UGameServiceSubsystem::IsUserPasscodeNeeded(INT Index)
{
    return !(Accounts(Index).Flags & 1);
}

// UGameServiceSubsystem::GetLobbyCount
INT UGameServiceSubsystem::GetLobbyCount()
{
    return Client->Lobbies->Num();
}

// UGameServiceSubsystem::GetLobbyUserCount
INT UGameServiceSubsystem::GetLobbyUserCount(INT Index)
{
    return (*Client->Lobbies)(Index).NumPlayers;
}

// UGameServiceSubsystem::LeaveLobby
void UGameServiceSubsystem::LeaveLobby()
{
    if (Client->CurrentLobby != -1)
        Client->SendLeaveGroup(Client->GetLobbyGroup(), Client->GetLobbyId());
    Client->CurrentLobby = -1;
}

// UGameServiceSubsystem::MatchSetMapName
void UGameServiceSubsystem::MatchSetMapName(FString MapName)
{
    strncpy(Client->MatchInfo.MapName, appToAnsi(*MapName, 0), 0x20);
}

// UGameServiceSubsystem::MatchSetMapPublicName
void UGameServiceSubsystem::MatchSetMapPublicName(FString PublicName)
{
    strncpy(Client->MatchInfo.MapPublicName, appToAnsi(*PublicName, 0), 0x20);
}

// UGameServiceSubsystem::MatchQueryGetCompatibilityVersion
FString UGameServiceSubsystem::MatchQueryGetCompatibilityVersion(INT Index)
{
    if (Index < Matches.Num())
        return FString(Matches(Index).Game);
    return "";
}

// UGameServiceSubsystem::MatchConnected
void UGameServiceSubsystem::MatchConnected()
{
    Client->SendGameConnected(Client->Room.RoomId, Client->GetLobbyId());
}

// UGameServiceSubsystem::BlackListGetName
FString UGameServiceSubsystem::BlackListGetName(INT Index)
{
    if (Index >= 0 && Index < Client->BannedNames.Num())
        return FString(Client->BannedNames(Index).Name);
    return "";
}

// UGameServiceSubsystem::PlayerKickOut
void UGameServiceSubsystem::PlayerKickOut(const TCHAR *Name)
{
    const ANSICHAR *AnsiName = appToAnsi(Name, 0);
    Client->SendKickPlayer(Client->Room.RoomId, Client->GetLobbyId(), AnsiName, "");
}

// UGameServiceSubsystem::PlayerKickBan
void UGameServiceSubsystem::PlayerKickBan(const TCHAR *Name)
{
    const ANSICHAR *AnsiName = appToAnsi(Name, 0);
    Client->SendBanPlayer(Client->Room.RoomId, Client->GetLobbyId(), AnsiName, "");
}

// UGameServiceSubsystem::AskUBICOMWhichRoomHeIs
void UGameServiceSubsystem::AskUBICOMWhichRoomHeIs(const FString &FriendName)
{
    Client->SendGetPlayerGroup(appToAnsi(*FriendName, 0));
}

// UGameServiceSubsystem::VirtualSlot148
void UGameServiceSubsystem::VirtualSlot148()
{
    Client->SendGameFinished(Client->Room.RoomId, Client->GetLobbyId());
}

// UGameServiceSubsystem::GetFriendLobbyIndex
INT UGameServiceSubsystem::GetFriendLobbyIndex()
{
    return Client->GetLobbyIndex(Client->Stats.FriendRoom.Group, Client->Stats.FriendRoom.Lobby);
}

// UGameServiceSubsystem::GetInvitationLobbyIndex
INT UGameServiceSubsystem::GetInvitationLobbyIndex(INT InvitationIndex)
{
    Client->Stats.InviteRoom.Lobby = Client->Invites(InvitationIndex).LobbyId;
    Client->Stats.InviteRoom.Group = Client->Invites(InvitationIndex).GroupId;
    Client->Stats.InviteRoom.Room = Client->Invites(InvitationIndex).RoomId;
    return Client->GetLobbyIndex(Client->Stats.InviteRoom.Group, Client->Stats.InviteRoom.Lobby);
}

// UGameServiceSubsystem::GetFriendSearchedName
FString UGameServiceSubsystem::GetFriendSearchedName()
{
    return FString(Client->Stats.PlayerName);
}

// UGameServiceSubsystem::GetInvitePassword
FString UGameServiceSubsystem::GetInvitePassword(INT Index)
{
    return FString(Client->Invites(Index).Text);
}

// UGameServiceSubsystem::RemoveRedundantInvitation: drops every invitation to the same match
void UGameServiceSubsystem::RemoveRedundantInvitation(INT Index)
{
    INT RoomId = Client->Invites(Index).RoomId;
    INT GroupId = Client->Invites(Index).GroupId;
    INT LobbyId = Client->Invites(Index).LobbyId;
    for (INT i = 0; i < Client->Invites.Num(); i++) {
        if (Client->Invites(i).RoomId == RoomId && Client->Invites(i).GroupId == GroupId
            && Client->Invites(i).LobbyId == LobbyId) {
            Client->Invites.Remove(i);
            i--;
        }
    }
}

// UGameServiceSubsystem::GetFriendName
FString UGameServiceSubsystem::GetFriendName(INT Index)
{
    return FString(Client->Friends(Index).Name);
}

// UGameServiceSubsystem::GetFriendGameTitle: not known for this service
FString UGameServiceSubsystem::GetFriendGameTitle(INT Index)
{
    return "";
}

// UGameServiceSubsystem::GetInviteSenderName
FString UGameServiceSubsystem::GetInviteSenderName(INT Index)
{
    return FString(Client->Invites(Index).Name);
}

// UGameServiceSubsystem::RecentPlayerGetName
FString UGameServiceSubsystem::RecentPlayerGetName(INT Index)
{
    return FString(Client->RecentPlayers(Index).Name);
}

// UGameServiceSubsystem::GetServerPublicPort
INT UGameServiceSubsystem::GetServerPublicPort()
{
    return ntohs(Client->Room.HostAddress.Port);
}

// UGameServiceSubsystem::GetResultTeamInfo: a result line and the player's last known score
INT UGameServiceSubsystem::GetResultTeamInfo(INT Index, INT &PrevScore, INT &Score,
                                             INT &PrevLevel, INT &Level)
{
    PrevScore = Results(Index).GlobalScore;
    PrevLevel = Results(Index).GlobalLevel;
    INT i;
    for (i = 0; i < Client->Scores.Num(); i++)
        if (appStricmp(Results(Index).Name, Client->Scores(i).Name) == 0)
            break;
    if (i < Client->Scores.Num()) {
        Score = Client->Scores(i).Score;
        Level = Client->Scores(i).Level;
    } else {
        Score = -1;
        Level = -1;
    }
    return Results(Index).Team;
}

// UGameServiceSubsystem::IsFriendAlreadyInRoom
UBOOL UGameServiceSubsystem::IsFriendAlreadyInRoom(INT Index)
{
    if (Index < Client->Friends.Num() && Index >= 0) {
        for (INT i = 0; i < Client->Players.Num(); i++)
            if (appStricmp(Client->Players(i).Name, Client->Friends(Index).Name) == 0)
                return 1;
    }
    return 0;
}

// UGameServiceSubsystem::GetServerPublicIP
const TCHAR *UGameServiceSubsystem::GetServerPublicIP()
{
    return appFromAnsi(Client->Room.HostAddress.Text, 0);
}
