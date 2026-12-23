// versus_game_packet_send.cpp -- raw packets sent from the game's own sockets
//
// The packets go around the engine's connections. Names are ours.
#include "versus_build.h"
#include "versus_ubi_client.h"
#include "versus_ubi_globals.h"

typedef unsigned int SOCKET;

struct in_addr {
    DWORD s_addr;
};

struct sockaddr_in {
    short sin_family;
    _WORD sin_port;
    in_addr sin_addr;
    char sin_zero[8];
};

#define AF_INET 2

extern "C" int __stdcall sendto(SOCKET Socket, const char *Data, int Size, int Flags,
    const sockaddr_in *To, int ToSize);

// Sockets opened beside the driver's own.

class UNetDriver {
public:
    INT SendTo(const void *Data, INT Size, DWORD Address, _WORD Port, INT Spare);

    BYTE unk_0[0x524];
    SOCKET Socket;
};

class ULevel {
public:
    BYTE unk_0[0xec];
    UNetDriver *NetDriver;
};

// The object of the game that holds its levels; its class is not known.
struct UnkType_3923C0 {
    BYTE unk_0[0x40];
    UGameServiceSubsystem *GameService;
    BYTE unk_44[0x130 - 0x44];
    ULevel *unk_130;
    BYTE unk_134[0x138 - 0x134];
    ULevel *unk_138;
};
extern UnkType_3923C0 *unk_3923c0;

#define SEND_NO_DRIVER (-666)

// UNetDriver::SendTo: through a spare socket, or through the driver's when Spare is -1.
INT UNetDriver::SendTo(const void *Data, INT Size, DWORD Address, _WORD Port, INT Spare)
{
    sockaddr_in To;
    To.sin_family = AF_INET;
    To.sin_port = Port;
    To.sin_addr.s_addr = Address;
    if (Spare == -1)
        return sendto(Socket, (const char *)Data, Size, 0, &To, sizeof(To));
    return sendto(GSpareSockets[Spare], (const char *)Data, Size, 0, &To, sizeof(To));
}

// SendGamePacket: through the driver of whichever level has one, else through the client's.
INT SendGamePacket(const void *Data, INT Size, in_addr Address, _WORD Port, INT Spare)
{
    UNetDriver *Driver = 0;
    if (unk_3923c0->unk_130)
        Driver = unk_3923c0->unk_130->NetDriver;
    if (!Driver && unk_3923c0->unk_138)
        Driver = unk_3923c0->unk_138->NetDriver;
    if (!Driver)
        Driver = unk_3923c0->GameService->Client->AddressDriver;
    if (Driver)
        return Driver->SendTo(Data, Size, Address.s_addr, Port, Spare);
    return SEND_NO_DRIVER;
}

// Scaffolding for the link, not part of the unit.
void Driver_Packets(in_addr *Address, _WORD *Ports, INT *Values)
{
    Values[0] = SendGamePacket(Values, Values[1], Address[0], Ports[0], Values[2]);
    Values[1] = SendGamePacket(Values + 1, 4, Address[1], Ports[1], -1);
}
