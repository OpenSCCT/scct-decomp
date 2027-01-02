// online_client_addresses.cpp -- how the two players of a session find each other through a router
//
// All names are invented.
#include "online_client_callbacks.h"

// What the address service answers when it does not know the socket yet.
enum { ADDRESS_ANSWER_Unknown = 0x80005004 };

// Unk_10962660: gives the socket of the session.
SOCKET Unk_10962660();

// COnlineClient::SendPacket: sends a packet from the socket of the session.
void COnlineClient::SendPacket(BYTE Handle, const INT *Context, const void *Data, INT Size,
                               const UbiMappedAddress *Address)
{
    SOCKET Socket = Unk_10962660();
    if (Socket) {
        sockaddr_in To;
        To.sin_family = AF_INET;
        To.sin_addr.s_addr = htonl(Address->Address);
        To.sin_port = htons(Address->Port);
        sendto(Socket, (const char *)Data, Size, 0, (sockaddr *)&To, sizeof(To));
    }
}

// COnlineClient::ReceiveAddress: takes the outside address of the socket. Without an answer the
// address of the computer itself stands in for it.
void COnlineClient::ReceiveAddress(BYTE Handle, INT Result, const INT *Context,
                                   const UbiMappedAddress *Address)
{
    if (Result < 0) {
        if (!OwnAddress.Address) {
            char LocalAddress[0x81];
            char Broadcast[0x81];
            if (GetLocalAddress(LocalAddress, Broadcast, 1, 0)
                || GetLocalAddress(LocalAddress, Broadcast, 2, 0)) {
                OwnAddress.Address = ntohl(inet_addr(LocalAddress));
            }
        }
        if ((Result & 0x8000ffff) == ADDRESS_ANSWER_Unknown) {
            if (GAddressRetries < 3) {
                BYTE NewHandle;
                RequestSocketAddress(&NewHandle, OnAddressSend, 0, OnAddressAnswer, 0);
                GAddressRetries++;
            } else {
                StopAddressThread();
                AddressState = ADDRESS_Off;
            }
        }
    } else {
        OwnAddress.Address = Address->Address;
        OwnAddress.Port = Address->Port;
    }
}

// COnlineClient::GreetPeer: sends a word to the other player. It opens the way through the router.
bool COnlineClient::GreetPeer()
{
    if (!Room.RoomId) {
        return false;
    }
    DWORD Address = bHosting ? htonl(GuestAddress) : inet_addr(Room.Match.HostAddress);
    if (!Address || Address == INADDR_NONE) {
        return false;
    }

    UbiMappedAddress Peer;
    Peer.Address = ntohl(Address);
    Peer.Port = UBI_PORT_HOST;
    char Greeting[] = "THIRDECHELON";
    SendPacket(0, 0, Greeting, sizeof(Greeting), &Peer);
    Peer.Port = UBI_PORT_HOST_SECOND;
    SendPacket(0, 0, Greeting, sizeof(Greeting), &Peer);
    return true;
}

// COnlineClient::GetAddress: the address under which other players reach this one.
bool COnlineClient::GetAddress(char *Address, _WORD *Port)
{
    if (OwnAddress.Address && OwnAddress.Address != INADDR_NONE) {
        in_addr Own;
        Own.s_addr = htonl(OwnAddress.Address);
        if (inet_ntoa(Own)) {
            strncpy(Address, inet_ntoa(Own), 0x80);
            *Port = OwnAddress.Port;
            return true;
        }
        return false;
    }
    return false;
}
