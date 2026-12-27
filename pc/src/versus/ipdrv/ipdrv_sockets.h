// ipdrv_sockets.h -- Windows sockets and the helpers of the IpDrv package
//
// Shared by the versus_ipdrv_*.cpp files. The socket functions are declared as the retail calls
// show them: some go through the import table, the others through the linker's import thunks.
#ifndef VERSUS_IPDRV_IPDRV_SOCKETS_H
#define VERSUS_IPDRV_IPDRV_SOCKETS_H

#include "../script/core_natives.h"
#include "../core/windows_sockets.h"

typedef unsigned int   SOCKET;
typedef unsigned short USHORT;
typedef unsigned long  ULONG;

enum { INVALID_SOCKET = -1, SOCKET_ERROR = -1 };
enum { AF_INET = 2, SOCK_STREAM = 1, SOCK_DGRAM = 2, IPPROTO_TCP = 6, IPPROTO_UDP = 17 };
enum { SOL_SOCKET = 0xffff, SO_REUSEADDR = 4, SO_SNDBUF = 0x1001, SO_RCVBUF = 0x1002 };
enum { FIONBIO = 0x8004667e, WSAEWOULDBLOCK = 10035 };

extern "C" {
int __stdcall WSAStartup(_WORD Version, WSADATA *Data);
SOCKET __stdcall socket(int Family, int Type, int Protocol);
int __stdcall closesocket(SOCKET Socket);
int __stdcall bind(SOCKET Socket, const sockaddr *Addr, int AddrLen);
int __stdcall listen(SOCKET Socket, int Backlog);
SOCKET __stdcall accept(SOCKET Socket, sockaddr *Addr, int *AddrLen);
int __stdcall shutdown(SOCKET Socket, int How);
int __stdcall select(int Count, fd_set *Read, fd_set *Write, fd_set *Except,
                     const timeval *Timeout);
int __stdcall ioctlsocket(SOCKET Socket, long Command, ULONG *Arg);
int __stdcall setsockopt(SOCKET Socket, int Level, int Name, const char *Value, int Length);
int __stdcall getsockopt(SOCKET Socket, int Level, int Name, char *Value, int *Length);
int __stdcall getsockname(SOCKET Socket, sockaddr *Addr, int *AddrLen);
int __stdcall gethostname(char *Name, int Length);
int __stdcall recvfrom(SOCKET Socket, char *Buffer, int Length, int Flags, sockaddr *From,
                       int *FromLen);
USHORT __stdcall htons(USHORT Value);
USHORT __stdcall ntohs(USHORT Value);
ULONG __stdcall inet_addr(const char *Text);
__declspec(dllimport) ULONG __stdcall htonl(ULONG Value);
__declspec(dllimport) int __stdcall connect(SOCKET Socket, const sockaddr *Addr, int AddrLen);
__declspec(dllimport) int __stdcall recv(SOCKET Socket, char *Buffer, int Length, int Flags);
__declspec(dllimport) int __stdcall send(SOCKET Socket, const char *Buffer, int Length,
                                         int Flags);
__declspec(dllimport) hostent *__stdcall gethostbyname(const char *Name);
__declspec(dllimport) int __stdcall WSAGetLastError();
}

extern UBOOL GInitialized;                      // Windows sockets are ready; name invented

// Helpers of the package. Their names are invented.
const TCHAR *SocketErrorText(INT Code = -1);
UBOOL InitSockets(FString &Error);
UBOOL SetNonBlocking(SOCKET Socket);
INT BindNextPort(SOCKET Socket, sockaddr_in *Addr, INT PortCount, INT PortStep);
INT GetLocalHostAddress(FOutputDevice &Out, in_addr &HostAddr);
in_addr GetLocalBindAddress(FOutputDevice &Out);
FString AddressText(in_addr Addr, INT Port = 0);

// A host name being resolved by a thread of its own; 0x308 bytes.
class FResolveInfo {
public:
    in_addr Addr;
    INT bWorking;
    char HostName[256];
    TCHAR Error[256];

    FResolveInfo(const TCHAR *InHostName);
    UBOOL Resolved() const { return bWorking == 0; }
    const TCHAR *GetError() const { return *Error ? Error : 0; }
};

#endif // VERSUS_IPDRV_SOCKETS_H
