// versus_gameservice_ignore.cpp -- the game service's lists of friends and ignored players
#include "versus_gameservice_inline_add.h"

#define TEXT_FRIEND_REQUEST_SENT 0x68

// UGameServiceSubsystem::BLIgnorePlayer: takes a player off the friends and ignores him.
void UGameServiceSubsystem::BLIgnorePlayer(FString Value)
{
    Client->UnkFunc_10b3ca00(appToAnsi(*Value, 0));
    INT Friend = -1;
    for (INT i = 0; i < Client->RecentPlayers.Num(); i++)
        if (appStricmp(Client->RecentPlayers(i).Name, *Value) == 0) {
            Friend = i;
            break;
        }
    if (Friend > -1)
        Client->RecentPlayers.Remove(Friend);
    INT Index = Client->BannedNames.AddZeroed();
    appStrcpy(Client->BannedNames(Index).Name, *Value);
}

// UGameServiceSubsystem::AddRecentPlayer: lists a player who is in no list yet.
void UGameServiceSubsystem::AddRecentPlayer(const FString &PlayerName)
{
    BYTE bAllowed = 1;
    ANSICHAR Name[0x10];
    strcpy(Name, appToAnsi(*PlayerName, 0));
    if (*Accounts(CurrentAccount).Name
        && _stricmp(Name, appToAnsi(*Accounts(CurrentAccount).Name, 0)) == 0)
        return;
    INT i;
    for (i = 0; i < Client->RecentPlayers.Num(); i++)
        if (appStricmp(*PlayerName, Client->RecentPlayers(i).Name) == 0)
            return;
    for (i = 0; i < Client->BannedNames.Num(); i++)
        if (appStricmp(Client->BannedNames(i).Name, *PlayerName) == 0) {
            bAllowed = 0;
            break;
        }
    for (i = 0; i < Client->Friends.Num(); i++)
        if (appStricmp(Client->Friends(i).Name, *PlayerName) == 0)
            return;
    if (bAllowed) {
        INT Index = Client->RecentPlayers.AddZeroed();
        appStrcpy(Client->RecentPlayers(Index).Name, *PlayerName);
        NotifyOnLineEvent(TEXT_FRIEND_REQUEST_SENT);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Ignore(UGameServiceSubsystem *Service, FString *Texts)
{
    Service->UGameServiceSubsystem::BLIgnorePlayer(Texts[0]);
    Service->UGameServiceSubsystem::AddRecentPlayer(Texts[1]);
}
