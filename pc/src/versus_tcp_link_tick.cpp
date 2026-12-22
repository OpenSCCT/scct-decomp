// versus_tcp_link_tick.cpp -- what a TCP link does every tick
#include "versus_tcp_link.h"

enum { FIONREAD = 0x4004667f };

// ATcpLink::Tick: serves the connections, then notices when the other side has hung up.
INT ATcpLink::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    INT Result = AInternetLink::Tick(DeltaTime, TickType);
    if (Socket != INVALID_SOCKET) {
        switch (LinkState) {
        case STATE_Listening:
            CheckConnectionQueue();
            PollConnections();
            FlushSendBuffer();
            break;
        case STATE_Connecting:
            CheckConnectionAttempt();
            PollConnections();
            break;
        case STATE_Connected:
            PollConnections();
            FlushSendBuffer();
            break;
        case STATE_ListenClosePending:
        case STATE_ConnectClosePending:
            PollConnections();
            if (!FlushSendBuffer())
                ShutdownConnection();
            break;
        }
    }

    SOCKET *CheckSocket;
    switch (LinkState) {
    case STATE_Connected:
        CheckSocket = &Socket;
        break;
    case STATE_ConnectClosePending:
    case STATE_ConnectClosing:
        CheckSocket = &Socket;
        break;
    case STATE_Listening:
        CheckSocket = &RemoteSocket;
        break;
    case STATE_ListenClosePending:
    case STATE_ListenClosing:
        CheckSocket = &RemoteSocket;
        break;
    default:
        return Result;
    }

    if (*CheckSocket != INVALID_SOCKET) {
        fd_set SocketSet;
        timeval SelectTime = { 0, 0 };
        SocketSet.fd_count = 0;
        SocketSet.fd_array[SocketSet.fd_count++] = *CheckSocket;
        INT Status = select(*CheckSocket + 1, &SocketSet, 0, 0, &SelectTime);
        if (Status != SOCKET_ERROR && Status != 0) {
            INT Count;
            ioctlsocket(*CheckSocket, FIONREAD, (ULONG *)&Count);
            if (Count == 0) {
                if (LinkState != STATE_Listening)
                    LinkState = STATE_Initialized;
                closesocket(*CheckSocket);
                *CheckSocket = INVALID_SOCKET;
                eventClosed();
            }
            if (Count == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK) {
                if (LinkState != STATE_Listening)
                    LinkState = STATE_Initialized;
                closesocket(*CheckSocket);
                *CheckSocket = INVALID_SOCKET;
                eventClosed();
            }
        }
    }
    return Result;
}
