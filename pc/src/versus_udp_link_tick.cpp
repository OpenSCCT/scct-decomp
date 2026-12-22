// versus_udp_link_tick.cpp -- the per-frame work of IpDrv.UdpLink
#include "versus_udp_link.h"

// The level an actor is in.
inline ALevelInfo *GetLevel(AActor *Actor) { return Actor->Level; }

// AUdpLink::Tick: measures the frame time and hands over a datagram that has arrived.
INT AUdpLink::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    INT Result = AInternetLink::Tick(DeltaTime, TickType);

    FLOAT Time = GetLevel(this)->TimeSeconds;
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
void Escape(void *Address);

void Driver_UdpLinkTick(AUdpLink *Link, FLOAT *DeltaTime)
{
    Link->AUdpLink::Tick(DeltaTime[0], LEVELTICK_All);
    Link[1].AUdpLink::Tick(DeltaTime[1], LEVELTICK_All);
}
