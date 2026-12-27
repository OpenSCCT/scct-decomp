// ubi_client_addresses.cpp -- how the ubi.com client learns the addresses players reach it at
//
// The address service answers a query sent from one of the game's sockets with the address and the
// port the packet came from. The room's host and the players then send each other packets, which
// keeps those addresses open in their routers. Class, method and variable names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client_addresses.h"
#include "gameservice_subsystem.h"

// FUbiClient::NotifyOnLineEvent
void FUbiClient::NotifyOnLineEvent(INT Event)
{
    Owner->NotifyOnLineEvent(Event);
}

// FUbiClient::StartAddressService: tries the listed servers until one takes the client.
BYTE FUbiClient::StartAddressService()
{
    if (Services & 1) {
        bQueryingAddresses = 1;
        return 1;
    }
    if (!bQueryingAddresses) {
        INT Count = NATServers.Num();
        for (INT i = 0; i < Count; i++) {
            INT Result = UbiAddressStart(&NATServers(i), 8879,
                appToAnsi(*Owner->Accounts(Owner->CurrentAccount).Name, 0), UBI_GAME_NAME, "1.0",
                    120);
            if (Result >= 0 || (Result & 0x8000ffff) == 0x80005000) {
                Services |= 1;
                bQueryingAddresses = 1;
                return 1;
            }
        }
    }
    return 0;
}

// FUbiClient::StopAddressService
void FUbiClient::StopAddressService()
{
    if (AddressDriver)
        AddressDriver = 0;
    ResetAddressQueries();
    if (Services & 1) {
        UbiAddressStop();
        Services &= ~1;
    }
}

// FUbiClient::QueryAddress: asks for the address of one of the game's sockets.
BYTE FUbiClient::QueryAddress(INT Slot, INT Lobby)
{
    WantedLobby = Lobby;
    if (StartAddressService()) {
        bQueryingAddresses = 1;
        if (State == UBISTATE_Creating)
            QueryRoom = 0;
        else
            QueryRoom = &Room;
        INT *Context = 0;
        for (INT i = 0; i < 4; i++) {
            if (QuerySlots[i] == Slot) {
                Context = &QuerySlots[i];
                break;
            }
        }
        if (UbiAddressRequest(&QueryHandles[Slot + 1], SendAddressPacket, Context, AddressAnswer,
            Context) >= 0) {
            QueryTime = time(0);
            NumQueries++;
            return 1;
        }
    }
    return 0;
}

// FUbiClient::AddressAnswered: takes the service's answer to a query, or its failure to give one.
void FUbiClient::AddressAnswered(BYTE Handle, INT Result, const INT *Slot,
    const FUbiMappedAddress *Address)
{
    if (!Slot)
        return;
    INT Index = *Slot;
    if (QueryHandles[Index + 1] != Handle)
        return;
    QueryHandles[Index + 1] = 0xff;
    NumQueries--;
    FUbiAddress *Answer;
    if (State == UBISTATE_Creating)
        Answer = &MatchInfo.HostAddress;
    else
        Answer = &QueriedAddresses[Index];
    if (Result >= 0) {
        QueryRetries[Index + 1] = 0;
        Answer->Port = htons(Address->Port);
        Answer->Address = htonl(Address->Address);
        in_addr Host;
        Host.s_addr = Answer->Address;
        strcpy(Answer->Text, inet_ntoa(Host));
        if (State == UBISTATE_Joining) {
            INT Local = FindLocalAddress(Index);
            if (Local >= 0) {
                ResetAddressQueries();
                strncpy(JoinAddress.Text, Room.LocalAddresses[Local].Text,
                    sizeof(JoinAddress.Text));
                JoinAddress.Port = ntohs(Room.LocalAddresses[Local].Port);
                OpenConnection(appFromAnsi(Room.LocalAddresses[Local].Text, 0),
                    ntohs(Room.LocalAddresses[Local].Port));
            }
            if (NumQueries != 0)
                return;
        }
    } else {
        if (QueryRetries[Index + 1] < 3) {
            QueryRetries[Index + 1]++;
            QueryAddress(Index, WantedLobby);
            return;
        }
        ResetAddressQueries();
    }
    if (State == UBISTATE_Creating) {
        JoinLobbyToHost(WantedLobby);
        return;
    }
    if (!AuthorizeCDKey(0)) {
        ResetAddressQueries();
        Room.bValid = 0;
        State = UBISTATE_None;
        GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_GENERROR);
    }
}

// FUbiClient::PacketReceived: moves the connection to the port the host's packets now come from.
void FUbiClient::PacketReceived(const FUbiHolePacket *Packet, INT Size, UNetConnection *Connection,
    const sockaddr_in *Sender)
{
    if (strncmp(Packet->Tag, "NAT", 4) == 0 && (State == UBISTATE_Hosting
        || State == UBISTATE_Joined) && State == UBISTATE_Joined
        && Size == sizeof(FUbiHolePacket) && Packet->LobbyId == Room.LobbyId
        && Packet->RoomId == Room.RoomId
            && ((UTcpipConnection *)Connection)->RemoteAddr.sin_addr.s_addr == Sender->sin_addr.s_addr
        && ((UTcpipConnection *)Connection)->RemoteAddr.sin_port != Sender->sin_port) {
        ((UTcpipConnection *)Connection)->RemoteAddr.sin_port = Sender->sin_port;
    }
}

// FUbiClient::FindLocalAddress: the host's own address on a network this machine is on too, or -1.
INT FUbiClient::FindLocalAddress(INT Slot)
{
    SOCKET Socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    DWORD Bytes;
    FInterfaceInfo Interfaces[20];
    WSAIoctl(Socket, SIO_GET_INTERFACE_LIST, 0, 0, Interfaces, sizeof(Interfaces), &Bytes, 0, 0);
    closesocket(Socket);
    INT Count = Bytes / sizeof(FInterfaceInfo);
    if (Room.HostAddress.Address != QueriedAddresses[Slot].Address)
        return -1;
    for (INT i = 0; i < Count; i++) {
        DWORD Netmask = Interfaces[i].Netmask.sin_addr.s_addr;
        DWORD Address = Interfaces[i].Address.sin_addr.s_addr;
        if (Address != inet_addr("127.0.0.1")) {
            for (INT Local = 0; Local < 3; Local++) {
                if ((Room.LocalAddresses[Local].Address & Netmask) == (Address & Netmask))
                    return Local;
            }
        }
    }
    return -1;
}

// Scaffolding for the link, not part of the unit.
void Driver_Addresses(FUbiClient *Client, INT *Values, FUbiMappedAddress *Address)
{
    Values[0] = Client->StartAddressService();
    Values[1] = Client[1].StartAddressService();
    Client->StopAddressService();
    Client[1].StopAddressService();
    Values[2] = Client->QueryAddress(Values[3], Values[4]);
    Values[2] = Client[1].QueryAddress(Values[5], Values[6]);
    Client[0].AddressAnswered(Values[7], Values[8], Values, Address);
    Client[1].AddressAnswered(Values[6], Values[7], Values + 1, Address + 1);
    Client[0].NotifyOnLineEvent(Values[3]);
}
void Driver_Packets(FUbiClient *Client, INT *Values, FUbiHolePacket *Packet,
    UNetConnection *Connection,
    sockaddr_in *Sender)
{
    Client[0].PacketReceived(Packet, Values[0], Connection, Sender);
    Client[1].PacketReceived(Packet + 1, Values[1], Connection + 1, Sender + 1);
}
