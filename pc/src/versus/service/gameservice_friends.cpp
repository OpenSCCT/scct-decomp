// gameservice_friends.cpp -- answering and inviting the game service's friends
#include "gameservice.h"


// The room a friend is invited to.
struct FGameServiceInvitation {
    INT      LobbyId;
    INT      GroupId;
    INT      RoomId;
    INT      PasswordLength;
    ANSICHAR Password[0x70];
};

// UGameServiceSubsystem::GetGroupInfo: asks for the room of an invitation.
void UGameServiceSubsystem::GetGroupInfo(INT Index)
{
    Client->Stats.FriendRoom.Room = -1;
    Client->Stats.InviteRoom.Lobby = Client->Invites(Index).LobbyId;
    Client->Stats.InviteRoom.Group = Client->Invites(Index).GroupId;
    Client->Stats.InviteRoom.Room = Client->Invites(Index).RoomId;
    Client->Stats.Invite = Index;
    if (Client->Room.bValid && Client->Room.LobbyId != Client->Stats.InviteRoom.Lobby)
        NotifyOnLineEvent(EVTGS_INVITE_MATCHFOUND);
    else
        Client->UnkFunc_10b3cb10(Client->Invites(Index).RoomId, Client->Invites(Index).LobbyId,
            0x40);
}

// UGameServiceSubsystem::SendInvitationToAFriend: invites a friend to the room and its password.
void UGameServiceSubsystem::SendInvitationToAFriend(INT Index)
{
    if (Index > -1 && Index < Client->Friends.Num()) {
        const ANSICHAR *Name = appToAnsi(Client->Friends(Index).Name, 0);
        Client->UnkFunc_10b3cc20(Client->Room.RoomId, Client->GetLobbyId(), Name);
        ANSICHAR Password[0x80];
        FGameServiceInvitation Invitation;
        Invitation.LobbyId = Client->Room.LobbyId;
        Invitation.GroupId = Client->Room.GroupId;
        Invitation.RoomId = Client->Room.RoomId;
        INT Size = 0x10;
        Client->GetGamePassword(Password);
        Invitation.PasswordLength = strlen(Password);
        if (Invitation.PasswordLength > 0) {
            memcpy(Invitation.Password, Password, Invitation.PasswordLength + 1);
            Size += Invitation.PasswordLength + 1;
        }
        Client->UnkFunc_10b3ca60(appToAnsi(Client->Friends(Index).Name, 0), &Invitation, Size);
    }
}

// UGameServiceSubsystem::AddFriend: asks the player and takes him off the recent players.
void UGameServiceSubsystem::AddFriend(FString Name)
{
    Client->UnkFunc_10b3c9e0(appToAnsi(*Name, 0), "", 0);
    INT Friend = -1;
    for (INT i = 0; i < Client->RecentPlayers.Num(); i++)
        if (appStricmp(Client->RecentPlayers(i).Name, *Name) == 0) {
            Friend = i;
            break;
        }
    if (Friend > -1)
        Client->RecentPlayers.Remove(Friend);
}

// UGameServiceSubsystem::RemoveFriend: the player at this place becomes a recent player again.
void UGameServiceSubsystem::RemoveFriend(INT Index)
{
    if (Index >= 0 && Index < Client->Friends.Num()) {
        const TCHAR *Name = Client->Friends(Index).Name;
        Client->UnkFunc_10b3c9f0(appToAnsi(Name, 0));
        INT Friend = -1;
        for (INT i = 0; i < Client->RecentPlayers.Num(); i++)
            if (appStricmp(Client->RecentPlayers(i).Name, Name) == 0) {
                Friend = i;
                break;
            }
        if (Friend == -1) {
            INT Added = Client->RecentPlayers.AddZeroed();
            appStrcpy(Client->RecentPlayers(Added).Name, Name);
        }
    }
}

// UGameServiceSubsystem::GetNbFriendsInList
INT UGameServiceSubsystem::GetNbFriendsInList()
{
    return Client->Friends.Num();
}

// UGameServiceSubsystem::BlackListGetNum
INT UGameServiceSubsystem::BlackListGetNum()
{
    return Client->BannedNames.Num();
}

// UGameServiceSubsystem::GetFriendStatus
INT UGameServiceSubsystem::GetFriendStatus(INT Index)
{
    if (Index < Client->Friends.Num())
        return Client->Friends(Index).Status;
    return 0;
}

// UGameServiceSubsystem::GetPlayerStatus
INT UGameServiceSubsystem::GetPlayerStatus(INT Index)
{
    if (Index < Client->Players.Num())
        return Client->Players(Index).Flags;
    return 0;
}

// UGameServiceSubsystem::GetFriendIDRoom
INT UGameServiceSubsystem::GetFriendIDRoom(INT Index)
{
    if (Index < Client->Friends.Num())
        return Client->Friends(Index).RoomId;
    return -1;
}

// UGameServiceSubsystem::GetFriendIDLobby
INT UGameServiceSubsystem::GetFriendIDLobby(INT Index)
{
    if (Index < Client->Friends.Num())
        return Client->Friends(Index).LobbyId;
    return -1;
}

// UGameServiceSubsystem::SetJoinFromFriend: 1 to follow a friend, 2 to accept an invitation.
void UGameServiceSubsystem::SetJoinFromFriend(INT JoinFromFriend)
{
    Client->bJoinFriend = JoinFromFriend == 1;
    Client->bJoinInvite = JoinFromFriend == 2;
}

// UGameServiceSubsystem::GetInvitationSearchedIndex
INT UGameServiceSubsystem::GetInvitationSearchedIndex()
{
    return Client->Stats.Invite;
}

// UGameServiceSubsystem::GetLastIndexFriendUpdated
INT UGameServiceSubsystem::GetLastIndexFriendUpdated()
{
    return Client->Stats.Friend;
}

// UGameServiceSubsystem::GetLastIndexInvitationUpdated
INT UGameServiceSubsystem::GetLastIndexInvitationUpdated()
{
    return Client->Stats.UpdatedInvite;
}

// UGameServiceSubsystem::FriendIsOnline
UBOOL UGameServiceSubsystem::FriendIsOnline(INT Index)
{
    return Client->Friends(Index).Status != FRIEND_Offline;
}

// UGameServiceSubsystem::FriendIsPlaying
UBOOL UGameServiceSubsystem::FriendIsPlaying(INT Index)
{
    return Client->Friends(Index).Status == FRIEND_Playing;
}

// UGameServiceSubsystem::GetInviteCount
INT UGameServiceSubsystem::GetInviteCount()
{
    return Client->Invites.Num();
}

// UGameServiceSubsystem::RecentPlayerGetNum
INT UGameServiceSubsystem::RecentPlayerGetNum()
{
    return Client->RecentPlayers.Num();
}

// Scaffolding for the link, not part of the unit.
void Driver_Friends(UGameServiceSubsystem *Service, FString *Texts, INT Index)
{
    Service->UGameServiceSubsystem::GetGroupInfo(Index);
    Service->UGameServiceSubsystem::SendInvitationToAFriend(Index);
    Service->UGameServiceSubsystem::AddFriend(Texts[0]);
    Service->UGameServiceSubsystem::RemoveFriend(Index);
}
