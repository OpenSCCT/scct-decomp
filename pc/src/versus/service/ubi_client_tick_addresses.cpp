// ubi_client_tick_addresses.cpp -- the ubi.com client keeps the players' addresses open
//
// Class, method and variable names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client_addresses.h"

// Ticks until a player's next packet to the host.
static INT GHostPacketCountdown;

// The address as Windows sockets has it. Both forms are in network byte order.
static inline const in_addr &AsInAddr(const DWORD &Address)
{
    return *(const in_addr *)&Address;
}

// FUbiClient::TickAddressQueries: gives up queries after 15 seconds; then keeps addresses open.
void FUbiClient::TickAddressQueries()
{
    INT i = 0;
    if (bQueryingAddresses) {
        UnkFunc_10b6a7f0();
        if (NumQueries > 0) {
            if (time(0) - QueryTime > 15) {
                ResetAddressQueries();
                if (State == UBISTATE_Creating) {
                    ANSICHAR Address[0x81];
                    ANSICHAR Netmask[0x81];
                    if (!UnkFunc_10b6eae0(Address, Netmask, 1, 0))
                        UnkFunc_10b6eae0(Address, Netmask, 0, 0);
                    MatchInfo.HostAddress.Port = GListenPort;
                    MatchInfo.HostAddress.Address = inet_addr(Address);
                    strcpy(MatchInfo.HostAddress.Text, Address);
                    JoinLobbyToHost(WantedLobby);
                } else if (State == UBISTATE_Joining) {
                    if (!AuthorizeCDKey(0)) {
                        ResetAddressQueries();
                        Room.bValid = 0;
                        State = UBISTATE_None;
                        GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_GENERROR);
                    }
                }
            }
        } else if (Room.bValid) {
            if (State == UBISTATE_Hosting) {
                for (INT i = 0; i < Players.Num(); i++) {
                    for (INT j = 0; j < 3; j++) {
                        FUbiPlayerAddress *Address = &Players(i).Addresses[j];
                        if (Address->Address && Address->Port && Address->Countdown-- == 0) {
                            INT Packet[8];         // an FUbiHolePacket; the rest is not sent
                            Packet[0] = 'TAN';     // the bytes of "NAT"
                            Packet[1] = Room.LobbyId;
                            Packet[2] = Room.RoomId;
                            SendGamePacket(Packet, 3 * sizeof(INT), AsInAddr(Address->Address),
                                Address->Port, -1);
                            Address->Countdown = 200;
                        }
                    }
                }
            } else if (State == UBISTATE_Joined) {
                if (--GHostPacketCountdown == 0) {
                    GHostPacketCountdown = 200;
                    for (; i < 3; i++)
                        SendGamePacket("NAT", 4, AsInAddr(Room.HostAddress.Address),
                            Room.HostAddress.Port, i);
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_TickAddresses(FUbiClient *Client)
{
    Client[0].TickAddressQueries();
    Client[1].TickAddressQueries();
}
