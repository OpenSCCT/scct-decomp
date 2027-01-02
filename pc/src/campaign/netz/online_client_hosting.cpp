// online_client_hosting.cpp -- what the player of the online client does as the host of a room
//
// All names are invented.
#include "online_client.h"

// Unk_10962020: gives the address and the port of the session. guess: from its use in SetHosting
void Unk_10962020(char *Address, _WORD *Port);

// COnlineClient::SetHosting: makes this player the host and tells the service where the match is.
void COnlineClient::SetHosting(bool bHost)
{
    char Host[0x81];
    char Broadcast[0x81];
    char Local[0x81];

    if (!bHost) {
        return;
    }

    bHosting = true;
    if (OwnAddress.Address) {
        in_addr Own;
        Own.s_addr = htonl(OwnAddress.Address);
        strncpy(Room.Match.HostAddress, inet_ntoa(Own), 0x80);
        Room.Match.HostAddress[0x81] = 0;
    } else if (GetLocalAddress(Host, Broadcast, 1, 0) || GetLocalAddress(Host, Broadcast, 2, 0)) {
        OwnAddress.Address = ntohl(inet_addr(Host));
        strncpy(Room.Match.HostAddress, Host, 0x80);
        Room.Match.HostAddress[0x81] = 0;
    }

    Unk_10962020(Room.Match.HostAddress, &OwnAddress.Port);
    appStrncpy(Room.Match.Settings.HostAddress, appFromAnsi(Room.Match.HostAddress), 0x200);
    Room.Match.Settings.HostPort = OwnAddress.Port;
    bServerBrowser = AseStart(UBI_PORT_SERVER_BROWSER, 1, 0) != 0;

    GetLocalAddressText(Local);
    strncpy(Room.Address, Room.Match.HostAddress, 0x80);
    strncpy(Room.LocalAddress, Local, 0x80);
    strncpy(Room.Creator, UserName, 0xf);
    strncpy(Room.Guest, "", 0xf);
    SendUpdateGameInfo(Room.RoomId, Room.ServerId, (const char *)&Room.Match, sizeof(Room.Match),
                       UBI_PORT_HOST, Room.Match.HostAddress);
    SendUpdateGroupSettings(Room.RoomId, Room.ServerId, -1, -1, -1, -1, -1, 0, &Room.Match,
                            sizeof(Room.Match), 0, -1);
}

// COnlineClient::GetVersion: the version of the game as the rooms state it.
void COnlineClient::GetVersion(char *Version)
{
    strncpy(Version, appToAnsi(GOnlineVersionText), 0x20);
}

// COnlineClient::KickPlayer: sends a player out of the room.
bool COnlineClient::KickPlayer(const TCHAR *Name)
{
    if (bHosting && Room.RoomId) {
        char Reason[0x80];
        char Player[0x10];
        strncpy(Reason,
                appToAnsi(Localize(L"COMMON", L"SessionKickMsg", L"Localization\\PreGameMenus",
                                   0, 0, 1)),
                0x7f);
        strncpy(Player, appToAnsi(Name), 0xf);
        return SendKickPlayer(Room.RoomId, Room.ServerId, Player, Reason);
    }
    return false;
}

// COnlineClient::BanPlayer: sends a player out of the room for good.
bool COnlineClient::BanPlayer(const TCHAR *Name)
{
    if (bHosting && Room.RoomId) {
        char Reason[0x80];
        char Player[0x10];
        strncpy(Reason,
                appToAnsi(Localize(L"COMMON", L"SessionKickMsg", L"Localization\\PreGameMenus",
                                   0, 0, 1)),
                0x7f);
        strncpy(Player, appToAnsi(Name), 0xf);
        return SendBanPlayer(Room.RoomId, Room.ServerId, Player, Reason);
    }
    return false;
}

// COnlineClient::PublishSettings: tells the service what the host changed in the menus.
void COnlineClient::PublishSettings(const FMatchSettings *Settings)
{
    if (Room.RoomId) {
        if (appStricmp(appFromAnsi(RoomPassword), Settings->Password) != 0) {
            strncpy(RoomPassword, appToAnsi(Settings->Password), 0x10);
            RoomPassword[0x10] = 0;
        }
        Room.Match.bPassword = strlen(RoomPassword) > 0;
        Room.Match.Settings = *Settings;
        SendUpdateGroupSettings(Room.RoomId, Room.ServerId, -1, -1, -1, -1, -1, RoomPassword,
                                &Room.Match, sizeof(Room.Match), 0, -1);
    }
}
