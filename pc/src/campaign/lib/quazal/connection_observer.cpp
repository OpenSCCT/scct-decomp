// connection_observer.cpp -- what a connection manager hears, before it does anything with it
#include "connection_manager_base.h"

namespace Quazal {

// ConnectionObserver::ConnectionObserver -- nothing to set up. The name is invented.
ConnectionObserver::ConnectionObserver()
{
}

// ConnectionObserver::~ConnectionObserver -- nothing to take down. The name is invented.
ConnectionObserver::~ConnectionObserver()
{
}

// ConnectionObserver::unk_slot_1 -- does nothing here. What it stands for is not known.
void ConnectionObserver::unk_slot_1(int, int, int)
{
}

// ConnectionObserver::unk_slot_2 -- does nothing here. What it stands for is not known.
void ConnectionObserver::unk_slot_2(int, int, int)
{
}

// ConnectionObserver::unk_slot_3 -- does nothing here. What it stands for is not known.
void ConnectionObserver::unk_slot_3(int, int)
{
}

// ConnectionObserver::OnConnectionRequest -- refuses every station. The name is invented.
bool ConnectionObserver::OnConnectionRequest(int, int, Buffer *, EndPoint *)
{
    return false;
}

} // namespace Quazal
