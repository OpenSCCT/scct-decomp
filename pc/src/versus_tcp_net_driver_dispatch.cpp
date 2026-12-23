// versus_tcp_net_driver_dispatch.cpp -- reading the packets of a network game
#include "versus_tcp_net_driver.h"

enum { MAX_PACKET = 0x440, MAX_RECENT_CONNECTIONS = 17, KEY_LENGTH = 0x48 };

// The slot of a key. A key that neither slot holds replaces the older of the two.
//
// FAKEMATCH: the original is a member of the connection; its out-of-line copy is 0x10c760.
inline UnnamedSlot_1048 *FindSlot(UTcpipConnection *C, BYTE Key)
{
    if (Key == C->Keys[0])
        return &C->KeySlots[0];
    if (Key == C->Keys[1])
        return &C->KeySlots[1];
    INT Index = 1 - C->CurrentKey;
    C->CurrentKey = Index;
    C->Keys[Index] = Key;
    UnnamedSlot_1048 *Slot = &C->KeySlots[Index];
    LoadSlot(Slot, GEncryptionKeySources(Key), KEY_LENGTH);
    return Slot;
}

// UTcpNetDriver::TickDispatch: a packet is a length, that many encrypted bytes, the number of
// their key, and voice data.
void UTcpNetDriver::TickDispatch(FLOAT DeltaTime)
{
    ((UnnamedClass_eeff0 *)this)->Tick(DeltaTime);

    for (;;) {
        BYTE Buffer[MAX_PACKET];
        sockaddr_in From;
        INT FromLen = sizeof(From);
        INT Size;
        if (SpareSocket == -1)
            Size = recvfrom(Socket, (char *)Buffer, sizeof(Buffer), 0, (sockaddr *)&From,
                &FromLen);
        else
            Size = recvfrom(GSpareSockets[SpareSocket], (char *)Buffer, sizeof(Buffer), 0,
                (sockaddr *)&From, &FromLen);
        if (Size == SOCKET_ERROR) {
            INT Error = WSAGetLastError();
            if (Error == WSAEWOULDBLOCK)
                break;
            if (Error != WSAECONNRESET) {
                GSocketState_10c74730 = 0;
                break;
            }
        }

        UTcpipConnection *Connection = 0;
        _WORD Length = *(_WORD *)Buffer;
        if (Size != SOCKET_ERROR && Length + 2 > Size) {
            if (ServerConnection) {
                UGameServiceSubsystem *Service =
                    (UGameServiceSubsystem *)unk_3923c0->Matchmaking;
                if (Service->Client)
                    Service->Client->PacketReceived((FUbiHolePacket *)Buffer, Size,
                        ServerConnection, &From);
            }
            continue;
        }

        if (ServerConnection) {
            if (ServerConnection->RemoteAddr == From)
                Connection = ServerConnection;
            else
                continue;
        } else {
            INT i;
            for (i = 0; i < ClientConnections.Num() && !Connection; i++)
                if (ClientConnections(i)->RemoteAddr == From)
                    Connection = ClientConnections(i);
            INT Count = 0;
            for (i = 0; i < ClientConnections.Num(); i++)
                if (ClientConnections(i)->RemoteAddr == From)
                    Count++;
            // More than one is an error: retail walks the list again and does nothing with it.
            if (Count > 1)
                for (i = 0; i < ClientConnections.Num(); i++)
                    ;
        }

        if (Size == SOCKET_ERROR) {
            if (Connection && Connection != ServerConnection
                && (Connection->State != USOCK_Open || !unk_51c))
                delete Connection;
            continue;
        }

        // One address cannot open more than a few connections at once.
        INT Recent = 0;
        for (INT i = 0; i < ClientConnections.Num() && !Connection; i++) {
            UTcpipConnection *Other = ClientConnections(i);
            if (Other->RemoteAddr.sin_addr.s_addr == From.sin_addr.s_addr
                && Other->RemoteAddr.sin_family == From.sin_family
                && appSeconds() - 60.0 < Other->OpenTime)
                Recent++;
        }
        if (Recent >= MAX_RECENT_CONNECTIONS)
            continue;

        if (!Connection) {
            if (Notify->NotifyAcceptingConnection() != ACCEPTC_Accept)
                continue;
            Connection = new (GObjTransientPkg) UTcpipConnection(Socket, this, From, USOCK_Open, 0,
                FURL());
            Connection->URL.Host = AddressText(From.sin_addr);
            Connection->URL.Port = ntohs(From.sin_port);
            Notify->NotifyAcceptedConnection(Connection);
            if (ClientConnections.Num() == 0)
                ClientConnections.Empty(8);
            ClientConnections.AddItem(Connection);
        }

        INT VoiceSize = Size - Length - 2;
        BYTE *Voice = Buffer + 2 + Length;
        if (Length > 0) {
            Length--;
            BYTE Key = Buffer[2 + Length];
            UnnamedSlot_1048 *Slot = FindSlot(Connection, Key);
            DecryptPacket(Buffer + 2, Length, Slot);
            Connection->ReceivedRawPacket(Buffer + 2, Length);
        }
        Connection->NumBytes += Size - Length;

        if (VoiceSize > 0) {
            if (!ServerConnection) {
                NotifySlots(Voice, VoiceSize, Connection);
                for (INT i = 0; i < 8; i++) {
                    if (Connection->Listeners[i] && Connection->Listeners[i]->VirtualSlot80()) {
                        UObject *Actor = Connection->Actor;
                        Actor->ProcessEvent(Actor->FindFunction(NAME_PlayerIsChatting), 0);
                        ((UnnamedNetOwner *)this)->Write(Voice, VoiceSize);
                        break;
                    }
                }
            } else {
                ((UnnamedNetOwner *)this)->Write(Voice, VoiceSize);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_TickDispatch(UTcpNetDriver *Drivers, FLOAT *Times)
{
    void (UTcpNetDriver::*Tick)(FLOAT) = &UTcpNetDriver::TickDispatch;
    Escape(&Tick);
    Drivers[0].TickDispatch(Times[0]);
    Drivers[1].TickDispatch(Times[1]);
    Escape(&GMalloc);
    Escape(&GObjTransientPkg);
    Escape(&GEncryptionKeySources);
}
