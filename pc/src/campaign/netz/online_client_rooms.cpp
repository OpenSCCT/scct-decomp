// online_client_rooms.cpp -- the lobby and the room that the player of the online client is in
//
// All names are invented.
#include "online_client.h"

// COnlineClient::GetLobby: tells the menus about the lobby.
bool COnlineClient::GetLobby(INT *GroupId, INT *ServerId, INT *NumPlayers, char *Name)
{
    if (!Lobby.GroupId) {
        return false;
    }
    *GroupId = Lobby.GroupId;
    *ServerId = Lobby.ServerId;
    *NumPlayers = Lobby.NumPlayers;
    strncpy(Name, Lobby.Name, 0x20);
    return true;
}

// COnlineClient::AskLobbyInfo: asks how many players the lobby has.
bool COnlineClient::AskLobbyInfo()
{
    return SendGetGroupInfo(Lobby.GroupId, Lobby.ServerId, 0x80);
}

// COnlineClient::JoinRoom: asks the CD key server first; the room follows after its answer.
bool COnlineClient::JoinRoom(INT RoomId, const char *Password)
{
    Join.RoomId = RoomId;
    strncpy(Join.Password, Password, 0x10);
    if (bHasActivation) {
        PendingAction = PENDING_JoinRoom;
        RequestState = REQUEST_Authorization;
        return true;
    }
    return false;
}

// COnlineClient::LeaveRoom: goes back from a room to the lobby. A host hands the room to the guest.
bool COnlineClient::LeaveRoom(INT RoomId, bool bClosed)
{
    SendStatusChange(0, 0);
    if (ChatState == CHAT_Ready) {
        JoinLobbyChat(Lobby.GroupId, Lobby.ServerId);
        ChatState = CHAT_InLobby;
    } else if (ChatState == CHAT_Off) {
        ChatState = CHAT_Wanted;
    }

    if (bHosting && !bClosed) {
        if (Room.NumPlayers == 2 && strlen(Room.Guest)) {
            SendNewMaster(Room.RoomId, Room.ServerId, Room.Guest);
        }
        ForgetCheckedPlayers();
        if (bServerBrowser) {
            AseStop();
            bServerBrowser = false;
        }
    }

    appMemset(&Room, 0, sizeof(Room));
    AddressState = ADDRESS_Ready;
    GuestAddress = 0;
    bHosting = false;
    if (bClosed) {
        return true;
    }
    return SendLeaveGroup(RoomId, Lobby.ServerId);
}

// COnlineClient::StartGame: tells the service that the match of the room begins.
bool COnlineClient::StartGame()
{
    if (AddressState == ADDRESS_InRoom) {
        AddressState = ADDRESS_Ready;
    }
    return SendStartGame(Room.RoomId, Room.ServerId);
}

// COnlineClient::FinishGame: tells the service that the match of the room is over.
bool COnlineClient::FinishGame()
{
    if (Room.Flags & ROOMFLAG_Started) {
        return SendGameFinished(Room.RoomId, Lobby.ServerId);
    }
    return false;
}
