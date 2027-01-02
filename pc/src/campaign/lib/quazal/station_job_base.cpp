// station_job_base.cpp -- what the jobs that connect and disconnect a station have in common
#include "do_class.h"
#include "duplicated_object.h"
#include "step_job.h"

namespace Quazal {

class Station;

// VIEW: part of StationClass, to be joined with station_definition.h
class StationClass {
public:
    static unsigned int s_id;
};

class StationJob;

// VIEW: part of StationManager, to be joined with station_manager.h
class StationManager {
public:
    static StationManager *GetInstance();                                               // 0x4af690

    void OnJobDone(StationJob *job);                                                    // 0x4b00e0: invented name
};

#pragma pack(push, 4)

// VIEW: all of StationJob, to be joined with station_jobs.h
// The names are invented.
class StationJob : public StepSequenceJob {
public:
    StationJob(const String &name, DOHandle station);                                   // 0x4dbf10
    virtual ~StationJob();                                                              // slot 0: 0x4dbf50
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4dbf00
    virtual int GetKind() const = 0;                                                    // slot 9
    virtual int GetStationState() const = 0;                                            // slot 10

    void Report();                                                                      // 0x4dbee0

protected:
    bool m_bCancelled;              // +0x78
    DORefOf<Station, StationClass> m_station;   // +0x7c
    bool m_bReported;               // +0x88: the manager knows that the job is over
};

#pragma pack(pop)

// StationJob::Report -- tells the manager that the job is over. The name is invented.
void StationJob::Report()
{
    StationManager::GetInstance()->OnJobDone(this);
    m_bReported = true;
}

// StationJob::Trace -- nothing of its own. The name is invented.
void StationJob::Trace(unsigned int kinds) const
{
    StepSequenceJob::Trace(kinds);
}

// StationJob::StationJob -- a job for one station.
StationJob::StationJob(const String &name, DOHandle station)
    : StepSequenceJob(name), m_station(station)
{
    m_bCancelled = false;
    m_bReported = false;
    SetTraceKinds(0x4000);
}

// StationJob::~StationJob -- tells the manager when that has not been done.
StationJob::~StationJob()
{
    if (!m_bReported) {
        StationManager::GetInstance()->OnJobDone(this);
    }
}

} // namespace Quazal
