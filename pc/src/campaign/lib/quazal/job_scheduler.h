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

class CallContextRegister;
class CallerStack;
class Scheduler;

// What the context's main object knows. Core.cpp names the class; its members' names are invented.
class Core : public RootObject {
public:
    static Core *GetInstance() { return (Core *)InstanceTable::GetInstance(InstanceControl::INDEX_CORE); }

    Scheduler *GetScheduler() const { return m_pScheduler; }
    CallContextRegister *GetCallContextRegister() const { return m_pCallContextRegister; }
    CallerStack *GetCallerStack() const { return m_pCallerStack; }

    static void BeginDispatch();                            // 0x4c1980
    static void EndDispatch();                              // 0x4c1a10

private:
    unsigned int unk_00;            // +0x00
    unsigned int unk_04;            // +0x04
    Scheduler *m_pScheduler;        // +0x08
    CallContextRegister *m_pCallContextRegister;  // +0x0c
    unsigned int unk_10;            // +0x10
    CallerStack *m_pCallerStack;    // +0x14
};

// The threads that work for a scheduler. The names are invented.
class SchedulerThreads : public WorkerThreads {
public:
    SchedulerThreads() : m_pScheduler(0) {}                             // 0x48b690
    virtual void Work();                                                // 0x48e900

    void SetScheduler(Scheduler *scheduler) { m_pScheduler = scheduler; }   // 0x48b6d0

private:
    Scheduler *m_pScheduler;        // +0x20
};

#pragma pack(push, 4)

// Scheduler.cpp names the class and its log lines name GetTotalQueueSize. The other names are invented.
class Scheduler : public RootObject {
public:
    enum { FOREVER = 0xffffffff };

    Scheduler(SchedulerThreads *threads);                               // 0x48e910
    virtual ~Scheduler();                                               // 0x48e4e0

    static Scheduler *GetInstance()
    {
        Core *core = Core::GetInstance();
        if (core == 0) {
            return 0;
        }
        return core->GetScheduler();
    }

    // The lock of the current context's scheduler. The name is invented.
    static CriticalSection &GetDispatchLock() { return GetInstance()->m_dispatchLock; }

    unsigned int GetWorkerCount() const;                                // 0x48b6e0
    static CriticalSection *GetLock();                                  // 0x48b6f0
    bool MayRun(Job *job, const Time &due, const Time &now) const;      // 0x48b750
    void ReleaseJob(Job *job);                                          // 0x48b7a0
    unsigned int GetTimeLeft(Time deadline);                            // 0x48bef0
    unsigned int GetTotalQueueSize();                                   // 0x48bf70
    void UpdateBusyRatio();                                             // 0x48bfb0
    void NoteWorkEnd();                                                 // 0x48c090
    bool IsExpired(Time deadline);                                      // 0x48c7d0
    bool WaitForWork(unsigned int milliseconds);                        // 0x48ca70
    void Trace(unsigned int kinds);                                     // 0x48cae0
    void WaitUntilIdle();                                               // 0x48cc40
    bool IsDispatching();                                               // 0x48cd00
    static bool IsWorkedByOthers();                                     // 0x48cf70
    void RemoveCurrentThread();                                         // 0x48cff0
    void RemovePeriodicJob(Job *job);                                   // 0x48d040
    Job *TakeReadyJob();                                                // 0x48d180
    void ReleaseJobs();                                                 // 0x48d210
    void ClearQueues();                                                 // 0x48d2d0
    bool Remove(Job *job);                                              // 0x48da50
    void Queue(Job *job, bool first);                                   // 0x48dd30
    bool MoveDueJobs();                                                 // 0x48de20
    void RunJob(Job *job, const Time &now);                             // 0x48e090
    void AddCurrentThread();                                            // 0x48e150
    void AddPeriodicJob(Job *job);                                      // 0x48e1c0
    void RunPeriodicJobs(const Time &now);                              // 0x48e280
    void RunJobs(Time deadline);                                        // 0x48e2c0
    static void RunPeriodicJobsOfContext();                             // 0x48e340
    static void RunAllPeriodicJobs();                                   // 0x48e390
    void Dispatch(unsigned int milliseconds, bool once);                // 0x48e640
    static void DispatchContext(unsigned int milliseconds);             // 0x48e7e0
    static void DispatchAll(unsigned int milliseconds);                 // 0x48e8a0

private:
    typedef std::multimap<Time, Job *, std::less<Time>, MemAllocator<std::pair<const Time, Job *> > > JobMap;

    SchedulerThreads *m_pThreads;       // +0x04
    EventHandler m_events;              // +0x08
    Event *m_pWakeUp;                   // +0x1c: signaled when a job has been queued
    CriticalSection m_dispatchLock;     // +0x20
    CriticalSection m_queueLock;        // +0x24
    List<Job *> m_ready;                // +0x28
    List<Job *> m_suspended;            // +0x38
    JobMap m_waiting;                   // +0x48: by the time when they may run
    bool m_bAskJobs;                    // +0x54: a waiting job may say that it is ready
    CriticalSection m_dispatcherLock;   // +0x58
    List<unsigned int> m_dispatchers;   // +0x5c: numbers of the threads that dispatch jobs
    List<Job *> m_periodic;             // +0x6c: run in every round
    WaterMark m_jobCount;               // +0x7c
    WaterMark m_busyRatio;              // +0xa0: percent
    Time m_workStart;                   // +0xc4
    Time m_workEnd;                     // +0xcc

    static CriticalSection s_lock;      // 0x1131a694
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOB_SCHEDULER_H
