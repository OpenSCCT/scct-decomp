// versus_gameservice_friends.cpp -- answering and inviting the game service's friends
#include "versus_gameservice.h"

#define TEXT_LEAVE_MATCH_FIRST 0x6a

// The room a friend is invited to.
struct FGameServiceInvitation {
    INT      unk_0;
    INT      unk_4;
    INT      unk_8;
    INT      PasswordLength;
    ANSICHAR Password[0x70];
};

// UGameServiceSubsystem::GetGroupInfo: asks for the room of an invitation.
void UGameServiceSubsystem::GetGroupInfo(INT Index)
{
    Client->Stats.unk_8[0] = -1;
    Client->Stats.unk_38[2] = Client->Invites(Index).RoomId;
    Client->Stats.unk_38[1] = Client->Invites(Index).unk_4;
    Client->Stats.unk_38[0] = Client->Invites(Index).GroupId;
    Client->Stats.Invite = Index;
    if (Client->Room.unk_410 && Client->Room.RoomId != Client->Stats.unk_38[2])
        NotifyOnLineEvent(TEXT_LEAVE_MATCH_FIRST);
    else
        Client->UnkFunc_10b3cb10(Client->Invites(Index).GroupId, Client->Invites(Index).RoomId, 0x40);
}

// UGameServiceSubsystem::SendInvitationToAFriend: invites a friend to the room and its password.
void UGameServiceSubsystem::SendInvitationToAFriend(INT Index)
{
    if (Index > -1 && Index < Client->Friends.Num()) {
        const ANSICHAR *Name = appToAnsi(Client->Friends(Index).Name, 0);
        Client->UnkFunc_10b3cc20(Client->Room.GroupId, Client->GetLobbyId(), Name);
        ANSICHAR Password[0x80];
        FGameServiceInvitation Invitation;
        Invitation.unk_0 = Client->Room.RoomId;
        Invitation.unk_4 = Client->Room.unk_4;
        Invitation.unk_8 = Client->Room.GroupId;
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

// Scaffolding for the link, not part of the unit.
void Driver_Friends(UGameServiceSubsystem *Service, FString *Texts, INT Index)
{
    Service->UGameServiceSubsystem::GetGroupInfo(Index);
    Service->UGameServiceSubsystem::SendInvitationToAFriend(Index);
    Service->UGameServiceSubsystem::AddFriend(Texts[0]);
    Service->UGameServiceSubsystem::RemoveFriend(Index);
}
