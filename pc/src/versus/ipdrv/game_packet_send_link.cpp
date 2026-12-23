// game_packet_send_link.cpp -- the raw packet functions, linked in as context
//
// The units are in ipdrv/game_packet_send.cpp, which retail built without /GS. This copy is for
// links that build every file with /GS: SendTo keeps the socket address in words, since its
// character array would add a cookie, and both functions keep retail's calling conventions. Never a
// unit of its own.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "../service/ubi_client.h"
#include "../ubi/ubi_globals.h"
#include "../core/windows_sockets.h"
#include "../service/gameservice_subsystem.h"

typedef unsigned int SOCKET;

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

#include "../engine/running_engine.h"

#define SEND_NO_DRIVER (-666)

// UNetDriver::SendTo: through a spare socket, or through the driver's when Spare is -1.
INT UNetDriver::SendTo(const void *Data, INT Size, DWORD Address, _WORD Port, INT Spare)
{
    DWORD Words[sizeof(sockaddr_in) / sizeof(DWORD)];
    sockaddr_in &To = *(sockaddr_in *)Words;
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
    if (unk_3923c0->Level)
        Driver = unk_3923c0->Level->NetDriver;
    if (!Driver && unk_3923c0->Entry)
        Driver = unk_3923c0->Entry->NetDriver;
    if (!Driver)
        Driver = ((UGameServiceSubsystem *)unk_3923c0->Matchmaking)->Client->AddressDriver;
    if (Driver)
        return Driver->SendTo(Data, Size, Address.s_addr, Port, Spare);
    return SEND_NO_DRIVER;
}
