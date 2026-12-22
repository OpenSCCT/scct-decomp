// versus_tcp_net_driver_init_base.cpp -- opening the sockets of the network driver
#include "versus_tcp_net_driver_sockets.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

// appStrlen: the length of a string.
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }

// Parse: reads the number that follows a key.
inline UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found) {
        Value = appAtoi(Found + appStrlen(Match));
        return 1;
    }
    return 0;
}

// GetLocalBindAddress again: retail expands it here and also keeps a copy out of line. The name
// is ours.
inline in_addr LocalBindAddress(FOutputDevice &Out)
{
    in_addr BindAddr;
    if (GetLocalHostAddress(Out, BindAddr))
        BindAddr.S_un.S_addr = 0;
    return BindAddr;
}

// SetNonBlocking again: retail expands it here and also keeps a copy out of line. The name is ours.
inline UBOOL MakeNonBlocking(SOCKET Socket)
{
    ULONG NoBlock = 1;
    return ioctlsocket(Socket, FIONBIO, &NoBlock) == 0;
}

// UTcpNetDriver::InitBase: a client takes the next of three spare sockets, which it opens or, when
// they are open, drains; a server opens a socket of its own.
UBOOL UTcpNetDriver::InitBase(UBOOL Connect, FNetworkNotify *InNotify, FURL &URL, FString &Error)
{
    INT &Port = URL.Port;
    if (!Connect)
        VirtualSlot23();
    if (!InitSockets(Error))
        return 0;

    bool bOpen = false;
    if (Connect) {
        SpareSocket = GNextSpareSocket++;
        GNextSpareSocket %= SPARE_SOCKET_COUNT;
        if (GSpareSockets[SpareSocket] == 0)
            bOpen = true;
    } else {
        SpareSocket = -1;
        bOpen = true;
    }

    if (SpareSocket == -1) {
        Socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (Socket == INVALID_SOCKET) {
            Socket = 0;
            Error = FString::Printf(L"WinSock: socket failed (%i)", SocketErrorText());
            return 0;
        }
    } else if (bOpen) {
        for (INT i = 0; i < SPARE_SOCKET_COUNT; i++) {
            GSpareSockets[i] = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
            if (GSpareSockets[i] == INVALID_SOCKET) {
                GSpareSockets[i] = 0;
                Error = FString::Printf(L"WinSock: socket failed (%i)", SocketErrorText());
                return 0;
            }
        }
    }

    if (!bOpen) {
        // Throw away what an earlier connection left in the socket.
        BYTE Buffer[0x440];
        sockaddr_in From;
        INT FromLen = sizeof(From);
        INT Tries = 200;
        while (Tries) {
            if (recvfrom(GSpareSockets[SpareSocket], (char *)Buffer, sizeof(Buffer), 0,
                         (sockaddr *)&From, &FromLen) == SOCKET_ERROR) {
                if (WSAGetLastError() == WSAEWOULDBLOCK)
                    break;
                Tries--;
            }
        }
        return 1;
    }

    if (Connect) {
        for (INT i = 0; i < SPARE_SOCKET_COUNT; i++) {
            INT RecvSize = 0x8000;
            INT Size = sizeof(RecvSize);
            INT SendSize = 0x8000;
            setsockopt(GSpareSockets[i], SOL_SOCKET, SO_RCVBUF, (char *)&RecvSize, Size);
            getsockopt(GSpareSockets[i], SOL_SOCKET, SO_RCVBUF, (char *)&RecvSize, &Size);
            setsockopt(GSpareSockets[i], SOL_SOCKET, SO_SNDBUF, (char *)&SendSize, Size);
            getsockopt(GSpareSockets[i], SOL_SOCKET, SO_SNDBUF, (char *)&SendSize, &Size);

            GSpareAddresses[i].sin_family = AF_INET;
            GSpareAddresses[i].sin_addr = LocalBindAddress(*GLog);
            GSpareAddresses[i].sin_port = htons(Port + i + 1);
            INT Wanted = ntohs(GSpareAddresses[i].sin_port), Bound;
            Bound = BindNextPort(GSpareSockets[i], &GSpareAddresses[i], 1, 1);
            if (Bound != Wanted && Wanted) {
                GSpareAddresses[i].sin_port = 0;
                Wanted = ntohs(GSpareAddresses[i].sin_port);
                Bound = BindNextPort(GSpareSockets[i], &GSpareAddresses[i], 10, 1);
            }
            if (!Bound)
                return 0;
            if (!MakeNonBlocking(GSpareSockets[i]))
                return 0;
        }
    } else {
        INT RecvSize = 0x20000;
        INT SendSize = 0x20000;
        INT Size = sizeof(RecvSize);
        setsockopt(Socket, SOL_SOCKET, SO_RCVBUF, (char *)&RecvSize, Size);
        getsockopt(Socket, SOL_SOCKET, SO_RCVBUF, (char *)&RecvSize, &Size);
        setsockopt(Socket, SOL_SOCKET, SO_SNDBUF, (char *)&SendSize, Size);
        getsockopt(Socket, SOL_SOCKET, SO_SNDBUF, (char *)&SendSize, &Size);

        GListenAddress.sin_family = AF_INET;
        GListenAddress.sin_addr = LocalBindAddress(*GLog);
        Parse(GCmdLine, L"PORT=", Port);
        GListenAddress.sin_port = htons(Port);
        INT Wanted = ntohs(GListenAddress.sin_port);
        if (!BindNextPort(Socket, &GListenAddress, 1, 1))
            return 0;
        if (!MakeNonBlocking(Socket))
            return 0;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit. A client and a server call InitBase, as
// InitConnect and InitListen do: a function that is only address-taken gets another prologue.
UBOOL Driver_net_driver_connect(UTcpNetDriver *Driver, FNetworkNotify *Notify, FURL &URL,
                                FString &Error)
{
    return Driver->InitBase(1, Notify, URL, Error);
}

UBOOL Driver_net_driver_listen(UTcpNetDriver *Driver, FNetworkNotify *Notify, FURL &URL,
                               FString &Error)
{
    return Driver->InitBase(0, Notify, URL, Error) != 0;
}
