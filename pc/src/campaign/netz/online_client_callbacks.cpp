// online_client_callbacks.cpp -- hands what the ubi.com library reports to the online client
//
// All names are invented. The texts for the log are those of the game.
#include "online_client_callbacks.h"

// OnChatWelcome: the chat server took the login.
void __stdcall OnChatWelcome()
{
    if (GOnlineClient) {
        GOnlineClient->Log("Chat server logging successfull");
        GOnlineClient->ChatState = CHAT_Ready;
    }
}

// OnChatNowAway: the player is marked as away.
void __stdcall OnChatNowAway()
{
    if (GOnlineClient) {
        GOnlineClient->Log("Chat: player is away");
    }
}

// OnChatBack: the player is back.
void __stdcall OnChatBack()
{
    if (GOnlineClient) {
        GOnlineClient->Log("Chat: player is not away");
    }
}

// OnChatQuit: another player left the chat server.
void __stdcall OnChatQuit(char *Nick, char *Text)
{
    if (GOnlineClient) {
        GOnlineClient->Log("%s has quit the chat universe. \"%s\"", Nick, Text);
    }
}

// OnChatJoin: another player came into the chat of the lobby.
void __stdcall OnChatJoin(char *Nick, int LobbyId, int GroupId)
{
    if (GOnlineClient) {
        GOnlineClient->Log("%s has joined the chat channel.", Nick);
    }
}

// OnChatPart: another player left the chat of the lobby.
void __stdcall OnChatPart(char *Nick, int LobbyId, int GroupId, char *Reason)
{
    if (GOnlineClient) {
        GOnlineClient->Log("%s has left the chat channel. \"%s\"", Nick, Reason);
    }
}

// OnChatNames: the players of a lobby. Nothing is done with them.
void __stdcall OnChatNames(int LobbyId, int GroupId, char **Names, short Count)
{
    if (GOnlineClient) {
        GOnlineClient->Log("Chat callback: GSChat_ChannelNameList");
    }
}

// OnChatMessage: another player said something.
void __stdcall OnChatMessage(char *Nick, char *Name, int LobbyId, int GroupId, char *Text,
                             int Color, int Size, int unk_28, int unk_2c, char *Font)
{
    if (GOnlineClient) {
        GOnlineClient->Log("[chat] %s(%s) says: %s", Nick, Name, Text);
        GOnlineClient->ReceiveChat(Name, Text);
    }
}

// OnChatAction: another player does something in words.
void __stdcall OnChatAction(char *Nick, char *Name, int LobbyId, int GroupId, char *Text,
                            int Color, int Size, int unk_28, int unk_2c, char *Font)
{
    if (GOnlineClient) {
        GOnlineClient->Log("Chat callback: GSChat_PublicAction");
    }
}

// OnPrivateChatMessage: a message for this player alone.
void __stdcall OnPrivateChatMessage(char *Nick, char *Name, char *Text, int Color, int Size,
                                    int unk_28, int unk_2c, char *Font)
{
    if (GOnlineClient) {
        GOnlineClient->Log("Chat callback: GSChat_PrivateMessage");
    }
}

// OnPrivateChatAction: an action for this player alone.
void __stdcall OnPrivateChatAction(char *Nick, char *Name, char *Text, int Color, int Size,
                                   int unk_28, int unk_2c, char *Font)
{
    if (GOnlineClient) {
        GOnlineClient->Log("Chat callback: GSChat_PrivateAction");
    }
}

// OnChatAway: another player is away.
void __stdcall OnChatAway(char *Nick, char *Text)
{
    if (GOnlineClient) {
        GOnlineClient->Log("Chat callback: GSChat_PlayerAway");
    }
}

// OnChatError: the chat server refused something.
void __stdcall OnChatError(char *Text)
{
    if (GOnlineClient) {
        GOnlineClient->Log("*** CHAT ERROR *** -> %s", Text);
    }
}

// OnChatLine: every line of the chat server, for the log.
void __stdcall OnChatLine(char *Text)
{
    if (GOnlineClient) {
        GOnlineClient->Log("*** CHAT DEBUG *** -> %s", Text);
    }
}

// OnAddressSend: the address service wants a packet sent from the socket of the session.
void __stdcall OnAddressSend(unsigned char Handle, const int *Context, const void *Data, int Size,
                             const UbiMappedAddress *Address)
{
    if (GOnlineClient) {
        GOnlineClient->SendPacket(Handle, Context, Data, Size, Address);
    }
}

// OnAddressAnswer: the address service knows the outside address of the socket.
void __stdcall OnAddressAnswer(unsigned char Handle, int Result, const int *Context,
                               const UbiMappedAddress *Address)
{
    if (GOnlineClient) {
        GOnlineClient->ReceiveAddress(Handle, Result, Context, Address);
    }
}

// OnCdKeyActivation: the CD key server answered to the key.
void __stdcall OnCdKeyActivation(const CdKeyResult &Result, const UbiAddress *From,
                                 const unsigned char *ActivationId, const unsigned char *GlobalId)
{
    if (GOnlineClient) {
        GOnlineClient->ReceiveActivation(Result, From, ActivationId, GlobalId);
    }
}

// OnCdKeyAuthorization: the CD key server allows this player to enter a room.
void __stdcall OnCdKeyAuthorization(const CdKeyResult &Result, const UbiAddress *From,
                                    const unsigned char *AuthorizationId)
{
    if (GOnlineClient) {
        GOnlineClient->ReceiveAuthorization(Result, From, AuthorizationId);
    }
}

// OnCdKeyValidation: the CD key server answered to the question about another player.
void __stdcall OnCdKeyValidation(const CdKeyResult &Result, const UbiAddress *From,
                                 const unsigned char *AuthorizationId, unsigned long Status,
                                 const unsigned char *GlobalId)
{
    if (GOnlineClient) {
        GOnlineClient->ReceiveValidation(Result, From, AuthorizationId, Status, GlobalId);
    }
}

// OnCdKeyStatus: the CD key server asks whether a player is still there.
void __stdcall OnCdKeyStatus(const UbiAddress *From, const unsigned char *AuthorizationId)
{
    if (GOnlineClient) {
        GOnlineClient->ReceiveStatusQuestion(From, AuthorizationId);
    }
}
