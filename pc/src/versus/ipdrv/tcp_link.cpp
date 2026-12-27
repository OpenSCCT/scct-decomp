// tcp_link.cpp -- the script class IpDrv.TcpLink: a TCP connection for script

#include "ipdrv_links.h"
#include "../core/array_empty_all.h"
#include "../object/object_destroy.h"

enum { FIONREAD = 0x4004667f };

extern "C" void *__cdecl _alloca(unsigned int Size);
extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
extern "C" unsigned int __cdecl strlen(const char *Text);
#pragma intrinsic(memset, strlen)
extern "C" __declspec(dllimport) INT __stdcall MultiByteToWideChar(unsigned int CodePage,
    DWORD Flags, const ANSICHAR *Src, INT SrcLen, TCHAR *Dest, INT DestLen);
extern "C" __declspec(dllimport) INT __stdcall WideCharToMultiByte(unsigned int CodePage,
    DWORD Flags, const TCHAR *Src, INT SrcLen, ANSICHAR *Dest, INT DestLen,
    const ANSICHAR *Default, INT *UsedDefault);

// Text conversions into stack storage of the calling function.
#define appAlloca(size) ((size == 0) ? 0 : _alloca((size + 7) & ~7))

inline INT winGetSizeUNICODE(const ANSICHAR *Src)
{
    return MultiByteToWideChar(0, 0, Src, -1, 0, 0);
}
inline TCHAR *winToUNICODE(TCHAR *Dest, const ANSICHAR *Src, INT Count)
{
    MultiByteToWideChar(0, 0, Src, -1, Dest, Count);
    return Dest;
}
#define ANSI_TO_TCHAR(str) \
    winToUNICODE((TCHAR *)appAlloca(winGetSizeUNICODE(str) * sizeof(TCHAR)), str, \
                 winGetSizeUNICODE(str))

inline INT winGetSizeANSI(const TCHAR *Src)
{
    return WideCharToMultiByte(0, 0, Src, -1, 0, 0, 0, 0);
}
inline ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Src, INT Count)
{
    WideCharToMultiByte(0, 0, Src, -1, Dest, Count, 0, 0);
    return Dest;
}
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)appAlloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))

// ATcpLink::eventReceivedText
void ATcpLink::eventReceivedText(const FString &Text)
{
    struct FReceivedText {
        FString Text;
    } Parms;
    Parms.Text = Text;
    ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedText), &Parms, 0);
}

// ATcpLink::eventReceivedLine
void ATcpLink::eventReceivedLine(const FString &Line)
{
    struct FReceivedLine {
        FString Line;
    } Parms;
    Parms.Line = Line;
    ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedLine), &Parms, 0);
}

// ATcpLink::eventReceivedBinary
void ATcpLink::eventReceivedBinary(INT Count, BYTE *B)
{
    struct {
        INT  Count;
        BYTE B[255];
    } Parms;
    Parms.Count = Count;
    appMemcpy(&Parms.B, B, sizeof(Parms.B));
    ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedBinary), &Parms, 0);
}

inline void ATcpLink::eventAccepted()
{
    ProcessEvent(FindFunctionChecked((EName)NAME_Accepted), 0, 0);
}

inline void ATcpLink::eventOpened()
{
    ProcessEvent(FindFunctionChecked((EName)NAME_Opened), 0, 0);
}

inline void ATcpLink::eventClosed()
{
    ProcessEvent(FindFunctionChecked((EName)NAME_Closed), 0, 0);
}

// Placement in the storage the object system allocated.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

// ATcpLink::InternalConstructor: builds an object in the storage the object system hands it.
void ATcpLink::InternalConstructor(void *Memory)
{
    new ((EInternal *)Memory) ATcpLink;
}

// ATcpLink::~ATcpLink
ATcpLink::~ATcpLink()
{
    ConditionalDestroy();
}

// ATcpLink::PostScriptDestroyed (name inferred from its role)
void ATcpLink::PostScriptDestroyed()
{
    if (Socket != INVALID_SOCKET)
        closesocket(Socket);
    if (RemoteSocket != INVALID_SOCKET)
        closesocket(RemoteSocket);
}

// ATcpLink::PollConnections: notes or delivers what has arrived (name inferred).
void ATcpLink::PollConnections()
{
    if (ReceiveMode == RMODE_Manual) {
        fd_set SocketSet;
        timeval SelectTime = { 0, 0 };
        SOCKET Reader;
        FD_ZERO(&SocketSet);
        if (RemoteSocket != INVALID_SOCKET) {
            FD_SET(RemoteSocket, &SocketSet);
            Reader = RemoteSocket;
        } else {
            FD_SET(Socket, &SocketSet);
            Reader = Socket;
        }
        INT Status = select(Reader + 1, &SocketSet, 0, 0, &SelectTime);
        if (Status == 0 || Status == SOCKET_ERROR)
            DataPending = 0;
        else
            DataPending = 1;
    } else if (ReceiveMode == RMODE_Event) {
        INT BytesReceived;
        if (LinkMode == MODE_Text) {
            ANSICHAR Str[1000];
            memset(Str, 0, sizeof(Str));
            if (RemoteSocket != INVALID_SOCKET)
                BytesReceived = recv(RemoteSocket, Str, sizeof(Str) - 1, 0);
            else
                BytesReceived = recv(Socket, Str, sizeof(Str) - 1, 0);
            if (BytesReceived != SOCKET_ERROR) {
                Str[BytesReceived] = 0;
                FString Text(ANSI_TO_TCHAR(Str));
                eventReceivedText(Text);
            }
        } else if (LinkMode == MODE_Line) {
            ANSICHAR Str[1000];
            memset(Str, 0, sizeof(Str));
            if (RemoteSocket != INVALID_SOCKET)
                BytesReceived = recv(RemoteSocket, Str, sizeof(Str) - 1, 0);
            else
                BytesReceived = recv(Socket, Str, sizeof(Str) - 1, 0);
            if (BytesReceived != SOCKET_ERROR) {
                Str[BytesReceived] = 0;
                FString Line(ANSI_TO_TCHAR(Str));
                eventReceivedLine(Line);
            }
        } else if (LinkMode == MODE_Binary) {
            BYTE Bytes[1000];
            memset(Bytes, 0, sizeof(Bytes));
            if (RemoteSocket != INVALID_SOCKET)
                BytesReceived = recv(RemoteSocket, (char *)Bytes, sizeof(Bytes) - 1, 0);
            else
                BytesReceived = recv(Socket, (char *)Bytes, sizeof(Bytes) - 1, 0);
            if (BytesReceived != SOCKET_ERROR)
                eventReceivedBinary(BytesReceived, Bytes);
        }
    }
}

// ATcpLink::execReadText
void ATcpLink::execReadText(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR_REF(Str);
    P_FINISH;

    if (GInitialized && Socket != INVALID_SOCKET
            && (LinkState == STATE_Listening || LinkState == STATE_Connected)) {
        ANSICHAR Buffer[1024];
        memset(Buffer, 0, sizeof(Buffer));
        INT BytesReceived;
        if (RemoteSocket != INVALID_SOCKET)
            BytesReceived = recv(RemoteSocket, Buffer, sizeof(Buffer) - 1, 0);
        else
            BytesReceived = recv(Socket, Buffer, sizeof(Buffer) - 1, 0);
        if (BytesReceived == SOCKET_ERROR) {
            *(INT *)Result = 0;
            WSAGetLastError();
            return;
        }
        *Str = ANSI_TO_TCHAR(Buffer);
        *(INT *)Result = BytesReceived;
        return;
    }
    *(INT *)Result = 0;
}

// ATcpLink::execSendText
void ATcpLink::execSendText(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Str);
    P_FINISH;

    *(INT *)Result = 0;
    if (GInitialized && Socket != INVALID_SOCKET) {
        if (LinkMode == MODE_Line)
            Str += L"\r\n";
        const ANSICHAR *Text = TCHAR_TO_ANSI(*Str);
        INT Count = strlen(Text);
        INT Index = SendFIFO.FArray::Add(Count, sizeof(BYTE));
        appMemcpy(&SendFIFO(Index), Text, Count);
        *(INT *)Result = Count;
        FlushSendBuffer();
        return;
    }
    *(INT *)Result = 0;
}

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
            SendFIFO.FArray::Remove(0, Sent, sizeof(BYTE));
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
        INT Index = SendFIFO.FArray::Add(Count, sizeof(BYTE));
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

// ATcpLink::execListen
void ATcpLink::execListen(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (!GInitialized || Socket == INVALID_SOCKET) {
        *(UBOOL *)Result = 1;
        return;
    }
    if (LinkState != STATE_ListenClosing) {
        if (LinkState != STATE_Ready) {
            *(UBOOL *)Result = 0;
            return;
        }
        if (listen(Socket, AcceptClass ? 10 : 1) == SOCKET_ERROR) {
            Stack.Logf(L"Listen: listen failed");
            *(UBOOL *)Result = 0;
            return;
        }
    }
    LinkState = STATE_Listening;
    SendFIFO.Empty();
    *(UBOOL *)Result = 1;
}

// ATcpLink::Tick: serves the connections, then notices when the other side has hung up.
UBOOL ATcpLink::Tick(FLOAT DeltaTime, ELevelTick TickType)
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

    INT *CheckSocket;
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

// Scaffolding for the link, not part of the units.
void Driver_tcp_link_constructor(void *Memory)
{
    ATcpLink::InternalConstructor(Memory);
    ATcpLink::InternalConstructor((char *)Memory + 4);
}

void Driver_tcp_text(Native *Out, ATcpLink *Link)
{
    Escape(GNatives);
    *Out++ = (Native)&ATcpLink::execReadText;
    *Out++ = (Native)&ATcpLink::execSendText;
    Link->PollConnections();
    (Link + 1)->PollConnections();
}

void Driver_tcp_link(Native *Out, ATcpLink *Link)
{
    Escape(GNatives);
    *Out++ = (Native)&ATcpLink::execBindPort;
    *Out++ = (Native)&ATcpLink::execListen;
    *Out++ = (Native)&ATcpLink::execIsConnected;
    *Out++ = (Native)&ATcpLink::execOpen;
    *Out++ = (Native)&ATcpLink::execClose;
    *Out++ = (Native)&ATcpLink::execSendBinary;
    *Out++ = (Native)&ATcpLink::execReadBinary;
    Link->CheckConnectionAttempt();
    if (!Link->FlushSendBuffer())
        Link->ShutdownConnection();
}

// The link reads the functions below as context. Other sources record them.

void Driver_tcp_accepted(ATcpLink *Link)
{
    Link->eventAccepted();
    (Link + 1)->eventAccepted();
}
