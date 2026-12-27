// tcp_net_driver_dispatch.cpp -- reading the packets of a network game
#include "tcp_net_driver.h"

enum { MAX_PACKET = 0x440, MAX_RECENT_CONNECTIONS = 17, KEY_LENGTH = 0x48 };

// The slot of a key. A key that neither slot holds replaces the older of the two.
inline FBlowfish *UNetConnection::GetCipher(BYTE Key)
{
    if (Key == CipherKeys[0])
        return &Ciphers[0];
    if (Key == CipherKeys[1])
        return &Ciphers[1];
    INT Index = 1 - CurrentCipher;
    CurrentCipher = Index;
    CipherKeys[Index] = Key;
    FBlowfish *Slot = &Ciphers[Index];
    BlowfishSetKey(Slot, GEncryptionKeySources(Key), KEY_LENGTH);
    return Slot;
}

// UTcpNetDriver::TickDispatch: a packet is a length, that many encrypted bytes, the number of
// their key, and voice data.
void UTcpNetDriver::TickDispatch(FLOAT DeltaTime)
{
    UNetDriver::TickDispatch(DeltaTime);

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
            if (((UTcpipConnection *)ServerConnection)->RemoteAddr == From)
                Connection = (UTcpipConnection *)ServerConnection;
            else
                continue;
        } else {
            INT i;
            for (i = 0; i < ClientConnections.Num() && !Connection; i++)
                if (((UTcpipConnection *)ClientConnections(i))->RemoteAddr == From)
                    Connection = (UTcpipConnection *)ClientConnections(i);
            INT Count = 0;
            for (i = 0; i < ClientConnections.Num(); i++)
                if (((UTcpipConnection *)ClientConnections(i))->RemoteAddr == From)
                    Count++;
            // More than one is an error: retail walks the list again and does nothing with it.
            if (Count > 1)
                for (i = 0; i < ClientConnections.Num(); i++)
                    ;
        }

        if (Size == SOCKET_ERROR) {
            if (Connection && Connection != ServerConnection
                && (Connection->State != USOCK_Open || !AllowPlayerPortUnreach))
                delete Connection;
            continue;
        }

        // One address cannot open more than a few connections at once.
        INT Recent = 0;
        for (INT i = 0; i < ClientConnections.Num() && !Connection; i++) {
            UTcpipConnection *Other = (UTcpipConnection *)ClientConnections(i);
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
            Connection = new (UObject::GObjTransientPkg) UTcpipConnection(Socket, this, From, USOCK_Open, 0,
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
            FBlowfish *Slot = Connection->GetCipher(Key);
            BlowfishDecrypt(Slot, Buffer + 2, Length);
            Connection->ReceivedRawPacket(Buffer + 2, Length);
        }
        Connection->InVoiceAcc += Size - Length;

        if (VoiceSize > 0) {
            if (!ServerConnection) {
                RelayVoice(Voice, VoiceSize, Connection);
                for (INT i = 0; i < 8; i++) {
                    if (Connection->VoiceRecipients[i] && ((UVoiceListener *)Connection->VoiceRecipients[i])->VirtualSlot80()) {
                        UObject *Actor = (UObject *)Connection->Actor;
                        Actor->ProcessEvent(Actor->FindFunction(NAME_PlayerIsChatting), 0);
                        WriteVoice(Voice, VoiceSize);
                        break;
                    }
                }
            } else {
                WriteVoice(Voice, VoiceSize);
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
    Drivers[0].UTcpNetDriver::TickDispatch(Times[0]);
    Drivers[1].UTcpNetDriver::TickDispatch(Times[1]);
    Escape(&GMalloc);
    Escape(&UObject::GObjTransientPkg);
    Escape(&GEncryptionKeySources);
}
