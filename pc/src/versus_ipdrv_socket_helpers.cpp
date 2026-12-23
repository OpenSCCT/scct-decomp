// versus_ipdrv_socket_helpers.cpp -- socket helpers of the IpDrv package
//
// The helper names are invented from what each does; retail keeps no name for them.
#include "versus_ipdrv_sockets.h"
#include "versus_core_globals.h"

UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline TCHAR *appStrchr(const TCHAR *Text, INT Find) { return wcschr(Text, (TCHAR)Find); }

UBOOL GInitialized;
UBOOL GSocketsStarted;            // name invented
UBOOL GHostAddressSeen;           // name invented

// BindNextPort: binds the socket, stepping through ports until one is free. 0 when none was.
INT BindNextPort(SOCKET Socket, sockaddr_in *Addr, INT PortCount, INT PortStep)
{
    for (INT i = 0; i < PortCount; i++) {
        if (!bind(Socket, (sockaddr *)Addr, sizeof(sockaddr_in))) {
            if (ntohs(Addr->sin_port) != 0) {
                return ntohs(Addr->sin_port);
            } else {
                // The system chose the port: ask which.
                sockaddr_in Bound;
                INT Size = sizeof(Bound);
                getsockname(Socket, (sockaddr *)&Bound, &Size);
                Addr->sin_port = Bound.sin_port;
                return ntohs(Addr->sin_port);
            }
        }
        if (Addr->sin_port == 0)
            break;
        Addr->sin_port = htons(ntohs(Addr->sin_port) + PortStep);
    }
    return 0;
}

inline void SetAddressBytes(in_addr &Addr, BYTE A, BYTE B, BYTE C, BYTE D)
{
    Addr.S_un.S_un_b.s_b1 = A;
    Addr.S_un.S_un_b.s_b2 = B;
    Addr.S_un.S_un_b.s_b3 = C;
    Addr.S_un.S_un_b.s_b4 = D;
}

// GetLocalHostAddress: this machine's address. Returns whether a socket may bind to any address.
INT GetLocalHostAddress(FOutputDevice &Out, in_addr &HostAddr)
{
    INT bCanBindAll = 0;
    HostAddr.S_un.S_addr = 0;
    TCHAR Home[256] = L"";
    TCHAR HostName[256] = L"";
    ANSICHAR AnsiHostName[256] = "";
    if (gethostname(AnsiHostName, 256))
        Out.Logf(L"%s: gethostname failed (%s)", L"WinSock", SocketErrorText());
    appStrcpy(HostName, appFromAnsi(AnsiHostName));
    if (Parse(GCmdLine, L"MULTIHOME=", Home, 256)) {
        TCHAR *A, *B, *C, *D;
        A = Home;
        if ((B = appStrchr(A, '.')) != 0 && (C = appStrchr(B + 1, '.')) != 0
                && (D = appStrchr(C + 1, '.')) != 0) {
            SetAddressBytes(HostAddr, appAtoi(A), appAtoi(B + 1), appAtoi(C + 1), appAtoi(D + 1));
        } else {
            Out.Logf(L"Invalid multihome IP address %s", Home);
        }
    } else {
        hostent *Host = gethostbyname(appToAnsi(HostName));
        if (!Host) {
            Out.Logf(L"gethostbyname failed (%s)", SocketErrorText());
        } else if (Host->h_addrtype != AF_INET) {
            Out.Logf(L"gethostbyname: non-Internet address (%s)", SocketErrorText());
        } else {
            HostAddr = *(in_addr *)(*Host->h_addr_list);
            if (!ParseParam(GCmdLine, L"PRIMARYNET"))
                bCanBindAll = 1;
            if (!GHostAddressSeen)
                GHostAddressSeen = 1;
        }
    }
    return bCanBindAll;
}

// GetLocalBindAddress: the address to bind to; any address unless one was asked for.
in_addr GetLocalBindAddress(FOutputDevice &Out)
{
    in_addr BindAddr;
    if (GetLocalHostAddress(Out, BindAddr))
        BindAddr.S_un.S_addr = 0;
    return BindAddr;
}

// InitSockets: starts Windows sockets once.
UBOOL InitSockets(FString &Error)
{
    if (!GSocketsStarted) {
        GSocketsStarted = 1;
        WSADATA Data;
        INT Code = WSAStartup(0x0101, &Data);
        if (Code == 0) {
            GInitialized = 1;
        } else {
            TCHAR Text[256];
            appSprintf(Text, L"WSAStartup failed (%s)", SocketErrorText(Code));
            Error = FString::Printf(L"%s", Text);
        }
    }
    return GInitialized;
}

// SetNonBlocking
UBOOL SetNonBlocking(SOCKET Socket)
{
    ULONG NoBlock = 1;
    return ioctlsocket(Socket, FIONBIO, &NoBlock) == 0;
}

// AddressText: "a.b.c.d", with ":port" when the port is not zero.
FString AddressText(in_addr Addr, INT Port)
{
    FString Text = FString::Printf(L"%i.%i.%i.%i", Addr.S_un.S_un_b.s_b1,
                                   Addr.S_un.S_un_b.s_b2, Addr.S_un.S_un_b.s_b3,
                                   Addr.S_un.S_un_b.s_b4);
    if (Port)
        Text += *FString::Printf(L":%i", Port);
    return Text;
}

// SocketErrorText: the name of a Windows sockets error, by default of the last one.
const TCHAR *SocketErrorText(INT Code)
{
    if (Code == -1)
        Code = WSAGetLastError();
    switch (Code) {
    case 10004: return L"WSAEINTR";
    case 10009: return L"WSAEBADF";
    case 10013: return L"WSAEACCES";
    case 10014: return L"WSAEFAULT";
    case 10022: return L"WSAEINVAL";
    case 10024: return L"WSAEMFILE";
    case 10035: return L"WSAEWOULDBLOCK";
    case 10036: return L"WSAEINPROGRESS";
    case 10037: return L"WSAEALREADY";
    case 10038: return L"WSAENOTSOCK";
    case 10039: return L"WSAEDESTADDRREQ";
    case 10040: return L"WSAEMSGSIZE";
    case 10041: return L"WSAEPROTOTYPE";
    case 10042: return L"WSAENOPROTOOPT";
    case 10043: return L"WSAEPROTONOSUPPORT";
    case 10044: return L"WSAESOCKTNOSUPPORT";
    case 10045: return L"WSAEOPNOTSUPP";
    case 10046: return L"WSAEPFNOSUPPORT";
    case 10047: return L"WSAEAFNOSUPPORT";
    case 10048: return L"WSAEADDRINUSE";
    case 10049: return L"WSAEADDRNOTAVAIL";
    case 10050: return L"WSAENETDOWN";
    case 10051: return L"WSAENETUNREACH";
    case 10052: return L"WSAENETRESET";
    case 10053: return L"WSAECONNABORTED";
    case 10054: return L"WSAECONNRESET";
    case 10055: return L"WSAENOBUFS";
    case 10056: return L"WSAEISCONN";
    case 10057: return L"WSAENOTCONN";
    case 10058: return L"WSAESHUTDOWN";
    case 10059: return L"WSAETOOMANYREFS";
    case 10060: return L"WSAETIMEDOUT";
    case 10061: return L"WSAECONNREFUSED";
    case 10062: return L"WSAELOOP";
    case 10063: return L"WSAENAMETOOLONG";
    case 10064: return L"WSAEHOSTDOWN";
    case 10065: return L"WSAEHOSTUNREACH";
    case 10066: return L"WSAENOTEMPTY";
    case 10067: return L"WSAEPROCLIM";
    case 10068: return L"WSAEUSERS";
    case 10069: return L"WSAEDQUOT";
    case 10070: return L"WSAESTALE";
    case 10071: return L"WSAEREMOTE";
    case 10101: return L"WSAEDISCON";
    case 10091: return L"WSASYSNOTREADY";
    case 10092: return L"WSAVERNOTSUPPORTED";
    case 10093: return L"WSANOTINITIALISED";
    case 11001: return L"WSAHOST_NOT_FOUND";
    case 11002: return L"WSATRY_AGAIN";
    case 11003: return L"WSANO_RECOVERY";
    case 11004: return L"WSANO_DATA";
    case 0:     return L"WSANO_ERROR";
    default:    return L"WSA_Unknown";
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_sockets(FOutputDevice &Out, SOCKET Socket, sockaddr_in *Addr, in_addr &Host)
{
    FString Error;
    if (!InitSockets(Error))
        Out.Logf(*Error);
    if (!SetNonBlocking(Socket) || !SetNonBlocking(Socket + 1))
        Out.Logf(SocketErrorText());
    Out.Logf(SocketErrorText(Socket));
    BindNextPort(Socket, Addr, Host.S_un.S_addr, 1);
    BindNextPort(Socket, Addr + 1, 10, Socket);
    GetLocalHostAddress(Out, Host);
    GetLocalHostAddress(Out, Addr->sin_addr);
    Addr->sin_addr = GetLocalBindAddress(Out);
    Addr[1].sin_addr = GetLocalBindAddress(Out);
    Out.Logf(*AddressText(Host, Socket));
    Out.Logf(*AddressText(Host));
    InitSockets(Error);
}
