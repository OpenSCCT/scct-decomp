// gameservice_unignore.cpp -- taking a player off the list of ignored players
#include "gameservice_inline_add.h"

// The destructors of a string, which retail expands in this file.
template<> inline TArray<TCHAR>::~TArray() { Remove(0, ArrayNum); }
inline FString::~FString() { Empty(); }

// UGameServiceSubsystem::BLUnIgnorePlayer: takes a player off the ignored ones and lists him.
void UGameServiceSubsystem::BLUnIgnorePlayer(FString PlayerName)
{
    Client->SendDelIgnoreFriend(appToAnsi(*PlayerName, 0));
    INT Friend = -1;
    for (INT i = 0; i < Client->RecentPlayers.Num(); i++)
        if (appStricmp(Client->RecentPlayers(i).Name, *PlayerName) == 0) {
            Friend = i;
            break;
        }
    if (Friend == -1) {
        INT Index = Client->RecentPlayers.AddZeroed();
        appStrcpy(Client->RecentPlayers(Index).Name, *PlayerName);
    }
    INT Ignored = -1;
    for (i = 0; i < Client->BannedNames.Num(); i++)
        if (appStricmp(Client->BannedNames(i).Name, *PlayerName) == 0) {
            Ignored = i;
            break;
        }
    if (Ignored > -1)
        Client->BannedNames.Remove(Ignored);
}

// Scaffolding for the link, not part of the unit.
void Driver_UnIgnore(UGameServiceSubsystem *Service, FString *Texts)
{
    Service->UGameServiceSubsystem::BLUnIgnorePlayer(Texts[0]);
}
