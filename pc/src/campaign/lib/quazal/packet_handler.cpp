// packet_handler.cpp -- what takes the packets of the transport layer
#include "packet_handler.h"

namespace Quazal {

// PacketHandler::PacketHandler -- has nothing to do.
PacketHandler::PacketHandler()
{
}

// PacketHandler::~PacketHandler -- has nothing to do.
PacketHandler::~PacketHandler()
{
}

// PacketHandler::Receive -- does nothing here. The name is invented.
void PacketHandler::Receive(EndPoint *, Buffer *)
{
}

// PacketHandler::OnFault -- does nothing here. The name is a guess.
void PacketHandler::OnFault(EndPoint *, int)
{
}

// PacketHandler::OnConnected -- does nothing here. The name is a guess.
void PacketHandler::OnConnected(EndPoint *)
{
}

// PacketHandler::OnDisconnected -- does nothing here. The name is a guess.
void PacketHandler::OnDisconnected(EndPoint *)
{
}

} // namespace Quazal
