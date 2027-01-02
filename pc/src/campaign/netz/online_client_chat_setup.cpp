// online_client_chat_setup.cpp -- names the functions that the chat of the ubi.com library calls
//
// The name is invented.
#include "online_client_callbacks.h"

// COnlineClient::SetChatCallbacks: names a function for everything that the chat reports.
void COnlineClient::SetChatCallbacks()
{
    SetIrcOnWelcome(OnChatWelcome);
    SetIrcOnNowAway(OnChatNowAway);
    SetIrcOnBack(OnChatBack);
    SetIrcOnQuit(OnChatQuit);
    SetIrcOnJoin(OnChatJoin);
    SetIrcOnPart(OnChatPart);
    SetIrcOnNames(OnChatNames);
    SetIrcOnGroupMessage(OnChatMessage);
    SetIrcOnGroupAction(OnChatAction);
    SetIrcOnPrivateMessage(OnPrivateChatMessage);
    SetIrcOnPrivateAction(OnPrivateChatAction);
    SetIrcOnAway(OnChatAway);
    SetIrcOnError(OnChatError);
    SetIrcOnAnyLine(OnChatLine);
}
