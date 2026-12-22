// versus_ubi_client_servers.cpp -- the ubi.com client asks the start page for its servers
//
// Class, method and member names are ours.
#include "versus_build.h"
#include "versus_ubi_client.h"
#include "versus_ubi_array_inlines.h"

#define UBI_START_PAGE "http://gsconnect.ubisoft.com/gsinit.php?dp=%s&user=%s"
#define UBI_START_PAGE_GAME "SPLINTERCELL3PCADVERS"
#define HTTP_PORT 80
#define ANSWER_TIMEOUT 10000               // milliseconds

typedef unsigned int SOCKET;
typedef void *WSAEVENT;

struct sockaddr;
struct sockaddr_in {
    short sin_family;
    _WORD sin_port;
    DWORD sin_addr;
    char sin_zero[8];
};

struct hostent {
    char *h_name;
    char **h_aliases;
    short h_addrtype;
    short h_length;
    char **h_addr_list;
};

struct WSANETWORKEVENTS {
    long lNetworkEvents;
    int iErrorCode[10];
};

enum { INVALID_SOCKET = -1, SOCKET_ERROR = -1, WSAEWOULDBLOCK = 10035, WSA_WAIT_TIMEOUT = 0x102 };
enum { AF_INET = 2, SOCK_STREAM = 1, IPPROTO_TCP = 6 };
enum { FD_READ = 1, FD_CONNECT = 0x10, FD_CLOSE = 0x20 };

extern "C" {
SOCKET __stdcall socket(int Family, int Type, int Protocol);
int __stdcall closesocket(SOCKET Socket);
_WORD __stdcall htons(_WORD Value);
__declspec(dllimport) int __stdcall connect(SOCKET Socket, const sockaddr *Addr, int AddrLen);
__declspec(dllimport) int __stdcall recv(SOCKET Socket, char *Buffer, int Length, int Flags);
__declspec(dllimport) int __stdcall send(SOCKET Socket, const char *Buffer, int Length,
                                         int Flags);
__declspec(dllimport) hostent *__stdcall gethostbyname(const char *Name);
__declspec(dllimport) int __stdcall WSAGetLastError();
__declspec(dllimport) WSAEVENT __stdcall WSACreateEvent();
__declspec(dllimport) int __stdcall WSACloseEvent(WSAEVENT Event);
__declspec(dllimport) int __stdcall WSAEventSelect(SOCKET Socket, WSAEVENT Event, long Events);
__declspec(dllimport) int __stdcall WSAEnumNetworkEvents(SOCKET Socket, WSAEVENT Event,
                                                         WSANETWORKEVENTS *Events);
__declspec(dllimport) DWORD __stdcall WSAWaitForMultipleEvents(DWORD Count,
    const WSAEVENT *Events, int bAll, DWORD Milliseconds, int bAlertable);
__declspec(dllimport) int __cdecl _snprintf(char *Dest, unsigned int Count, const char *Format,
                                            ...);
}

ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Dest);

// Where a web address points.
struct FWebAddress {
    ANSICHAR Host[0x400];
    ANSICHAR Path[0x400];
    _WORD Port;
};

// FUbiClient::DownloadServers: asks the start page which servers this user should use.
INT FUbiClient::DownloadServers(const TCHAR *UserName, ANSICHAR *Answer, INT Size)
{
    ANSICHAR Url[0x401];
    FWebAddress Address;
    strncpy(Url, UBI_START_PAGE, 0x400);
    if (!Stats.ParseAddress(Url, &Address))
        return -1;
    unk_1578 = time(0);
    hostent *Host = gethostbyname(Address.Host);
    if (!Host) {
        unk_1578 = 0;
        return -1;
    }
    sockaddr_in Addr;
    Addr.sin_family = AF_INET;
    Addr.sin_addr = *(DWORD *)Host->h_addr_list[0];
    Addr.sin_port = htons(HTTP_PORT);
    SOCKET Socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (Socket == INVALID_SOCKET) {
        unk_1578 = 0;
        return -1;
    }
    WSAEVENT Event = WSACreateEvent();
    if (Event == 0) {
        closesocket(Socket);
        unk_1578 = 0;
        return -1;
    }
    if (WSAEventSelect(Socket, Event, FD_CONNECT | FD_CLOSE | FD_READ) == SOCKET_ERROR) {
        closesocket(Socket);
        WSACloseEvent(Event);
        unk_1578 = 0;
        return -1;
    }
    if (connect(Socket, (const sockaddr *)&Addr, sizeof(Addr)) == SOCKET_ERROR &&
        WSAGetLastError() != WSAEWOULDBLOCK) {
        closesocket(Socket);
        WSACloseEvent(Event);
        unk_1578 = 0;
        return -1;
    }
    ANSICHAR Path[0x100];
    ANSICHAR Request[0x100];
    _snprintf(Path, 0xff, Address.Path, UBI_START_PAGE_GAME, UserName);
    _snprintf(Request, 0xff, appToAnsi(L"GET %s HTTP/1.1\r\nHOST: %s\r\n\r\n", 0), Path,
              Address.Host);
    WSANETWORKEVENTS Events;
    do {
        if (WSAWaitForMultipleEvents(1, &Event, 0, ANSWER_TIMEOUT, 0) == WSA_WAIT_TIMEOUT)
            break;
        if (WSAEnumNetworkEvents(Socket, Event, &Events) == SOCKET_ERROR)
            break;
        if (Events.lNetworkEvents & FD_CONNECT) {
            if (send(Socket, Request, strlen(Request), 0) == SOCKET_ERROR)
                break;
        }
        if (Events.lNetworkEvents & FD_READ) {
            if (recv(Socket, Answer, Size, 0) == SOCKET_ERROR)
                break;
        }
    } while (!(Events.lNetworkEvents & FD_CLOSE));
    closesocket(Socket);
    WSACloseEvent(Event);
    unk_1578 = 0;
    return 0;
}

// FUbiClient::LoadServers: asks the start page unless the servers are known.
BYTE FUbiClient::LoadServers(const TCHAR *UserName)
{
    Players.Reset();
    if (!Routers.Num() || !NATServers.Num()) {
        ANSICHAR Answer[0x800];
        memset(Answer, 0, sizeof(Answer));
        if (DownloadServers(UserName, Answer, sizeof(Answer)) == -1)
            return 0;
        ReadServers(Answer);
        if (!Routers.Num() || !NATServers.Num()) {
            Routers.Empty(10);
            NATServers.Empty(10);
            return 0;
        }
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_LoadServers(FUbiClient *Client, const TCHAR **UserNames, BYTE *Results)
{
    Results[0] = Client[0].LoadServers(UserNames[0]);
    Results[1] = Client[1].LoadServers(UserNames[1]);
}
FMalloc **Driver_MallocAddress()
{
    return &GMalloc;
}
