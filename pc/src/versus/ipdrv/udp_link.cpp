// udp_link.cpp -- the script class IpDrv.UdpLink: datagrams for script

#include "ipdrv_links.h"
#include "../core/config_cache.h"

enum { SO_BROADCAST = 0x20 };

extern "C" {
int __stdcall sendto(SOCKET Socket, const char *Buffer, int Length, int Flags, const sockaddr *To,
                     int ToLen);
ULONG __stdcall ntohl(ULONG Value);
}

struct UdpLink_eventReceivedText_Parms {
    FIpAddr Addr;
    FString Text;
};

struct UdpLink_eventReceivedLine_Parms {
    FIpAddr Addr;
    FString Line;
};

struct UdpLink_eventReceivedBinary_Parms {
    FIpAddr Addr;
    INT     Count;
    BYTE    B[255];
};

// AUdpLink::eventReceivedBinary
void AUdpLink::eventReceivedBinary(FIpAddr Addr, INT Count, BYTE *B)
{
    UdpLink_eventReceivedBinary_Parms Parms;
    Parms.Addr = Addr;
    Parms.Count = Count;
    appMemcpy(Parms.B, B, sizeof(Parms.B));
    ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedBinary), &Parms, 0);
}

// AUdpLink::eventReceivedLine
void AUdpLink::eventReceivedLine(FIpAddr Addr, const FString &Line)
{
    UdpLink_eventReceivedLine_Parms Parms;
    Parms.Addr = Addr;
    Parms.Line = Line;
    ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedLine), &Parms, 0);
}

// AUdpLink::eventReceivedText
void AUdpLink::eventReceivedText(FIpAddr Addr, const FString &Text)
{
    UdpLink_eventReceivedText_Parms Parms;
    Parms.Addr = Addr;
    Parms.Text = Text;
    ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedText), &Parms, 0);
}

// AUdpLink::PostScriptDestroyed (name inferred from its role)
void AUdpLink::PostScriptDestroyed()
{
    if (Socket != INVALID_SOCKET)
        closesocket(Socket);
}

// AUdpLink::execBindPort
void AUdpLink::execBindPort(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(InPort);
    P_GET_UBOOL(bUseNextAvailable);
    P_FINISH;

    if (GInitialized) {
        if (GetSocket() == INVALID_SOCKET) {
            GetSocket() = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
            if (GetSocket() != INVALID_SOCKET) {
                INT TrueBuffer = 1;
                if (setsockopt(GetSocket(), SOL_SOCKET, SO_BROADCAST, (char *)&TrueBuffer,
                        sizeof(TrueBuffer)) == 0) {
                    sockaddr_in Addr;
                    Addr.sin_family = AF_INET;
                    Addr.sin_addr = GetLocalBindAddress(Stack);
                    Addr.sin_port = htons(InPort);
                    INT BoundPort = BindNextPort(GetSocket(), &Addr, bUseNextAvailable ? 20 : 1, 1);
                    if (BoundPort) {
                        ULONG NoBlock = 1;
                        if (ioctlsocket(GetSocket(), FIONBIO, &NoBlock) == 0) {
                            *(INT *)Result = BoundPort;
                            Port = ntohs(Addr.sin_port);
                            return;
                        } else
                            Stack.Logf(L"BindPort: ioctlsocket failed");
                    } else
                        Stack.Logf(L"BindPort: bind failed");
                } else
                    Stack.Logf(L"BindPort: setsockopt failed");
            } else
                Stack.Logf(L"BindPort: socket failed");
            closesocket(GetSocket());
            GetSocket() = 0;
        } else
            Stack.Logf(L"BindPort: already bound");
    } else
        Stack.Logf(L"BindPort: winsock failed");
    *(INT *)Result = 0;
}

// AUdpLink::execSendText
void AUdpLink::execSendText(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FIpAddr, IpAddr);
    P_GET_STR(Str);
    P_FINISH;

    if (GetSocket() != INVALID_SOCKET) {
        sockaddr_in Addr;
        Addr.sin_family = AF_INET;
        Addr.sin_port = htons(IpAddr.Port);
        Addr.sin_addr.S_un.S_addr = htonl(IpAddr.Addr);
        INT SentBytes = sendto(GetSocket(), appToAnsi(*Str), Str.Len(), 0, (sockaddr *)&Addr,
            sizeof(Addr));
        if (SentBytes == SOCKET_ERROR) {
            Stack.Logf(L"SentText: sendto failed: %s", SocketErrorText(WSAGetLastError()));
            *(UBOOL *)Result = 0;
            return;
        }
    }
    *(UBOOL *)Result = 1;
}

// AUdpLink::sendData
void AUdpLink::sendData(void *data, int dataSize, DWORD addr, DWORD port)
{
    if (GetSocket() != INVALID_SOCKET) {
        sockaddr_in Addr;
        Addr.sin_family = AF_INET;
        Addr.sin_port = htons(Port);
        Addr.sin_addr.S_un.S_addr = htonl(addr);
        INT SentBytes = sendto(GetSocket(), (char *)data, dataSize, 0, (sockaddr *)&Addr,
            sizeof(Addr));
        if (SentBytes == SOCKET_ERROR)
            SocketErrorText(WSAGetLastError());
    }
}

// AUdpLink::execSendBinary
void AUdpLink::execSendBinary(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FIpAddr, IpAddr);
    P_GET_INT(Count);
    P_GET_ARRAY_REF(BYTE, B);
    P_FINISH;

    if (GetSocket() != INVALID_SOCKET) {
        sockaddr_in Addr;
        Addr.sin_family = AF_INET;
        Addr.sin_port = htons(IpAddr.Port);
        Addr.sin_addr.S_un.S_addr = htonl(IpAddr.Addr);
        INT SentBytes = sendto(GetSocket(), (char *)B, Count, 0, (sockaddr *)&Addr, sizeof(Addr));
        if (SentBytes == SOCKET_ERROR) {
            Stack.Logf(L"SendBinary: sendto failed");
            *(UBOOL *)Result = 1;
            return;
        }
    }
    *(UBOOL *)Result = 0;
}

// AUdpLink::execReadText
void AUdpLink::execReadText(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FIpAddr, IpAddr);
    P_GET_STRUCT_REF(FString, Str);
    P_FINISH;

    *Str = L"";
    if (GetSocket() != INVALID_SOCKET) {
        BYTE Buffer[0x1000];
        sockaddr_in From;
        INT FromLength = sizeof(From);
        INT Count = recvfrom(GetSocket(), (char *)Buffer, sizeof(Buffer), 0, (sockaddr *)&From,
            &FromLength);
        if (Count != SOCKET_ERROR) {
            IpAddr->Addr = ntohl(From.sin_addr.S_un.S_addr);
            IpAddr->Port = ntohs(From.sin_port);
            *Str = appFromAnsi((char *)Buffer);
            *(INT *)Result = Count;
            return;
        }
        *(INT *)Result = 0;
        WSAGetLastError();
        return;
    }
    *(INT *)Result = 0;
}

// AUdpLink::execReadBinary
void AUdpLink::execReadBinary(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FIpAddr, IpAddr);
    P_GET_INT(Count);
    P_GET_ARRAY_REF(BYTE, B);
    P_FINISH;

    if (GetSocket() != INVALID_SOCKET) {
        sockaddr_in From;
        INT FromLength = sizeof(From);
        INT BytesReceived = recvfrom(GetSocket(), (char *)B, Min(Count, 255), 0, (sockaddr *)&From,
            &FromLength);
        if (BytesReceived != SOCKET_ERROR) {
            IpAddr->Addr = ntohl(From.sin_addr.S_un.S_addr);
            IpAddr->Port = ntohs(From.sin_port);
            *(INT *)Result = BytesReceived;
        } else {
            *(INT *)Result = 0;
            WSAGetLastError();
        }
    } else
        *(INT *)Result = 0;
}

// AUdpLink::execGetPlateForm: 1, or -1 for a link that hides its platform.
void AUdpLink::execGetPlateForm(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (debugUseAnonymousPlateform)
        *(INT *)Result = -1;
    else
        *(INT *)Result = 1;
}

// AUdpLink::AUdpLink
AUdpLink::AUdpLink()
{
    UBOOL bAnonymous;
    GConfig->GetBool(L"URL", 0, L"debugUseAnonymousPlateform", bAnonymous);
    debugUseAnonymousPlateform = bAnonymous;
}

// Engine.Level, as far as the link needs it.
class ULevel {
public:
    BYTE   unk_0[0x190];
    double TimeSeconds;
};

// AUdpLink::Tick: measures the frame time and hands over a datagram that has arrived.
UBOOL AUdpLink::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    UBOOL Result = AInternetLink::Tick(DeltaTime, TickType);

    FLOAT Time = GetLevel()->TimeSeconds;
    nbFrameTimes++;
    cumFrameTime += Time - lastFrameTime;
    if (nbFrameTimes > 30) {
        currentFrameTime = cumFrameTime / nbFrameTimes;
        cumFrameTime = 0.0f;
        nbFrameTimes = 1;
    }
    lastFrameTime = Time;

    if (GetSocket() != INVALID_SOCKET) {
        if (ReceiveMode == RMODE_Event) {
            BYTE Buffer[0x1000];
            sockaddr_in From;
            INT FromLength = sizeof(From);
            INT Count = recvfrom(GetSocket(), (char *)Buffer, sizeof(Buffer) - 1, 0,
                (sockaddr *)&From, &FromLength);
            if (Count != SOCKET_ERROR) {
                FIpAddr Addr;
                Addr.Addr = ntohl(From.sin_addr.S_un.S_addr);
                Addr.Port = ntohs(From.sin_port);
                if (LinkMode == MODE_Text) {
                    Buffer[Count] = 0;
                    eventReceivedText(Addr, appFromAnsi((char *)Buffer));
                } else if (LinkMode == MODE_Line) {
                    Buffer[Count] = 0;
                    eventReceivedLine(Addr, appFromAnsi((char *)Buffer));
                } else if (LinkMode == MODE_Binary)
                    eventReceivedBinary(Addr, Count, Buffer);
            }
        } else if (ReceiveMode == RMODE_Manual) {
            fd_set Sockets;
            timeval NoWait = {0, 0};
            Sockets.fd_count = 1;
            Sockets.fd_array[0] = GetSocket();
            INT Ready = select(GetSocket() + 1, &Sockets, 0, 0, &NoWait);
            if (Ready != 0 && Ready != SOCKET_ERROR)
                DataPending = 1;
            else
                DataPending = 0;
        }
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int Size);
void Escape(void *Address);

void Driver_UdpLinkTick(AUdpLink *Link, FLOAT *DeltaTime)
{
    Link->AUdpLink::Tick(DeltaTime[0], LEVELTICK_All);
    Link[1].AUdpLink::Tick(DeltaTime[1], LEVELTICK_All);
}

void Driver_UdpLink(AUdpLink *Link, Native *Natives, DWORD *Data, const FString &Text)
{
    FIpAddr Addr;
    Addr.Addr = Data[8];
    Addr.Port = Data[9];
    Link->eventReceivedText(Addr, Text);
    Link[1].eventReceivedText(Addr, Text);
    Link->eventReceivedLine(Addr, Text);
    Link[1].eventReceivedLine(Addr, Text);
    Link->eventReceivedBinary(Addr, Data[10], (BYTE *)Data);
    Link[1].eventReceivedBinary(Addr, Data[11], (BYTE *)Data);
    Natives[0] = (Native)&AUdpLink::execBindPort;
    Natives[1] = (Native)&AUdpLink::execSendText;
    Natives[2] = (Native)&AUdpLink::execSendBinary;
    Natives[3] = (Native)&AUdpLink::execReadText;
    Natives[4] = (Native)&AUdpLink::execReadBinary;
    Link->sendData(Data, Data[1], Data[2], Data[3]);
    Link[1].sendData(Data + 4, Data[5], Data[6], Data[7]);
}

void Driver_UdpLinkConstructor()
{
    Escape(new AUdpLink);
    Escape(new AUdpLink);
}
