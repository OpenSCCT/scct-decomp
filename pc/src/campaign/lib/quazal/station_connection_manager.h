// station_connection_manager.h -- the connections between the stations of a session, from StationConnectionManager.cpp
#ifndef CAMPAIGN_QUAZAL_STATION_CONNECTION_MANAGER_H
#define CAMPAIGN_QUAZAL_STATION_CONNECTION_MANAGER_H

#include "connection_manager_base.h"
#include "do_handle.h"

namespace Quazal {

// StationConnectionManager.cpp names the class. The members' names are invented.
class StationConnectionManager : public ConnectionManager {
public:
    StationConnectionManager(Protocol *protocol);                                       // 0x4db9d0
    virtual ~StationConnectionManager();                                                // slot 0: 0x4db9f0
    virtual void unk_slot_1(int first, int second, int third);                          // slot 1: 0x4dbbd0
    virtual bool AcceptRequest(int, int, Buffer *request, EndPoint *endPoint);          // slot 5: 0x4dba60

    static StationConnectionManager *GetInstance();                                     // 0x4dbbb0
    DOHandle FindRelay(DOHandle station);                                               // 0x4dbc00
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STATION_CONNECTION_MANAGER_H
