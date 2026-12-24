// station_connections.h -- the connections of a station by the pair of their numbers
#ifndef CAMPAIGN_QUAZAL_STATION_CONNECTIONS_H
#define CAMPAIGN_QUAZAL_STATION_CONNECTIONS_H

#include <map>

#include "mem_allocator.h"

namespace Quazal {

// What the map owns: a class with a virtual destructor in its first slot. The name is invented.
class Connection {
public:
    virtual ~Connection();                                                  // slot 0
};

// The names are invented.
class StationConnections {
public:
    ~StationConnections();                                                  // 0x4ace70

    void Add(unsigned int low, unsigned int high, Connection *connection);  // 0x4acef0

private:
    typedef std::map<__int64, Connection *, std::less<__int64>,
        MemAllocator<std::pair<const __int64, Connection *> > > ConnectionMap;

    ConnectionMap m_connections;    // +0x00
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STATION_CONNECTIONS_H
