// ubi_client_lobby_events.cpp -- the ubi.com client keeps the list of the lobbies
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../ubi/array_inlines.h"
#include "gameservice_subsystem.h"

#define LOBBY_NAME_LENGTH 0x21
#define LOBBY_NUMBER_LENGTH 4              // "001 " before the name

extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
#define appAtoi _wtoi

// FUbiClient::OnLobbyInfo
void FUbiClient::OnLobbyInfo(_WORD Kind, const ANSICHAR *Name, INT GroupId, INT LobbyId,
    INT ParentId, INT Flags, _WORD unk_a6, const ANSICHAR *Host, const ANSICHAR *unk_a8,
    const ANSICHAR *unk_a9, ANSICHAR *Info, INT InfoSize, INT MaxPlayers, INT NumPlayers, INT Port)
{
    INT Index = FindLobby(LobbyId, GroupId);
    if (Index != -1) {
        TCHAR Number[LOBBY_NUMBER_LENGTH];
        appStrncpy(Number, appFromAnsi(Name, 0), LOBBY_NUMBER_LENGTH);
        if (appAtoi(Number) > 0)
            appStrncpy((*Lobbies)(Index).Name, appFromAnsi(Name + LOBBY_NUMBER_LENGTH, 0),
                       LOBBY_NAME_LENGTH);
        else
            appStrncpy((*Lobbies)(Index).Name, appFromAnsi(Name, 0), LOBBY_NAME_LENGTH);
        (*Lobbies)(Index).NumPlayers = NumPlayers;
        bListChanged[UBILIST_Lobbies] = 1;
    }
}

// FUbiClient::OnLobbyAdded: the lobbies are kept in the order of their numbers.
void FUbiClient::OnLobbyAdded(_WORD Kind, const ANSICHAR *Name, INT GroupId, INT LobbyId,
    INT ParentId, INT Flags, _WORD unk_a6, const ANSICHAR *Host, const ANSICHAR *unk_a8,
    const ANSICHAR *unk_a9, ANSICHAR *Info, INT InfoSize, INT MaxPlayers, INT NumPlayers, INT Port)
{
    if (bRefillLobbies) {
        bRefillLobbies = 0;
        bInRoom = 0;
        SwapLobbies();
        Lobbies->Empty(10);
    }
    TCHAR NumberText[LOBBY_NUMBER_LENGTH];
    appStrncpy(NumberText, appFromAnsi(Name, 0), LOBBY_NUMBER_LENGTH);
    INT Number = appAtoi(NumberText);
    const TCHAR *LobbyName;
    INT Index;
    if (Number > 0) {
        LobbyName = appFromAnsi(Name + LOBBY_NUMBER_LENGTH, 0);
        for (Index = 0; Index < Lobbies->Num(); Index++) {
            if ((*Lobbies)(Index).GroupId == GroupId && (*Lobbies)(Index).LobbyId == LobbyId)
                break;
            if (Number > (*Lobbies)(Index).Number)
                continue;
            if (Number < (*Lobbies)(Index).Number) {
                Lobbies->FArray::InsertZeroed(Index, 1, sizeof(FUbiLobby));
                (*Lobbies)(Index).Rooms.Init();
                break;
            }
        }
    } else {
        LobbyName = appFromAnsi(Name, 0);
        for (Index = 0; Index < Lobbies->Num(); Index++) {
            if ((*Lobbies)(Index).GroupId == GroupId && (*Lobbies)(Index).LobbyId == LobbyId)
                break;
        }
    }
    if (Index == Lobbies->Num()) {
        FArray *List = Lobbies;
        INT New = List->FArray::Add(1, sizeof(FUbiLobby));
        ZeroItems(*List, New, 1, sizeof(FUbiLobby));
        Index = New;
        (*Lobbies)(Index).Rooms.Init();
    }
    (*Lobbies)(Index).Number = Number;
    appStrncpy((*Lobbies)(Index).Name, LobbyName, LOBBY_NAME_LENGTH);
    (*Lobbies)(Index).GroupId = GroupId;
    (*Lobbies)(Index).LobbyId = LobbyId;
    (*Lobbies)(Index).NumPlayers = NumPlayers;
    (*Lobbies)(Index).Rooms.RemoveAll();
    bListChanged[UBILIST_Lobbies] = 1;
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
FMalloc **Driver_MallocAddress()
{
    return &GMalloc;
}
