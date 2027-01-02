// online_client_lobby_events.cpp -- what the ubi.com service reports about lobbies and rooms
//
// The names of these methods are those of the library's interface, which are invented as well.
#include "online_client.h"
#include "byte_copy.h"

// COnlineClient::OnLobbyLogin: the lobby server can be asked now.
void COnlineClient::OnLobbyLogin(unsigned char Result, int Error)
{
    if (Result == UBI_ANSWER_OK) {
        bLobbyOpen = true;
    } else {
        SetError(ERRORFROM_Lobby, Error, 1);
    }
}

// COnlineClient::OnDisconnected: the connection to the lobby server broke.
void COnlineClient::OnDisconnected()
{
    bLobbyOpen = false;
}

// COnlineClient::OnCreateRoom: the new room exists. Its host enters it like any other player.
void COnlineClient::OnCreateRoom(unsigned char Result, int Error, const char *Name, int RoomId,
                                 int ServerId)
{
    if (Result == UBI_ANSWER_OK) {
        bServerBrowser = AseStart(UBI_PORT_SERVER_BROWSER, 1, 0) != 0;
        bHosting = true;
        RequestState = REQUEST_EnterNewRoom;
        SendJoinRoom(RoomId, ServerId, RoomPassword, false, GOnlineGameVersion, 0x1c0);
    } else {
        SetError(ERRORFROM_Lobby, Error, 1);
        RequestState = REQUEST_None;
    }
}

// COnlineClient::OnJoinLobby: the player is in a lobby.
void COnlineClient::OnJoinLobby(unsigned char Result, int Error, const char *Name, int GroupId,
                                int ServerId)
{
    if (Result == UBI_ANSWER_OK) {
        if (ChatState == CHAT_Ready) {
            JoinLobbyChat(GroupId, ServerId);
            ChatState = CHAT_InLobby;
        }
        DWORD Address = OwnAddress.Address;
        SendChangePlayerInfo(&Address, sizeof(Address));
        bAddressSent = true;
        std::list<FOnlineLobby>::iterator End = Lobbies.end();
        for (std::list<FOnlineLobby>::iterator i = Lobbies.begin(); i != End; ++i) {
            if (GroupId == i->GroupId) {
                Lobby.GroupId = i->GroupId;
                Lobby.ServerId = i->ServerId;
                strcpy(Lobby.Name, i->Name);
                Lobby.NumPlayers = i->NumPlayers;
                Lobby.MaxPlayers = i->MaxPlayers;
                break;
            }
        }
        NumFreeRooms = 0;
    } else {
        SetError(ERRORFROM_Lobby, Error, 1);
    }
}

// COnlineClient::OnJoinRoom: the player is in a room. What the list says of it is taken over.
void COnlineClient::OnJoinRoom(unsigned char Result, int Error, const char *Name, int RoomId,
                               int ServerId)
{
    RequestState = REQUEST_None;
    if (Result == UBI_ANSWER_OK) {
        Room.RoomId = RoomId;
        Room.ServerId = ServerId;
        std::list<FOnlineRoom>::iterator End = Rooms.end();
        for (std::list<FOnlineRoom>::iterator i = Rooms.begin(); i != End; ++i) {
            if (i->RoomId == RoomId && i->ServerId == ServerId) {
                Room.MaxPlayers = i->MaxPlayers;
                Room.NumPlayers = i->NumPlayers;
                Room.GroupId = i->GroupId;
                memcpy(&Room.Match, &i->Match, sizeof(Room.Match));
                strncpy(Room.Name, i->Name, 0x20);
                strncpy(Room.Creator, i->Creator, 0xf);
                strncpy(Room.Address, i->Address, 0x80);
                strncpy(Room.LocalAddress, i->LocalAddress, 0x80);
                Room.Name[0x20] = 0;
            }
        }
        SendStatusChange(2, 0);
        AddressState = ADDRESS_InRoom;
    } else {
        SetError(ERRORFROM_Lobby, Error, 1);
    }
}

// COnlineClient::OnRoomAdded: the lobby has one room more.
void COnlineClient::OnRoomAdded(short Kind, const char *Name, int RoomId, int ServerId,
                                int GroupId, int Flags, short unk_a6, const char *Host,
                                const char *unk_a8, const char *unk_a9, const char *Version,
                                const char *Game, char *Info, int InfoSize,
                                unsigned int MaxPlayers, unsigned int NumPlayers,
                                unsigned int MaxVisitors, unsigned int NumVisitors,
                                const char *Address, const char *LocalAddress, int Port)
{
    if (InfoSize == sizeof(FOnlineMatch)) {
        FOnlineRoom Entry;
        Entry.RoomId = RoomId;
        Entry.ServerId = ServerId;
        Entry.GroupId = GroupId;
        Entry.MaxPlayers = MaxPlayers;
        Entry.NumPlayers = NumPlayers;
        Entry.Flags = Flags;
        strncpy(Entry.Address, Address, 0x80);
        strncpy(Entry.LocalAddress, LocalAddress, 0x80);
        strncpy(Entry.Version, Version, 0x20);
        strncpy(Entry.Game, Game, 0x20);
        memcpy(&Entry.Match, Info, sizeof(Entry.Match));
        Entry.Match.Ping.NumFailures = 0;
        Entry.Match.Ping.Sequence = 0;
        Entry.Match.Ping.SendTime = 0;
        Entry.Match.Ping.Ping = PING_Unknown;
        strncpy(Entry.Match.Ping.Address, Entry.Match.HostAddress, 0xf);
        strncpy(Entry.Name, Name, 0x20);
        strncpy(Entry.Creator, Host, 0xf);
        Entry.Name[0x20] = 0;

        std::list<FOnlineRoom>::iterator End = Rooms.end();
        bool bKnown = false;
        for (std::list<FOnlineRoom>::iterator i = Rooms.begin(); i != End; ++i) {
            if (i->RoomId == RoomId && i->ServerId == ServerId) {
                bKnown = true;
                break;
            }
        }
        if (!bKnown) {
            Rooms.push_back(Entry);
            if (NumPlayers < MaxPlayers) {
                NumFreeRooms++;
            }
        }
        if (RoomProc) {
            RoomProc(RoomContext, RoomId, ServerId, Name, NumPlayers, &Entry.Match, Version, Game);
        }
    }
}

// COnlineClient::OnLobbyAdded: the service has one lobby more.
void COnlineClient::OnLobbyAdded(short Kind, const char *Name, int GroupId, int ServerId,
                                 int ParentId, int Flags, short unk_a6, const char *Host,
                                 const char *unk_a8, const char *unk_a9, char *Info,
                                 int InfoSize, unsigned int MaxPlayers, unsigned int NumPlayers,
                                 int Port)
{
    FOnlineLobby Entry;
    Entry.GroupId = GroupId;
    Entry.ServerId = ServerId;
    Entry.NumPlayers = NumPlayers;
    Entry.MaxPlayers = MaxPlayers;
    strncpy(Entry.Name, Name, 0x20);
    Entry.Name[0x20] = 0;
    Lobbies.push_back(Entry);
    if (LobbyProc) {
        LobbyProc(LobbyContext, GroupId, Name, NumPlayers);
    }
}

// COnlineClient::OnRoomInfo: something of a room changed.
void COnlineClient::OnRoomInfo(short Kind, const char *Name, int RoomId, int ServerId,
                               int GroupId, int Flags, short unk_a6, const char *Host,
                               const char *unk_a8, const char *unk_a9, const char *Version,
                               const char *Game, char *Info, int InfoSize,
                               unsigned int MaxPlayers, unsigned int NumPlayers,
                               unsigned int MaxVisitors, unsigned int NumVisitors,
                               const char *Address, const char *LocalAddress, int Port)
{
    if (InfoSize != sizeof(FOnlineMatch)) {
        return;
    }

    if (RoomId == Room.RoomId && ServerId == Room.ServerId) {
        Room.MaxPlayers = MaxPlayers;
        Room.NumPlayers = NumPlayers;
        Room.GroupId = GroupId;
        Room.Flags = Flags;
        CopyBytes(&Room.Match, Info, sizeof(Room.Match));
        strncpy(Room.Address, Address, 0x80);
        strncpy(Room.LocalAddress, LocalAddress, 0x80);
    }

    FOnlineMatch *Match = 0;
    for (std::list<FOnlineRoom>::iterator i = Rooms.begin(); i != Rooms.end(); ++i) {
        if (i->RoomId == RoomId && i->ServerId == ServerId) {
            if (i->NumPlayers != NumPlayers) {
                if (NumPlayers < MaxPlayers) {
                    NumFreeRooms++;
                } else {
                    NumFreeRooms--;
                }
            }
            i->NumPlayers = NumPlayers;
            i->MaxPlayers = MaxPlayers;
            i->GroupId = GroupId;
            CopyBytes(&i->Match, Info, sizeof(FOnlineMatch));
            strncpy(i->Name, Name, 0x20);
            strncpy(i->Creator, Host, 0xf);
            strncpy(i->Address, Address, 0x80);
            strncpy(i->LocalAddress, LocalAddress, 0x80);
            strncpy(i->Version, Version, 0x20);
            strncpy(i->Game, Game, 0x20);
            Match = &i->Match;
            break;
        }
    }
    if (RoomProc && Match) {
        RoomProc(RoomContext, RoomId, ServerId, Name, NumPlayers, Match, Version, Game);
    }
}

// COnlineClient::OnLobbyInfo: something of a lobby changed.
void COnlineClient::OnLobbyInfo(short Kind, const char *Name, int GroupId, int ServerId,
                                int ParentId, int Flags, short unk_a6, const char *Host,
                                const char *unk_a8, const char *unk_a9, char *Info,
                                int InfoSize, unsigned int MaxPlayers, unsigned int NumPlayers,
                                int Port)
{
    if (LobbyProc) {
        LobbyProc(LobbyContext, GroupId, Name, NumPlayers);
    }
}

// COnlineClient::OnGroupRemoved: a room or a lobby is gone.
void COnlineClient::OnGroupRemoved(int GroupId, int ServerId)
{
    std::list<FOnlineRoom>::iterator LastRoom = Rooms.end();
    for (std::list<FOnlineRoom>::iterator i = Rooms.begin(); i != LastRoom; ++i) {
        if (i->RoomId == GroupId && i->ServerId == ServerId) {
            if (i->NumPlayers < i->MaxPlayers) {
                NumFreeRooms--;
            }
            if (RemovedProc) {
                RemovedProc(RemovedContext, GroupId, ServerId);
            }
            Rooms.erase(i);
            break;
        }
    }
    std::list<FOnlineLobby>::iterator LastLobby = Lobbies.end();
    for (std::list<FOnlineLobby>::iterator j = Lobbies.begin(); j != LastLobby; ++j) {
        if (j->GroupId == GroupId && j->ServerId == ServerId) {
            Lobbies.erase(j);
            break;
        }
    }

    if (Room.RoomId == GroupId && Room.ServerId == ServerId) {
        SendStatusChange(0, 0);
        if (ChatState == CHAT_Ready) {
            JoinLobbyChat(Lobby.GroupId, Lobby.ServerId);
            ChatState = CHAT_InLobby;
        }
        appMemset(&Room, 0, sizeof(Room));
        ForgetCheckedPlayers();
        AddressState = ADDRESS_Ready;
        bHosting = false;
    }
}

// COnlineClient::OnMasterChanged: a room has another host now, perhaps this player.
void COnlineClient::OnMasterChanged(int RoomId, int ServerId, const char *Name,
                                    const char *Address, const char *LocalAddress)
{
    // BUG: the second test compares the server with the room.
    if (RoomId == Room.RoomId && ServerId == Room.RoomId && appStricmp(UserName, Name) == 0) {
        SetHosting(true);
        bHosting = true;
    }
    for (std::list<FOnlineRoom>::iterator i = Rooms.begin(); i != Rooms.end(); ++i) {
        if (i->RoomId == RoomId && i->ServerId == ServerId) {
            strncpy(i->Creator, Name, 0xf);
            strncpy(i->Address, Address, 0x80);
            strncpy(i->LocalAddress, LocalAddress, 0x80);
        }
    }
}

// COnlineClient::OnKickPlayer: answers to the request to send a player out.
void COnlineClient::OnKickPlayer(unsigned char Result, int Error, const char *Name, int RoomId,
                                 int ServerId)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Lobby, Error, 1);
    }
}

// COnlineClient::OnLeaveGroup: the player left a room or the lobby.
void COnlineClient::OnLeaveGroup(unsigned char Result, int Error, int GroupId, int ServerId)
{
    if (Result == UBI_ANSWER_OK) {
        if (GroupId == Room.RoomId && ServerId == Room.ServerId) {
            memset(&Room, 0, sizeof(Room));
        } else if (GroupId == Lobby.GroupId && ServerId == Lobby.ServerId) {
            Rooms.clear();
            memset(&Room, 0, sizeof(Room));
            memset(&Lobby, 0, sizeof(Lobby));
        }
    } else {
        SetError(ERRORFROM_Lobby, Error, 1);
    }
}

// COnlineClient::OnGroupConfigUpdate: the flags of a room changed.
void COnlineClient::OnGroupConfigUpdate(int RoomId, int ServerId, int Flags)
{
    if (RoomId == Room.RoomId && ServerId == Room.ServerId) {
        Room.Flags = Flags;
    }
    for (std::list<FOnlineRoom>::iterator i = Rooms.begin(); i != Rooms.end(); ++i) {
        if (i->RoomId == RoomId && i->ServerId == ServerId) {
            i->Flags = Flags;
            break;
        }
    }
}
