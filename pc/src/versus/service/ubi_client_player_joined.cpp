// ubi_client_player_joined.cpp -- someone joins the room or a lobby of the ubi.com client
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../core/app_from_ansi.h"
#include "../ubi/array_inlines.h"
#include "gameservice_subsystem.h"

enum { AUTH_Checked = 1, AUTH_Waiting = 2 };       // FUbiPlayer::AuthState

// The CD key library: names a player whose key is to be checked.
int __stdcall UbiCdKeyValidate(void *Client, void *Game, const FAuthId *AuthId,
                               const ANSICHAR *Name, INT Version);

// FUbiClient::OnPlayerJoined
void FUbiClient::OnPlayerJoined(const ANSICHAR *Name, bool bFlag, INT *GroupId, _WORD Count,
    INT LobbyId, const ANSICHAR *Address, const ANSICHAR *LocalAddress, _WORD Ping,
    ANSICHAR *Info, INT InfoSize, bool bSingle, _WORD Flags)
{
    INT i;
    INT Lobby;
    if (Room.bValid && Room.RoomId == *GroupId && Room.LobbyId == LobbyId) {
        Lobby = FindLobby(LobbyId, Room.GroupId);
        if (Lobby != -1) {
            (*Lobbies)(Lobby).NumPlayers++;
            bListChanged[UBILIST_Lobbies] = 1;
        }
        for (i = 0; i < Players.Num(); i++) {
            if (appStricmp(Players(i).Name, appFromAnsi(Name, 0)) == 0)
                return;
        }
        INT Index = Players.AddZeroed();
        wcscpy(Players(Index).Name, appFromAnsi(Name, 0));
        Players(Index).Flags = Flags;
        Players(Index).Ping = Ping;
        Players(Index).JoinTime = appSeconds();
        if (InfoSize == sizeof(FUbiPlayerInfo)) {
            const FUbiPlayerInfo *Data = (const FUbiPlayerInfo *)Info;
            Players(Index).AuthId = Data->AuthId;
            Players(Index).Addresses[0].Address = Data->Addresses[0].Address;
            Players(Index).Addresses[0].Port = Data->Addresses[0].Port;
            Players(Index).Addresses[1].Address = Data->Addresses[1].Address;
            Players(Index).Addresses[1].Port = Data->Addresses[1].Port;
            Players(Index).Addresses[2].Address = Data->Addresses[2].Address;
            Players(Index).Addresses[2].Port = Data->Addresses[2].Port;
        }
        BYTE bOwn = _stricmp(Name, appToAnsi(*Owner->Accounts(Owner->CurrentAccount).Name, 0)) == 0;
        if (State == UBISTATE_Hosting) {
            if (bOwn) {
                Players(Index).AuthState = AUTH_Waiting;
                Players(Index).AuthId = AuthId;
            } else {
                Players(Index).AuthState = AUTH_Checked;
                DisconnectedPlayers &= ~(1 << Index);
                UbiCdKeyValidate(CDKeyClient, &CDKeyServer, &Players(Index).AuthId,
                                 UBI_CD_KEY_GAME_NAME, 3);
            }
            Owner->UpdateMatch();
        } else {
            Players(Index).AuthState = AUTH_Checked;
        }
        BYTE bRemember = 1;
        if (!bOwn) {
            for (i = 0; i < RecentPlayers.Num(); i++) {
                if (_stricmp(Name, appToAnsi(RecentPlayers(i).Name, 0)) == 0)
                    return;
            }
            for (i = 0; i < BannedNames.Num(); i++) {
                if (appStricmp(BannedNames(i).Name, appAnsiToText(Name, 0)) == 0) {
                    bRemember = 0;
                    break;
                }
            }
            for (i = 0; i < Friends.Num(); i++) {
                if (appStricmp(Friends(i).Name, appAnsiToText(Name, 0)) == 0)
                    return;
            }
            if (bRemember) {
                FArray *List = &RecentPlayers;
                INT New = List->FArray::Add(1, sizeof(FUbiPlayer));
                ZeroItems(*List, New, 1, sizeof(FUbiPlayer));
                Index = New;
                wcscpy(RecentPlayers(Index).Name, appAnsiToText(Name, 0));
                RecentPlayers(Index).Flags = Flags;
                RecentPlayers(Index).Ping = Ping;
                bListChanged[UBILIST_Players] = 1;
            }
        }
    } else {
        Lobby = FindLobby(LobbyId, *GroupId);
        if (Lobby != -1) {
            (*Lobbies)(Lobby).NumPlayers++;
            bListChanged[UBILIST_Lobbies] = 1;
        }
    }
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
