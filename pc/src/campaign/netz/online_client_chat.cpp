// online_client_chat.cpp -- the chat between the players of a lobby
//
// All names are invented.
#include "online_client.h"

// COnlineClient::TickChat: takes the chat one step further.
void COnlineClient::TickChat()
{
    switch (ChatState) {
    case CHAT_Failed:
        if (StopChatThread()) {
            ChatState = CHAT_Wanted;
        }
        return;
    case CHAT_Off:
    case CHAT_Connecting:
        return;
    case CHAT_Wanted:
        if (StartChatThread()) {
            ChatState = CHAT_Connecting;
        }
        return;
    case CHAT_Connected:
        if (StopChatThread()) {
            LoginIrc(ChatName, "SPLINTERCELL3PCCOOP", UserName);
            ChatState = CHAT_LoggingIn;
        }
        break;
    case CHAT_Ready:
        if (!Room.RoomId && Lobby.GroupId) {
            JoinLobbyChat(Lobby.GroupId, Lobby.ServerId);
            ChatState = CHAT_InLobby;
        }
        break;
    }

    EnterCriticalSection(&GOnlineLock);
    if (!UpdateIrc()) {
        ChatState = CHAT_Wanted;
    }
    LeaveCriticalSection(&GOnlineLock);
}

// COnlineClient::SendChat: says something in the lobby.
bool COnlineClient::SendChat(const char *Text)
{
    if (ChatState == CHAT_Ready) {
        if (!Room.RoomId && Lobby.GroupId) {
            JoinLobbyChat(Lobby.GroupId, Lobby.ServerId);
            SendLobbyMessage(Lobby.GroupId, Lobby.ServerId, Text);
            ChatState = CHAT_InLobby;
            return true;
        }
        return false;
    }
    if (ChatState == CHAT_InLobby && strlen(Text)) {
        SendLobbyMessage(Lobby.GroupId, Lobby.ServerId, Text);
        return true;
    }
    return false;
}

// COnlineClient::ReceiveChat: hands a line of the chat to the menus.
void COnlineClient::ReceiveChat(const char *Name, const char *Text)
{
    if (ChatProc) {
        ChatProc(ChatContext, Name, Text);
    }
}
