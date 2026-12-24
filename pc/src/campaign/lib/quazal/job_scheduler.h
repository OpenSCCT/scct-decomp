// job_scheduler.h -- decides which job runs next, from Scheduler.cpp
#ifndef CAMPAIGN_QUAZAL_JOB_SCHEDULER_H
#define CAMPAIGN_QUAZAL_JOB_SCHEDULER_H

#include <map>

#include "event_handler.h"
#include "instance_table.h"
#include "job_base.h"
#include "water_mark.h"
#include "worker_thread_pool.h"

namespace Quazal {

class Scheduler;

// What the context's main object knows. Core.cpp names the class; its members' names are invented.
class Core : public RootObject {
public:
    static Core *GetInstance() { return (Core *)InstanceTable::GetInstance(InstanceControl::INDEX_CORE); }

    Scheduler *GetScheduler() const { return m_pScheduler; }

    static void BeginDispatch();                            // 0x4c1980
    static void EndDispatch();                              // 0x4c1a10

private:
    unsigned int unk_00;            // +0x00
    unsigned int unk_04;            // +0x04
    Scheduler *m_pScheduler;        // +0x08
};

// The threads that work for a scheduler. The names are invented.
class SchedulerThreads : public WorkerThreads {
public:
    SchedulerThreads() : m_pScheduler(0) {}                 // 0x48b690
    virtual void Work();                                    // 0x48e900

    Scheduler *m_pScheduler;        // +0x20
};

#pragma pack(push, 4)

// Scheduler.cpp names the class and its log lines name GetTotalQueueSize. The other names are invented.
class Scheduler : public RootObject {
public:
    enum { FOREVER = 0xffffffff };

    Scheduler(SchedulerThreads *threads);                   // 0x48e910
    virtual ~Scheduler();                                   // 0x48e4e0

    static Scheduler *GetInstance()
    {
        Core *core = Core::GetInstance();
        if (core == 0) {
            return 0;
        }
        return core->GetScheduler();
    }

    unsigned int GetWorkerCount() const;                    // 0x48b6e0
    bool MayRun(Job *job) const;                            // 0x48b750
    static void ReleaseJob(Job *job);                       // 0x48b7a0
    static unsigned int GetTimeLeft(Time deadline);         // 0x48bef0
    unsigned int GetTotalQueueSize() const;                 // 0x48bf70
    void UpdateBusyRatio();                                 // 0x48bfb0
    bool WaitForWork(unsigned int milliseconds);            // 0x48ca70
    void Trace(unsigned int kinds);                         // 0x48cae0
    bool WaitUntilIdle(unsigned int milliseconds);          // 0x48cc40
    bool IsDispatching();                                   // 0x48cd00
    static bool IsWorkedByOthers();                         // 0x48cf70
    void RemoveCurrentThread();                             // 0x48cff0
    Job *TakeReadyJob();                                    // 0x48d180
    void ReleaseJobs();                                     // 0x48d210
    void ClearQueues();                                     // 0x48d2d0
    bool Remove(Job *job);                                  // 0x48da50
    void Queue(Job *job, bool first);                       // 0x48dd30
    bool MoveDueJobs();                                     // 0x48de20
    void RunJob(Job *job);                                  // 0x48e090
    void AddCurrentThread();                                // 0x48e150
    void Dispatch(unsigned int milliseconds, bool once);    // 0x48e640
    static void DispatchCurrent(unsigned int milliseconds); // 0x48e7e0
    static void DispatchAll(unsigned int milliseconds);     // 0x48e8a0

private:
    typedef std::list<Job *, MemAllocator<Job *> > JobList;

    SchedulerThreads *m_pThreads;   // +0x04
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOB_SCHEDULER_H
