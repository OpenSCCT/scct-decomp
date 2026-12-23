// versus_ubi_client_lobby_events.cpp -- the ubi.com client keeps the list of the lobbies
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_ubi_array_inlines.h"
#include "versus_gameservice_subsystem.h"

#define LOBBY_NAME_LENGTH 0x21
#define LOBBY_NUMBER_LENGTH 4              // "001 " before the name

extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
#define appAtoi _wtoi

// FUbiClient::LobbyUpdated
void FUbiClient::LobbyUpdated(INT A, const ANSICHAR *Name, INT GroupId, INT LobbyId, INT E, INT F,
                              INT G, INT H, INT I, INT J, INT K, INT L, INT M, INT NumPlayers,
                              INT O)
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
        bEvents[0] = 1;
    }
}

// FUbiClient::LobbyAdded: the lobbies are kept in the order of their numbers.
void FUbiClient::LobbyAdded(INT A, const ANSICHAR *Name, INT GroupId, INT LobbyId, INT E, INT F,
                            INT G, INT H, INT I, INT J, INT K, INT L, INT M, INT NumPlayers,
                            INT O)
{
    if (unk_828) {
        unk_828 = 0;
        unk_82c = 0;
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
        INT New = List->Add(1, sizeof(FUbiLobby));
        List->ZeroItems(New, 1, sizeof(FUbiLobby));
        Index = New;
        (*Lobbies)(Index).Rooms.Init();
    }
    (*Lobbies)(Index).Number = Number;
    appStrncpy((*Lobbies)(Index).Name, LobbyName, LOBBY_NAME_LENGTH);
    (*Lobbies)(Index).GroupId = GroupId;
    (*Lobbies)(Index).LobbyId = LobbyId;
    (*Lobbies)(Index).NumPlayers = NumPlayers;
    (*Lobbies)(Index).Rooms.RemoveAll();
    bEvents[0] = 1;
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
