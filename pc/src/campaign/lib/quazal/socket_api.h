// socket_api.h -- the functions of Windows Sockets that the Quazal Net-Z library calls
#ifndef CAMPAIGN_QUAZAL_SOCKET_API_H
#define CAMPAIGN_QUAZAL_SOCKET_API_H

typedef unsigned int SOCKET;
typedef void *WSAEVENT;

struct sockaddr;

struct WSABUF {
    unsigned long len;
    char *buf;
};

struct WSAOVERLAPPED {
    unsigned long Internal;
    unsigned long InternalHigh;
    unsigned long Offset;
    unsigned long OffsetHigh;
    WSAEVENT hEvent;
};

struct WSADATA {
    unsigned short wVersion;
    unsigned short wHighVersion;
    char szDescription[257];
    char szSystemStatus[129];
    unsigned short iMaxSockets;
    unsigned short iMaxUdpDg;
    char *lpVendorInfo;
};

enum {
    AF_INET = 2,
    SOCK_DGRAM = 2,
    IPPROTO_UDP = 17,
    WSA_FLAG_OVERLAPPED = 1,
    SOL_SOCKET = 0xffff,
    SO_REUSEADDR = 4,
    SO_BROADCAST = 0x20,
    WSA_IO_PENDING = 997,
    WSA_WAIT_IO_COMPLETION = 0xc0,
    WSA_WAIT_TIMEOUT = 0x102
};
#define FIONBIO 0x8004667e
#define INVALID_SOCKET 0xffffffff
#define SOCKET_ERROR (-1)
#define WSA_WAIT_FAILED 0xffffffff

extern "C" {
__declspec(dllimport) int __stdcall bind(SOCKET socket, const sockaddr *name, int length);
__declspec(dllimport) int __stdcall closesocket(SOCKET socket);
__declspec(dllimport) int __stdcall getsockname(SOCKET socket, sockaddr *name, int *length);
__declspec(dllimport) int __stdcall ioctlsocket(SOCKET socket, long command, unsigned long *argument);
__declspec(dllimport) int __stdcall setsockopt(SOCKET socket, int level, int name, const char *value, int length);
__declspec(dllimport) int __stdcall WSAGetLastError();
__declspec(dllimport) int __stdcall WSAStartup(unsigned short version, WSADATA *data);
__declspec(dllimport) int __stdcall WSACleanup();
__declspec(dllimport) WSAEVENT __stdcall WSACreateEvent();
__declspec(dllimport) int __stdcall WSACloseEvent(WSAEVENT event);
__declspec(dllimport) int __stdcall WSAResetEvent(WSAEVENT event);
__declspec(dllimport) unsigned long __stdcall WSAWaitForMultipleEvents(unsigned long count, const WSAEVENT *events,
    int waitAll, unsigned long milliseconds, int alertable);
__declspec(dllimport) SOCKET __stdcall WSASocketW(int family, int type, int protocol, void *information,
    unsigned int group, unsigned long flags);
__declspec(dllimport) int __stdcall WSASendTo(SOCKET socket, WSABUF *buffers, unsigned long count, unsigned long *sent,
    unsigned long flags, const sockaddr *to, int toLength, WSAOVERLAPPED *overlapped, void *routine);
__declspec(dllimport) int __stdcall WSARecvFrom(SOCKET socket, WSABUF *buffers, unsigned long count,
    unsigned long *received, unsigned long *flags, sockaddr *from, int *fromLength, WSAOVERLAPPED *overlapped,
    void *routine);
__declspec(dllimport) int __stdcall WSAGetOverlappedResult(SOCKET socket, WSAOVERLAPPED *overlapped,
    unsigned long *transferred, int wait, unsigned long *flags);
}

#endif // CAMPAIGN_QUAZAL_SOCKET_API_H
