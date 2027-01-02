// online_client_lists.cpp -- the lobbies, the rooms and the ignored players that the service names
//
// All names are invented.
#include "online_client.h"

// COnlineClient::CreateRoom: asks the CD key server first; the room is opened after its answer.
bool COnlineClient::CreateRoom(const TCHAR *Name, const TCHAR *Password,
                               const FMatchSettings *Settings)
{
    strncpy(RoomPassword, appToAnsi(Password), 0x10);
    RoomPassword[0x10] = 0;

    FOnlineMatch Match;
    Match.bPassword = strlen(RoomPassword) > 0;
    Match.Settings = *Settings;
    char Host[0x81];
    char Broadcast[0x81];
    if (OwnAddress.Address) {
        in_addr Own;
        Own.s_addr = htonl(OwnAddress.Address);
        strncpy(Match.HostAddress, inet_ntoa(Own), 0x80);
        Match.HostAddress[0x81] = 0;
    } else if (GetLocalAddress(Host, Broadcast, 1, 0) || GetLocalAddress(Host, Broadcast, 2, 0)) {
        OwnAddress.Address = ntohl(inet_addr(Host));
        strncpy(Match.HostAddress, Host, 0x80);
        Match.HostAddress[0x81] = 0;
    }

    strncpy(NewRoom.Name, appToAnsi(Name), 0x20);
    strncpy(NewRoom.Password, appToAnsi(Password), 0x10);
    NewRoom.Match = Match;
    if (bHasActivation) {
        PendingAction = PENDING_CreateRoom;
        RequestState = REQUEST_Authorization;
        return true;
    }
    return false;
}

// COnlineClient::JoinLobby: enters one of the lobbies that the service named.
bool COnlineClient::JoinLobby(INT GroupId)
{
    for (std::list<FOnlineLobby>::iterator i = Lobbies.begin(); i != Lobbies.end(); ++i) {
        if (GroupId == i->GroupId) {
            return SendJoinLobby(GroupId, i->ServerId, "", 0x100);
        }
    }
    return false;
}

// COnlineClient::AskRooms: asks for the rooms of the lobby.
bool COnlineClient::AskRooms()
{
    if (!Lobby.GroupId) {
        return false;
    }
    Rooms.clear();
    return SendGetGroupInfo(Lobby.GroupId, Lobby.ServerId, 0x100);
}

// COnlineClient::TickPings: measures the way to the hosts of the rooms.
void COnlineClient::TickPings()
{
    if (Rooms.size()) {
        Pinger.Receive();
        for (std::list<FOnlineRoom>::iterator i = Rooms.begin(); i != Rooms.end(); ++i) {
            Pinger.Send(&i->Match.Ping);
            Pinger.Check(&i->Match.Ping);
        }
        Pinger.BeginRound();
    }
}

// COnlineClient::IsIgnored: whether the player does not want to hear of another one.
bool COnlineClient::IsIgnored(const char *Name)
{
    for (std::list<std::string>::iterator i = IgnoredNames.begin(); i != IgnoredNames.end(); ++i) {
        if (appStricmp(i->c_str(), Name) == 0) {
            return true;
        }
    }
    return false;
}

// COnlineClient::InviteFriend: asks a friend into the room. The result is always false.
bool COnlineClient::InviteFriend(const char *Name)
{
    if (Room.RoomId && Room.Match.bPassword) {
        FOnlineInvitation Invitation;
        Invitation.ServerId = Room.ServerId;
        Invitation.RoomId = Room.RoomId;
        strncpy(Invitation.Sender, UserName, 0x20);
        strncpy(Invitation.RoomName, Room.Name, 0x20);
        strncpy(Invitation.Password, RoomPassword, 0x10);
        memcpy(&Invitation.Match, &Room.Match, sizeof(Invitation.Match));
        SendPeerPlayer(Name, &Invitation, sizeof(Invitation));
    }
    return false;
}

// COnlineClient::AskAllLobbies: asks for the rooms of every lobby, then for the first one itself.
bool COnlineClient::AskAllLobbies()
{
    Rooms.clear();
    for (std::list<FOnlineLobby>::iterator i = Lobbies.begin(); i != Lobbies.end(); ++i) {
        SendGetGroupInfo(i->GroupId, i->ServerId, 0x100);
    }
    bool bSent = SendGetGroupInfo(Lobbies.begin()->GroupId, Lobbies.begin()->ServerId, 0x40);
    RequestState = REQUEST_RoomLists;
    return bSent;
}

// COnlineClient::AskIgnoredNames: asks for the players that this one ignores.
bool COnlineClient::AskIgnoredNames()
{
    if (!bFriendsOpen) {
        return false;
    }
    IgnoredNames.clear();
    bool bSent = SendIgnoreList() >= 0;
    return bSent;
}

// COnlineClient::ListRooms: shows all rooms to the menus, those with a free place first.
void COnlineClient::ListRooms(void *Context, FOnlineRoomProc Proc)
{
    RoomContext = Context;
    RoomProc = Proc;
    if (Proc && Context) {
        std::list<FOnlineRoom>::iterator i = Rooms.begin();
        std::list<FOnlineRoom>::iterator End = Rooms.end();
        bListingRooms = true;
        std::list<FOnlineRoom> Sorted;
        while (i != End) {
            if (i->NumPlayers < i->MaxPlayers) {
                Sorted.push_front(*i);
            } else {
                Sorted.push_back(*i);
            }
            ++i;
        }
        i = Sorted.begin();
        while (i != Sorted.end()) {
            RoomProc(RoomContext, i->RoomId, i->ServerId, i->Name, i->NumPlayers, &i->Match,
                     i->Version, i->Game);
            ++i;
        }
        bListingRooms = false;
    }
}
