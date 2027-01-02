// online_client_player_events.cpp -- what the ubi.com service reports about players in rooms
//
// The names of these methods are those of the library's interface, which are invented as well.
#include "online_client.h"

// COnlineClient::OnPlayerJoined: a player entered a room or the lobby.
void COnlineClient::OnPlayerJoined(const char *Name, bool bFlag, int *Groups,
                                   unsigned short Count, int ServerId, const char *Address,
                                   const char *LocalAddress, unsigned short unk_a7, char *Info,
                                   int InfoSize, bool bSingle, unsigned short Flags)
{
    if (*Groups == Room.RoomId && ServerId == Room.ServerId) {
        if (bHosting && appStricmp(Name, UserName) != 0) {
            strncpy(Room.Guest, Name, 0xf);
            if (InfoSize == sizeof(DWORD)) {
                GuestAddress = *(DWORD *)Info;
            }
        }
        if (appStricmp(Name, Room.Creator) != 0) {
            Room.NumPlayers++;
        }
    }
    if (JoinedProc) {
        JoinedProc(JoinedContext, Name, *Groups, ServerId);
    }

    if (appStricmp(Name, UserName) != 0) {
        for (std::list<FOnlineRoom>::iterator i = Rooms.begin(); i != Rooms.end(); ++i) {
            if (i->RoomId == *Groups && i->ServerId == ServerId) {
                if (appStricmp(Name, i->Creator) != 0) {
                    i->NumPlayers++;
                }
                if (RoomProc) {
                    RoomProc(RoomContext, i->RoomId, i->ServerId, i->Name, i->NumPlayers,
                             &i->Match, i->Version, i->Game);
                }
            }
        }
    }
}

// COnlineClient::OnPlayerLeft: a player left a room or the lobby.
void COnlineClient::OnPlayerLeft(const char *Name, int GroupId, int ServerId)
{
    if (GroupId == Room.RoomId && ServerId == Room.ServerId) {
        Room.NumPlayers--;
        if (appStricmp(Room.Creator, Name) == 0) {
            if (AddressState == ADDRESS_InRoom) {
                AddressState = ADDRESS_Ready;
            }
        } else {
            for (std::list<std::string>::iterator i = IgnoredNames.begin();
                 i != IgnoredNames.end(); ++i) {
                if (appStricmp(i->c_str(), Name) == 0) {
                    return;
                }
            }
            if (appStricmp(Name, Room.Guest) == 0) {
                strncpy(Room.Guest, "", 0xf);
            }
            GuestAddress = 0;
        }
    }
    if (LeftProc) {
        LeftProc(LeftContext, Name, GroupId, ServerId);
    }

    if (appStricmp(Name, UserName) != 0) {
        for (std::list<FOnlineRoom>::iterator j = Rooms.begin(); j != Rooms.end(); ++j) {
            if (j->RoomId == GroupId && j->ServerId == ServerId) {
                j->NumPlayers--;
                if (RoomProc) {
                    RoomProc(RoomContext, j->RoomId, j->ServerId, j->Name, j->NumPlayers,
                             &j->Match, j->Version, j->Game);
                }
            }
        }
    }
}
