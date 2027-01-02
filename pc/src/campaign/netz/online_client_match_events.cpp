// online_client_match_events.cpp -- what the ubi.com lobby says about the start of a match
//
// The names of the events are those of the ubi.com library. The others are invented.
#include "online_client.h"


// COnlineClient::OnStartGame: the lobby lets the host start. The host is ready at once.
void COnlineClient::OnStartGame(unsigned char Result, int Error, int RoomId, int ServerId)
{
    if (Result == UBI_ANSWER_OK) {
        SendGameReady(Room.RoomId, Room.ServerId, 0, 0, 0, 0);
    } else {
        SetError(ERRORFROM_Lobby, Error, 1);
    }
}

// COnlineClient::OnGameReady: the lobby knows that the host is ready, or refuses.
void COnlineClient::OnGameReady(unsigned char Result, int Error, int RoomId, int ServerId)
{
    if (Result != UBI_ANSWER_OK) {
        SetError(ERRORFROM_Lobby, Error, 1);
    }
}

// COnlineClient::OnGameStarted: the match begins. The player leaves the chat of the lobby.
void COnlineClient::OnGameStarted(int RoomId, int ServerId, char *Info, int InfoSize,
                                  const char *Address, const char *LocalAddress,
                                  unsigned short Port)
{
    if (ChatState == CHAT_InLobby) {
        PartLobbyChat(Lobby.GroupId, Lobby.ServerId, "I LEAVE");
        ChatState = CHAT_Ready;
    } else if (ChatState != CHAT_Ready) {
        StopChatThread();
        ChatState = CHAT_Off;
    }
    SendGameConnected(RoomId, ServerId);
}
