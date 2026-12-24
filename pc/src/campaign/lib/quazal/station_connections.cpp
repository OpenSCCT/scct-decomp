// station_connections.cpp -- the connections of a station by the pair of their numbers
#include "station_connections.h"

template class std::map<__int64, Quazal::Connection *, std::less<__int64>,
    Quazal::MemAllocator<std::pair<const __int64, Quazal::Connection *> > >;

namespace Quazal {

// StationConnections::~StationConnections -- deletes the connections. The name is invented.
StationConnections::~StationConnections()
{
    while (m_connections.size() != 0) {
        delete (*m_connections.begin()).second;
        m_connections.erase(m_connections.begin());
    }
}

// StationConnections::Add -- keeps a connection under a pair of numbers. The name is invented.
void StationConnections::Add(unsigned int low, unsigned int high, Connection *connection)
{
    m_connections[((__int64)high << 32) | low] = connection;
}

} // namespace Quazal
