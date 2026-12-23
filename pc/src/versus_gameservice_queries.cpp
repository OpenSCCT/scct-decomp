// versus_gameservice_queries.cpp -- UGameServiceSubsystem's one-line questions and small setters
#include "versus_gameservice.h"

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
    Client->unk_159c = 2;
}

// UGameServiceSubsystem::SetAccountFlag
void UGameServiceSubsystem::SetAccountFlag(INT Index, INT bSet)
{
    if (bSet)
        Accounts(Index).Flags |= 1;
    else
        Accounts(Index).Flags &= ~1;
}

// UGameServiceSubsystem::LeaveLobby
void UGameServiceSubsystem::LeaveLobby()
{
    if (Client->CurrentLobby != -1)
        Client->UnkFunc_10b3cb00(Client->GetLobbyGroup(), Client->GetLobbyId());
    Client->CurrentLobby = -1;
}

// UGameServiceSubsystem::MatchSetMapName
void UGameServiceSubsystem::MatchSetMapName(FString Value)
{
    strncpy(Client->MatchInfo.MapName, appToAnsi(*Value, 0), 0x20);
}

// UGameServiceSubsystem::MatchSetMapPublicName
void UGameServiceSubsystem::MatchSetMapPublicName(FString Value)
{
    strncpy(Client->MatchInfo.MapPublicName, appToAnsi(*Value, 0), 0x20);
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
    Client->UnkFunc_10b3cbf0(Client->Room.GroupId, Client->GetLobbyId());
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
    Client->UnkFunc_10b3cbc0(Client->Room.GroupId, Client->GetLobbyId(), AnsiName, "");
}

// UGameServiceSubsystem::PlayerKickBan
void UGameServiceSubsystem::PlayerKickBan(const TCHAR *Name)
{
    const ANSICHAR *AnsiName = appToAnsi(Name, 0);
    Client->UnkFunc_10b3cc10(Client->Room.GroupId, Client->GetLobbyId(), AnsiName, "");
}

// UGameServiceSubsystem::AskUBICOMWhichRoomHeIs
void UGameServiceSubsystem::AskUBICOMWhichRoomHeIs(const FString &FriendName)
{
    Client->UnkFunc_10b3cc40(appToAnsi(*FriendName, 0));
}

// UGameServiceSubsystem::VirtualSlot148
void UGameServiceSubsystem::VirtualSlot148()
{
    Client->UnkFunc_10b3cbe0(Client->Room.GroupId, Client->GetLobbyId());
}

// UGameServiceSubsystem::GetFriendLobbyIndex
INT UGameServiceSubsystem::GetFriendLobbyIndex()
{
    return Client->GetLobbyIndex(Client->Stats.unk_8[1], Client->Stats.unk_8[2]);
}

// UGameServiceSubsystem::GetInvitationLobbyIndex
INT UGameServiceSubsystem::GetInvitationLobbyIndex(INT InvitationIndex)
{
    Client->Stats.unk_38[2] = Client->Invites(InvitationIndex).RoomId;
    Client->Stats.unk_38[1] = Client->Invites(InvitationIndex).unk_4;
    Client->Stats.unk_38[0] = Client->Invites(InvitationIndex).GroupId;
    return Client->GetLobbyIndex(Client->Stats.unk_38[1], Client->Stats.unk_38[2]);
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
    INT C = Client->Invites(Index).GroupId;
    INT B = Client->Invites(Index).unk_4;
    INT A = Client->Invites(Index).RoomId;
    for (INT i = 0; i < Client->Invites.Num(); i++) {
        if (Client->Invites(i).GroupId == C && Client->Invites(i).unk_4 == B
            && Client->Invites(i).RoomId == A) {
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
    PrevScore = Results(Index).unk_24;
    PrevLevel = Results(Index).unk_28;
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
    return Results(Index).unk_20;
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
