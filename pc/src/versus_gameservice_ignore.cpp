// versus_gameservice_ignore.cpp -- the game service's lists of friends and ignored players
#include "versus_gameservice_inline_add.h"

#define TEXT_FRIEND_REQUEST_SENT 0x68

// UGameServiceSubsystem::BLIgnorePlayer: takes a player off the friends and ignores him.
void UGameServiceSubsystem::BLIgnorePlayer(FString Value)
{
    Client->UnkFunc_10b3ca00(appToAnsi(*Value, 0));
    INT Friend = -1;
    for (INT i = 0; i < Client->unk_638.Num(); i++)
        if (appStricmp(Client->unk_638(i).Name, *Value) == 0) {
            Friend = i;
            break;
        }
    if (Friend > -1)
        Client->unk_638.Remove(Friend);
    INT Index = AddCleared(Client->BlackList, sizeof(FGameServiceBannedName));
    appStrcpy(Client->BlackList(Index).Name, *Value);
}

// UGameServiceSubsystem::AddFriend: asks a player who is in no list yet to be a friend.
void UGameServiceSubsystem::AddFriend(const FString &PlayerName)
{
    BYTE bAllowed = 1;
    ANSICHAR Name[0x10];
    strcpy(Name, appToAnsi(*PlayerName, 0));
    if (*Accounts(CurrentAccount).Name
        && _stricmp(Name, appToAnsi(*Accounts(CurrentAccount).Name, 0)) == 0)
        return;
    INT i;
    for (i = 0; i < Client->unk_638.Num(); i++)
        if (appStricmp(*PlayerName, Client->unk_638(i).Name) == 0)
            return;
    for (i = 0; i < Client->BlackList.Num(); i++)
        if (appStricmp(Client->BlackList(i).Name, *PlayerName) == 0) {
            bAllowed = 0;
            break;
        }
    for (i = 0; i < Client->Friends.Num(); i++)
        if (appStricmp(Client->Friends(i).Name, *PlayerName) == 0)
            return;
    if (bAllowed) {
        INT Index = AddCleared(Client->unk_638, sizeof(FGameServicePlayer));
        appStrcpy(Client->unk_638(Index).Name, *PlayerName);
        NotifyOnLineEvent(TEXT_FRIEND_REQUEST_SENT);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Ignore(UGameServiceSubsystem *Service, FString *Texts)
{
    Service->UGameServiceSubsystem::BLIgnorePlayer(Texts[0]);
    Service->UGameServiceSubsystem::AddFriend(Texts[1]);
}
