// station_manager.h -- what is known about the other stations
#ifndef CAMPAIGN_QUAZAL_STATION_MANAGER_H
#define CAMPAIGN_QUAZAL_STATION_MANAGER_H

#include "object_operation.h"

namespace Quazal {

class Job;

// One station and the operations that wait for it. The names are invented.
class StationEntry {
public:
    void AddJob(Job *job);                                                              // 0x4bb520
    void AddOperation(Operation *operation);                                            // 0x4bb5f0
};

// StationManager.cpp names the class. The members' names are invented.
class StationManager {
public:
    enum State { STATE_JOINED = 0, STATE_LEFT = 1, STATE_JOINING = 2 };

    static StationManager *GetInstance();                                             // 0x4af690

    // GetMaster, ForgetMaster -- the station that looks after the session. The names are invented.
    DOHandle GetMaster() const { return m_master; }
    void ForgetMaster();                                                                // 0x4ae480

    void EndOperations(DOHandle station, bool lost);                                    // 0x4af7e0: invented name
    void NoteFault(DOHandle station);                                                   // 0x4b0740: invented name
    void OnStationRemoved(Station *station);                                            // 0x4b0990: invented name

    StationEntry *Find(DOHandle station);                                               // 0x4af9d0
    void WriteStations(Message *message);                                               // 0x4af890: invented name
    bool ReadStations(Message *message);                                                // 0x4b1670: invented name
    void unk_4ae4d0(StationRef *, DOHandle);                                            // 0x4ae4d0: does nothing
    State GetState(DOHandle station);                                                   // 0x4b0a50

private:
    unsigned int unk_00[12];        // +0x00
    DOHandle m_master;              // +0x30
    unsigned int unk_34;            // +0x34
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STATION_MANAGER_H
