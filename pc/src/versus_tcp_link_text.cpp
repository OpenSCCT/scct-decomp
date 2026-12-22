// versus_tcp_link_text.cpp -- the text and event side of IpDrv.TcpLink
#include "versus_tcp_link.h"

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
        INT Index = SendFIFO.Add(Count, sizeof(BYTE));
        appMemcpy(&SendFIFO(Index), Text, Count);
        *(INT *)Result = Count;
        FlushSendBuffer();
        return;
    }
    *(INT *)Result = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_tcp_text(Native *Out, ATcpLink *Link)
{
    Escape(GNatives);
    *Out++ = (Native)&ATcpLink::execReadText;
    *Out++ = (Native)&ATcpLink::execSendText;
    Link->PollConnections();
    (Link + 1)->PollConnections();
}
