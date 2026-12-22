// versus_tcp_link_natives.cpp -- the script natives of IpDrv.TcpLink that use no text
#include "versus_tcp_link.h"

// The address to bind to; any address unless one was asked for.
inline in_addr LocalBindAddress(FOutputDevice &Out)
{
    in_addr BindAddr;
    if (GetLocalHostAddress(Out, BindAddr))
        BindAddr.S_un.S_addr = 0;
    return BindAddr;
}

// Lets the socket bind to an address that is still in use.
inline UBOOL SetReuseAddress(SOCKET Socket)
{
    INT Reuse = 1;
    return setsockopt(Socket, SOL_SOCKET, SO_REUSEADDR, (char *)&Reuse, sizeof(Reuse)) == 0;
}

// ATcpLink::execBindPort
void ATcpLink::execBindPort(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(InPort);
    P_GET_UBOOL(bUseNextAvailable);
    P_FINISH;

    if (GInitialized) {
        if (Socket == INVALID_SOCKET) {
            Socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            SetReuseAddress(Socket);
            if (Socket != INVALID_SOCKET) {
                sockaddr_in Addr;
                Addr.sin_family = AF_INET;
                Addr.sin_addr = LocalBindAddress(Stack);
                Addr.sin_port = htons(InPort);
                INT BoundPort = BindNextPort(Socket, &Addr, bUseNextAvailable ? 20 : 1, 1);
                if (BoundPort) {
                    if (SetNonBlocking(Socket)) {
                        Port = ntohs(Addr.sin_port);
                        LinkState = STATE_Ready;
                        *(INT *)Result = BoundPort;
                        return;
                    } else {
                        Stack.Logf(L"BindPort: ioctlsocket or fcntl failed");
                    }
                } else {
                    Stack.Logf(L"BindPort: bind failed");
                }
            } else {
                Stack.Logf(L"BindPort: socket failed");
            }
            closesocket(Socket);
            Socket = 0;
        } else {
            Stack.Logf(L"BindPort: already bound");
        }
    } else {
        Stack.Logf(L"BindPort: winsock failed");
    }
    *(INT *)Result = 0;
}

// ATcpLink::execIsConnected
void ATcpLink::execIsConnected(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    timeval SelectTime = { 0, 0 };
    if (LinkState == STATE_Initialized) {
        *(UBOOL *)Result = 0;
        return;
    }
    if (LinkState == STATE_Listening && Socket != INVALID_SOCKET) {
        fd_set SocketSet;
        FD_ZERO(&SocketSet);
        FD_SET(RemoteSocket, &SocketSet);
        INT Status = select(RemoteSocket + 1, 0, &SocketSet, 0, &SelectTime);
        if (Status != SOCKET_ERROR && Status != 0) {
            *(UBOOL *)Result = 1;
            return;
        }
    }
    if (Socket != INVALID_SOCKET) {
        fd_set SocketSet;
        FD_ZERO(&SocketSet);
        FD_SET(Socket, &SocketSet);
        INT Status = select(Socket + 1, 0, &SocketSet, 0, &SelectTime);
        if (Status != SOCKET_ERROR && Status != 0) {
            *(UBOOL *)Result = 1;
            return;
        }
    }
    *(UBOOL *)Result = 0;
}

// ATcpLink::execOpen
void ATcpLink::execOpen(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FIpAddr, Addr);
    P_FINISH;

    if (GInitialized && Socket != INVALID_SOCKET) {
        sockaddr_in SockAddr;
        SockAddr.sin_family = AF_INET;
        SockAddr.sin_port = htons(Addr.Port);
        SockAddr.sin_addr.S_un.S_addr = htonl(Addr.Addr);
        if (connect(Socket, (sockaddr *)&SockAddr, sizeof(SockAddr)) == SOCKET_ERROR
                && WSAGetLastError() != WSAEWOULDBLOCK) {
            *(UBOOL *)Result = 0;
            return;
        }
        LinkState = STATE_Connecting;
        SendFIFO.Empty();
    }
    *(UBOOL *)Result = 1;
}

// ATcpLink::CheckConnectionAttempt: opens the link once its socket can be written (name inferred).
void ATcpLink::CheckConnectionAttempt()
{
    timeval SelectTime = { 0, 0 };
    if (Socket == INVALID_SOCKET)
        return;
    fd_set SocketSet;
    FD_ZERO(&SocketSet);
    FD_SET(Socket, &SocketSet);
    INT Status = select(Socket + 1, 0, &SocketSet, 0, &SelectTime);
    if (Status != SOCKET_ERROR && Status != 0) {
        LinkState = STATE_Connected;
        eventOpened();
    }
}

// ATcpLink::execClose
void ATcpLink::execClose(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (GInitialized && Socket != INVALID_SOCKET) {
        if (LinkState == STATE_Listening)
            LinkState = RemoteSocket == INVALID_SOCKET ? STATE_ListenClosing
                                                       : STATE_ListenClosePending;
        else
            LinkState = STATE_ConnectClosePending;
    }
    *(UBOOL *)Result = 1;
}

// ATcpLink::ShutdownConnection: ends the connection in both directions (name inferred).
void ATcpLink::ShutdownConnection()
{
    if (GInitialized && Socket != INVALID_SOCKET) {
        INT Status = 0;
        if (LinkState == STATE_ListenClosePending) {
            Status = shutdown(RemoteSocket, 2);
            if (Status != SOCKET_ERROR)
                LinkState = STATE_ListenClosing;
        } else if (LinkState == STATE_ConnectClosePending) {
            Status = shutdown(Socket, 2);
            if (Status != SOCKET_ERROR)
                LinkState = STATE_ConnectClosing;
        }
        if (Status == SOCKET_ERROR)
            WSAGetLastError();
    }
}

// ATcpLink::FlushSendBuffer: sends what is queued; true when the socket would not take more (name
// inferred).
UBOOL ATcpLink::FlushSendBuffer()
{
    if (LinkState == STATE_Listening || LinkState == STATE_Connected
            || LinkState == STATE_ConnectClosePending || LinkState == STATE_ListenClosePending) {
        INT Count = Min<INT>(SendFIFO.Num(), 512);
        while (Count > 0) {
            INT Sent;
            if (RemoteSocket != INVALID_SOCKET)
                Sent = send(RemoteSocket, (char *)&SendFIFO(0), Count, 0);
            else
                Sent = send(Socket, (char *)&SendFIFO(0), Count, 0);
            if (Sent == SOCKET_ERROR)
                return 1;
            SendFIFO.Remove(0, Sent, sizeof(BYTE));
            Count = Min<INT>(SendFIFO.Num(), 512);
        }
    }
    return 0;
}

// ATcpLink::execSendBinary
void ATcpLink::execSendBinary(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Count);
    P_GET_ARRAY_REF(BYTE, B);
    P_FINISH;

    if (GInitialized && Socket != INVALID_SOCKET) {
        INT Index = SendFIFO.Add(Count, sizeof(BYTE));
        for (INT i = 0; i < Count; i++)
            SendFIFO(i + Index) = B[i];
        *(INT *)Result = Count;
        FlushSendBuffer();
        return;
    }
    *(INT *)Result = 0;
}

// ATcpLink::execReadBinary
void ATcpLink::execReadBinary(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Count);
    P_GET_ARRAY_REF(BYTE, B);
    P_FINISH;

    if (GInitialized && Socket != INVALID_SOCKET
            && (LinkState == STATE_Listening || LinkState == STATE_Connected)) {
        INT BytesReceived;
        if (RemoteSocket != INVALID_SOCKET)
            BytesReceived = recv(RemoteSocket, (char *)B, Count, 0);
        else
            BytesReceived = recv(Socket, (char *)B, Count, 0);
        if (BytesReceived == SOCKET_ERROR) {
            *(INT *)Result = 0;
            WSAGetLastError();
            return;
        }
        *(INT *)Result = BytesReceived;
        return;
    }
    *(INT *)Result = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_tcp_link(Native *Out, ATcpLink *Link)
{
    Escape(GNatives);
    *Out++ = (Native)&ATcpLink::execBindPort;
    *Out++ = (Native)&ATcpLink::execIsConnected;
    *Out++ = (Native)&ATcpLink::execOpen;
    *Out++ = (Native)&ATcpLink::execClose;
    *Out++ = (Native)&ATcpLink::execSendBinary;
    *Out++ = (Native)&ATcpLink::execReadBinary;
    Link->CheckConnectionAttempt();
    if (!Link->FlushSendBuffer())
        Link->ShutdownConnection();
}
