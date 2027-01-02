// online_client_session.cpp -- how the online client enters and leaves the ubi.com service
//
// All names are invented.
#include "online_client.h"
#include "../object/object.h"

// Unk_10962720: ends the session of the two players. guess: from its place in Disconnect
void Unk_10962720();

// The code of an error that has no answer of the service behind it.
enum { ERROR_NoLoginThread = 0x520a };

// COnlineClient::Connect: starts the login.
bool COnlineClient::Connect()
{
    bool bFree = LoginState == ONLINE_LoggedOut && PendingAction == PENDING_None && !bCancelled;
    if (!bFree) {
        return false;
    }

    LoginState = ONLINE_ToRouter;
    bool bStarted = StartLoginThread();
    if (!bStarted) {
        LoginState = ONLINE_LoggedOut;
        SetError(ERRORFROM_Login, ERROR_NoLoginThread, 1);
    }
    return bStarted;
}

// COnlineClient::ReadServers: takes the addresses of the servers from the text that the service sent.
bool COnlineClient::ReadServers(const char *Configuration)
{
    char Address[0x81];
    _WORD Port;

    OpenConfiguration(&Configuration);
    NumRouters = 0;
    NumChatServers = 0;
    NumAddressServers = 0;
    NumCdKeyServers = 0;
    for (INT i = 0; i < 4; i++) {
        if (ReadServerAddress(0, i, Address, &Port)) {
            strncpy(Routers[NumRouters].Name, Address, 0x80);
            Routers[NumRouters].Port = Port;
            NumRouters++;
        }
        if (ReadServerAddress(3, i, Address, &Port)) {
            strncpy(AddressServers[NumAddressServers].Name, Address, 0x80);
            AddressServers[NumAddressServers].Port = Port;
            NumAddressServers++;
        }
        if (ReadServerAddress(4, i, Address, &Port)) {
            strncpy(ChatServers[NumChatServers].Name, Address, 0x80);
            ChatServers[NumChatServers].Port = Port;
            NumChatServers++;
        }
        if (ReadServerAddress(1, i, Address, &Port)) {
            strncpy(CdKeyServers[NumCdKeyServers].Name, Address, 0x80);
            CdKeyServers[NumCdKeyServers].Port = Port;
            NumCdKeyServers++;
            strncpy(CdKeyServer.Host, Address, 0x80);
            CdKeyServer.Port = Port;
        }
    }
    CloseConfiguration();
    if (NumRouters && NumCdKeyServers && NumAddressServers) {
        return true;
    }
    return false;
}

// COnlineClient::Disconnect: leaves every part of the service.
bool COnlineClient::Disconnect()
{
    appMemset(&Room, 0, sizeof(Room));
    NumRouters = 0;
    NumChatServers = 0;
    NumAddressServers = 0;
    NumCdKeyServers = 0;
    if (bFriendsOpen) {
        SendDisconnectFriends();
    }
    if (bLobbyOpen) {
        CloseLobby();
    }
    CloseRouter();

    if (ChatState == CHAT_Connecting) {
        StopChatThread();
    }
    ChatState = CHAT_Off;
    QuitIrc("I QUIT");
    for (INT i = 0; i < 5; i++) {
        UpdateIrc();
        appSleep(0.1f);
    }
    DisconnectIrc();

    Unk_10962720();
    if (AddressState == ADDRESS_Connecting) {
        StopAddressThread();
    }
    StopAddressService();
    AddressState = ADDRESS_Off;
    OwnAddress.Address = 0;
    GuestAddress = 0;
    bAddressSent = false;
    ForgetCheckedPlayers();
    bFriendsOpen = false;
    bLobbyOpen = false;
    LoginState = ONLINE_LoggedOut;
    return true;
}

// COnlineClient::AskNews: asks for the news of the day in the language of the game.
bool COnlineClient::AskNews()
{
    char Language[3];

    if (!bRouterOpen) {
        return false;
    }

    Language[2] = 0;
    if (appStricmp(L"int", UObject::GetLanguage()) == 0) {
        strcpy(Language, "en");
    } else if (appStricmp(L"deu", UObject::GetLanguage()) == 0) {
        strcpy(Language, "de");
    } else if (appStricmp(L"fra", UObject::GetLanguage()) == 0) {
        strcpy(Language, "fr");
    } else if (appStricmp(L"esp", UObject::GetLanguage()) == 0) {
        strcpy(Language, "es");
    } else if (appStricmp(L"ita", UObject::GetLanguage()) == 0) {
        strcpy(Language, "it");
    } else {
        strcpy(Language, "en");
    }

    EnterCriticalSection(&GOnlineLock);
    bool bSent = SendMessageOfTheDay(Language);
    LeaveCriticalSection(&GOnlineLock);
    return bSent;
}
