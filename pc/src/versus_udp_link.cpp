// versus_udp_link.cpp -- the script class IpDrv.UdpLink: datagrams for script
#include "versus_udp_link.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

// An array out parameter; only a variable that is an array can be passed for one.
#define P_GET_ARRAY_REF(Type, Var, Count) Type Var##T[Count]; \
    GPropAddr = 0; Stack.Step(Stack.Object, Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : Var##T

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
    P_GET_ARRAY_REF(BYTE, B, 255);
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
    P_GET_ARRAY_REF(BYTE, B, 255);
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

// Scaffolding for the link, not part of the unit.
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
