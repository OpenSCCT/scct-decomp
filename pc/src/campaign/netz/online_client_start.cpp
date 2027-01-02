// online_client_start.cpp -- the begin and the end of the online client
//
// All names are invented.
#include "online_client_callbacks.h"

// What the library offers for its own start and end.
bool __stdcall OpenClients();
bool __stdcall CloseClients();
void Unk_10ee8380();                                            // closes the chat
CCDKeyProcess *__stdcall UbiStartCdKeyProcess(unsigned short Port);
int __stdcall UbiStopCdKeyProcesses(int bUnused);

// COnlineClient::COnlineClient: clears everything and opens the parts of the library.
COnlineClient::COnlineClient()
{
    unk_23ed[0] = 0;
    UserName[0] = 0;
    UserPassword[0] = 0;
    NewPassword[0] = 0;
    RoomPassword[0] = 0;
    ChatName[0] = 0;
    GOnlineClient = this;
    LoginState = ONLINE_LoggedOut;
    RequestState = REQUEST_None;
    memset(Routers, 0, sizeof(Routers));
    memset(AddressServers, 0, sizeof(AddressServers));
    memset(&NumChatServers, 0, sizeof(NumChatServers));
    memset(CdKeyServers, 0, sizeof(CdKeyServers));
    memset(&CdKeyServer, 0, sizeof(CdKeyServer));
    memset(&CdKey, 0, sizeof(CdKey));
    memset(&Activation, 0, sizeof(Activation));
    memset(&GlobalId, 0, sizeof(GlobalId));
    memset(&Authorization, 0, sizeof(Authorization));
    OwnAddress.Address = 0;
    OwnAddress.Port = 0;
    GuestAddress = 0;
    bAddressSent = false;
    memset(&WaitServer, 0, sizeof(WaitServer));
    memset(UbiNews, 0, sizeof(UbiNews));
    memset(GameNews, 0, sizeof(GameNews));
    NumRouters = 0;
    NumAddressServers = 0;
    NumChatServers = 0;
    NumCdKeyServers = 0;
    CdKeyTimeout = 3;
    bHasCdKey = false;
    bHasActivation = false;
    bHasAuthorization = false;
    bNewActivation = false;
    bFriendsOpen = false;
    bLobbyOpen = false;
    bError = false;
    bCancelled = false;
    unk_1a = false;
    bListingRooms = false;
    NumFreeRooms = 0;
    PendingAction = PENDING_None;
    bHosting = false;
    bRouterOpen = false;
    LobbyProc = 0;
    LobbyContext = 0;
    RoomProc = 0;
    RoomContext = 0;
    RemovedProc = 0;
    RemovedContext = 0;
    JoinedProc = 0;
    JoinedContext = 0;
    LeftProc = 0;
    LeftContext = 0;
    ChatProc = 0;
    ChatContext = 0;
    FriendProc = 0;
    FriendContext = 0;
    IgnoredProc = 0;
    IgnoredContext = 0;
    PageProc = 0;
    PageContext = 0;
    FirstPageProc = 0;
    SecondPageProc = 0;
    ThirdPageProc = 0;
    FourthPageProc = 0;
    FirstPageContext = 0;
    SecondPageContext = 0;
    ThirdPageContext = 0;
    FourthPageContext = 0;
    NewsProc = 0;
    NewsContext = 0;
    InvitationProc = 0;
    InvitationContext = 0;
    bServerBrowser = false;
    CdKeyProc = 0;
    CdKeyContext = 0;
    Lobbies.clear();
    Rooms.clear();
    IgnoredNames.clear();
    CheckedPlayers.clear();
    memset(&Room, 0, sizeof(Room));
    memset(&Lobby, 0, sizeof(Lobby));
    memset(&NewRoom, 0, sizeof(NewRoom));
    memset(&Join, 0, sizeof(Join));
    strncpy(ServiceHost, "gsconnect.ubisoft.com", 0xfe);
    ServiceHost[0xfe] = 0;
    strncpy(CdKey.Game, "SPLINTERCELL3PC", 0x20);
    ChatState = CHAT_Off;
    AddressState = ADDRESS_Off;

    OpenClients();
    OpenIrc("");
    SetChatCallbacks();
    CdKeyProcess = UbiStartCdKeyProcess(UBI_PORT_CD_KEY);
    if (!CdKeyProcess) {
        for (INT i = 1; i < 10; i++) {
            CdKeyProcess = UbiStartCdKeyProcess((_WORD)(UBI_PORT_CD_KEY + i));
            if (CdKeyProcess) {
                break;
            }
        }
    }
    SetCdKeyCallbacks();
}

// COnlineClient::~COnlineClient: leaves the service and closes the parts of the library.
COnlineClient::~COnlineClient()
{
    Disconnect();
    CloseClients();
    Unk_10ee8380();
    UbiStopCdKeyProcesses(0);
    StopAddressService();
}
