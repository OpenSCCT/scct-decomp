// versus_gameservice_unignore.cpp -- taking a player off the list of ignored players
#include "versus_gameservice_inline_add.h"

// The destructors of a string, which retail expands in this file.
template<> inline TArray<TCHAR>::~TArray() { Remove(0, ArrayNum); }
inline FString::~FString() { Empty(); }

// UGameServiceSubsystem::BLUnIgnorePlayer: takes a player off the ignored ones and lists him.
void UGameServiceSubsystem::BLUnIgnorePlayer(FString Value)
{
    Client->UnkFunc_10b3ca20(appToAnsi(*Value, 0));
    INT Friend = -1;
    for (INT i = 0; i < Client->unk_638.Num(); i++)
        if (appStricmp(Client->unk_638(i).Name, *Value) == 0) {
            Friend = i;
            break;
        }
    if (Friend == -1) {
        INT Index = AddCleared(Client->unk_638, sizeof(FGameServicePlayer));
        appStrcpy(Client->unk_638(Index).Name, *Value);
    }
    INT Ignored = -1;
    for (i = 0; i < Client->BlackList.Num(); i++)
        if (appStricmp(Client->BlackList(i).Name, *Value) == 0) {
            Ignored = i;
            break;
        }
    if (Ignored > -1)
        Client->BlackList.Remove(Ignored);
}

// Scaffolding for the link, not part of the unit.
void Driver_UnIgnore(UGameServiceSubsystem *Service, FString *Texts)
{
    Service->UGameServiceSubsystem::BLUnIgnorePlayer(Texts[0]);
}
