// online_client_download.cpp -- the ubi.com client asks a web page for its servers
//
// All names are invented, except those of the Windows calls.
#include "online_client.h"

typedef void *WSAEVENT;

struct WSANETWORKEVENTS {
    long lNetworkEvents;
    int iErrorCode[10];
};

enum { WSA_WAIT_TIMEOUT = 0x102, FD_READ = 1, FD_CONNECT = 0x10, FD_CLOSE = 0x20 };
enum { HTTP_PORT = 80, ANSWER_MILLISECONDS = 10000 };

// VIEW: the events of Windows Sockets, to be joined with ubi/socket.h
extern "C" {
__declspec(dllimport) WSAEVENT __stdcall WSACreateEvent();
__declspec(dllimport) int __stdcall WSACloseEvent(WSAEVENT Event);
__declspec(dllimport) int __stdcall WSAEventSelect(SOCKET Socket, WSAEVENT Event, long Events);
__declspec(dllimport) int __stdcall WSAEnumNetworkEvents(SOCKET Socket, WSAEVENT Event,
                                                         WSANETWORKEVENTS *Events);
__declspec(dllimport) DWORD __stdcall WSAWaitForMultipleEvents(DWORD Count, const WSAEVENT *Events,
                                                               int bAll, DWORD Milliseconds,
                                                               int bAlertable);
int __cdecl _snprintf(char *Dest, unsigned int Count, const char *Format, ...);
}

// The two forms of the question: to the service itself and by way of a proxy.
extern const char *GOnlineServersRequest;                       // 0x110dc78c
extern const char *GOnlineServersProxyRequest;                  // 0x110dc790

// COnlineClient::DownloadServers: takes the servers from the answer of the page.
bool COnlineClient::DownloadServers()
{
    char Answer[0x800];
    memset(Answer, 0, sizeof(Answer));

    hostent *Host;
    if (!bProxy) {
        Host = gethostbyname(ServiceHost);
    } else {
        Host = gethostbyname(ProxyHost);
    }
    if (!Host) {
        return false;
    }

    sockaddr_in Address;
    Address.sin_family = AF_INET;
    Address.sin_addr.s_addr = *(DWORD *)Host->h_addr_list[0];
    if (!bProxy) {
        Address.sin_port = htons(HTTP_PORT);
    } else {
        Address.sin_port = htons(ProxyPort);
    }
    SOCKET Socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (Socket == INVALID_SOCKET) {
        return false;
    }
    WSAEVENT Event = WSACreateEvent();
    if (Event == 0) {
        closesocket(Socket);
        return false;
    }
    if (WSAEventSelect(Socket, Event, FD_CONNECT | FD_CLOSE | FD_READ) == SOCKET_ERROR) {
        closesocket(Socket);
        WSACloseEvent(Event);
        return false;
    }
    if (connect(Socket, (const sockaddr *)&Address, sizeof(Address)) == SOCKET_ERROR
        && WSAGetLastError() != WSAEWOULDBLOCK) {
        closesocket(Socket);
        WSACloseEvent(Event);
        return false;
    }

    char Request[0x100];
    if (!bProxy) {
        _snprintf(Request, 0xff, GOnlineServersRequest, GOnlineGameName, "", ServiceHost);
    } else {
        _snprintf(Request, 0xff, GOnlineServersProxyRequest, ServiceHost, GOnlineGameName, "");
    }
    Request[0xff] = 0;

    WSANETWORKEVENTS Events;
    while (WSAWaitForMultipleEvents(1, &Event, 0, ANSWER_MILLISECONDS, 0) != WSA_WAIT_TIMEOUT) {
        if (WSAEnumNetworkEvents(Socket, Event, &Events) == SOCKET_ERROR) {
            break;
        }
        if (Events.lNetworkEvents & FD_CONNECT) {
            if (send(Socket, Request, strlen(Request), 0) == SOCKET_ERROR) {
                break;
            }
        }
        if (Events.lNetworkEvents & FD_READ) {
            if (recv(Socket, Answer, sizeof(Answer), 0) == SOCKET_ERROR) {
                break;
            }
        }
        if (Events.lNetworkEvents & FD_CLOSE) {
            break;
        }
    }
    closesocket(Socket);
    WSACloseEvent(Event);

    if (ReadServers(Answer)) {
        LoginState = 5;
        return true;
    }
    return false;
}
