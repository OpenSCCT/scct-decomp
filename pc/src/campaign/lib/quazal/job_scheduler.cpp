// job_scheduler.cpp -- decides which job runs next, from Scheduler.cpp
#include <algorithm>

#include "job_scheduler.h"
#include "log.h"
#include "timeout.h"

namespace Quazal {

// Scheduler::GetWorkerCount -- the number of threads that work for the scheduler. The name is invented.
unsigned int Scheduler::GetWorkerCount() const
{
    return m_pThreads->GetThreadCount();
}

// Scheduler::GetLock -- the lock of all schedulers. The name is invented.
CriticalSection *Scheduler::GetLock()
{
    return &s_lock;
}

// Scheduler::MayRun -- whether a waiting job may run now. The name is invented.
bool Scheduler::MayRun(Job *job, const Time &due, const Time &now) const
{
    if ((m_bAskJobs && job->IsReady()) || job->GetState() == Job::Complete) {
        return true;
    }
    return due <= now;
}

// Scheduler::ReleaseJob -- gives a job back in the job's own context. The name is invented.
void Scheduler::ReleaseJob(Job *job)
{
    unsigned int previous = Context::GetCurrent();
    Context::SetCurrent(job->GetContext());
    job->ReleaseReference();
    Context::SetCurrent(previous);
}

// Scheduler::GetTimeLeft -- the milliseconds until a time, or FOREVER for the time 0. The name is invented.
unsigned int Scheduler::GetTimeLeft(Time deadline)
{
    if (deadline == Time(0)) {
        return FOREVER;
    }
    Time now = Clock::GetNow();
    if (now >= deadline) {
        return 0;
    }
    return (unsigned int)(deadline - now);
}

// Scheduler::GetTotalQueueSize -- the number of jobs that wait or are ready. The text of a limit names the function.
unsigned int Scheduler::GetTotalQueueSize()
{
    ScopedLock lock(m_queueLock);
    return m_waiting.size() + m_ready.size();
}

// Scheduler::UpdateBusyRatio -- the share of the time that went into jobs since the last round. Invented name.
void Scheduler::UpdateBusyRatio()
{
    Time now = Clock::GetNow();
    if (m_workStart > Time(0) && m_workEnd > Time(0)) {
        int busy = (int)(m_workEnd - m_workStart);
        int total = busy + (int)(now - m_workEnd);
        if (total > 0) {
            m_busyRatio.Set((m_busyRatio.GetCurrent() * 9 + busy * 100 / total) / 10);
        }
    }
    m_workStart = now;
}

// Scheduler::NoteWorkEnd -- keeps the time when a round is over. The name is invented.
void Scheduler::NoteWorkEnd()
{
    m_workEnd = Clock::GetNow();
}

// Scheduler::IsExpired -- whether a time has passed. The name is invented.
bool Scheduler::IsExpired(Time deadline)
{
    return GetTimeLeft(deadline) == 0;
}

// Scheduler::WaitForWork -- sleeps until a job is queued or the first waiting job is due. The name is invented.
bool Scheduler::WaitForWork(unsigned int milliseconds)
{
    {
        ScopedLock lock(m_queueLock);
        if (m_waiting.size() != 0) {
            unsigned int left = GetTimeLeft((*m_waiting.begin()).first);
            if (left < milliseconds) {
                milliseconds = left;
            }
        }
    }
    Event *event = 0;
    return m_events.Wait(milliseconds, &event);
}

// Scheduler::Trace -- shows the jobs of the three queues. The name is invented.
void Scheduler::Trace(unsigned int kinds)
{
    ScopedLock dispatchLock(m_dispatchLock);
    ScopedLock queueLock(m_queueLock);
    {
        TraceIndent indent(2);
        JobMap::iterator i = m_waiting.begin();
        while (i != m_waiting.end()) {
            {
                TraceIndent jobIndent(1);
                (*i).second->Trace(kinds);
            }
            ++i;
        }
    }
    {
        TraceIndent indent(2);
        for (List<Job *>::iterator i = m_ready.begin(); i != m_ready.end(); ++i) {
            (*i)->Trace(kinds);
        }
    }
    {
        TraceIndent indent(2);
        for (List<Job *>::iterator i = m_suspended.begin(); i != m_suspended.end(); ++i) {
            (*i)->Trace(kinds);
        }
    }
}

// Scheduler::WaitUntilIdle -- waits until the queues are empty and shows the jobs that are left. Invented name.
void Scheduler::WaitUntilIdle()
{
    Timeout timeout(100, 30000);
    timeout.FailWhenExceeded();
    while (GetTotalQueueSize() > 0 && timeout.Wait(L"Scheduler.cpp", 0x204, L"GetTotalQueueSize()>0")) {
    }
    if (GetTotalQueueSize() > 0) {
        Trace(1);
    }
}

// Scheduler::IsDispatching -- whether the calling thread dispatches jobs. The name is invented.
bool Scheduler::IsDispatching()
{
    ScopedLock lock(m_dispatcherLock);
    unsigned int thread = GetCurrentThreadNumber();
    for (List<unsigned int>::iterator i = m_dispatchers.begin(); i != m_dispatchers.end(); ++i) {
        if (*i == thread) {
            return true;
        }
    }
    return false;
}

// Scheduler::IsWorkedByOthers -- whether threads other than the calling one run the jobs. The name is invented.
bool Scheduler::IsWorkedByOthers()
{
    if (GetInstance()->GetWorkerCount() == 0) {
        return false;
    }
    return GetInstance()->IsDispatching() ? false : true;
}

// Scheduler::RemoveCurrentThread -- the calling thread no longer dispatches jobs. The name is invented.
void Scheduler::RemoveCurrentThread()
{
    ScopedLock lock(m_dispatcherLock);
    m_dispatchers.remove(GetCurrentThreadNumber());
}

// Scheduler::RemovePeriodicJob -- takes back what AddPeriodicJob did. The name is invented.
void Scheduler::RemovePeriodicJob(Job *job)
{
    m_periodic.remove(job);
    job->ReleaseReference();
}

// Scheduler::TakeReadyJob -- takes the first ready job, or gives 0. The name is invented.
Job *Scheduler::TakeReadyJob()
{
    ScopedLock lock(m_queueLock);
    if (m_ready.size() != 0) {
        Job *job = m_ready.front();
        m_ready.pop_front();
        m_jobCount.Decrease(1);
        return job;
    }
    return 0;
}

// Scheduler::ReleaseJobs -- gives every job back. The name is invented.
void Scheduler::ReleaseJobs()
{
    m_waiting.clear();
    List<Job *>::iterator i = m_suspended.begin();
    while (i != m_suspended.end()) {
        ReleaseJob(*i);
        i++;
    }
    m_suspended.clear();
    Job *job = TakeReadyJob();
    while (job != 0) {
        ReleaseJob(job);
        job = TakeReadyJob();
    }
}

// Scheduler::ClearQueues -- forgets every job. The name is invented.
void Scheduler::ClearQueues()
{
    m_ready.clear();
    m_suspended.clear();
    m_waiting.clear();
}

// Scheduler::Remove -- takes a job out of its queue and gives it back. The name is invented.
bool Scheduler::Remove(Job *job)
{
    ScopedLock lock(m_queueLock);
    JobMap::iterator waiting = m_waiting.begin();
    while (waiting != m_waiting.end()) {
        if ((*waiting).second == job) {
            break;
        }
        ++waiting;
    }
    if (waiting != m_waiting.end()) {
        m_waiting.erase(waiting);
        m_jobCount.Decrease(1);
        ReleaseJob(job);
        m_pWakeUp->Signal();
        return true;
    }
    List<Job *>::iterator ready = std::find(m_ready.begin(), m_ready.end(), job);
    if (ready != m_ready.end()) {
        m_ready.erase(ready);
        m_jobCount.Decrease(1);
        ReleaseJob(job);
        return true;
    }
    List<Job *>::iterator suspended = std::find(m_suspended.begin(), m_suspended.end(), job);
    if (suspended != m_suspended.end()) {
        m_suspended.erase(suspended);
        m_jobCount.Decrease(1);
        ReleaseJob(job);
        return true;
    }
    return false;
}

// Scheduler::Queue -- puts a job into the queue for its state. The name is invented.
void Scheduler::Queue(Job *job, bool first)
{
    ScopedLock lock(m_queueLock);
    m_jobCount.Increase(1);
    switch (job->GetState()) {
    case Job::Waiting:
        {
            Time due = Clock::GetNow() + (int)job->GetDelay();
            m_waiting.insert(std::pair<const Time, Job *>(due, job));
        }
        break;
    case Job::Suspended:
        if (!first) {
            m_suspended.push_back(job);
        } else {
            m_suspended.push_front(job);
        }
        break;
    case Job::Ready:
        if (!first) {
            m_ready.push_back(job);
        } else {
            m_ready.push_front(job);
        }
        break;
    }
    m_pWakeUp->Signal();
}

// Scheduler::MoveDueJobs -- puts the jobs that may run now into the ready queue. The name is invented.
bool Scheduler::MoveDueJobs()
{
    ScopedLock dispatchLock(m_dispatchLock);
    ScopedLock queueLock(m_queueLock);
    bool moved = false;
    Time now = Clock::GetNow();
    while (m_waiting.size() != 0) {
        JobMap::iterator first = m_waiting.begin();
        if (!MayRun((*first).second, (*first).first, now)) {
            break;
        }
        Job *job = (*m_waiting.begin()).second;
        m_waiting.erase(m_waiting.begin());
        m_jobCount.Decrease(1);
        if (job->GetState() == Job::Waiting) {
            job->SetState(Job::Ready);
            Queue(job, false);
            moved = true;
        } else {
            ReleaseJob(job);
        }
    }
    List<Job *>::iterator i = m_suspended.begin();
    while (i != m_suspended.end()) {
        Job::State state = (*i)->GetState();
        if (state == Job::Suspended) {
            unsigned int previous = Context::GetCurrent();
            Context::SetCurrent((*i)->GetContext());
            (*i)->CheckResume();
            state = (*i)->GetState();
            Context::SetCurrent(previous);
        }
        switch (state) {
        case Job::Suspended:
            ++i;
            break;
        case Job::Ready:
            Queue(*i, false);
            moved = true;
            i = m_suspended.erase(i);
            m_jobCount.Decrease(1);
            break;
        case Job::Complete:
            ReleaseJob(*i);
            i = m_suspended.erase(i);
            m_jobCount.Decrease(1);
            break;
        }
    }
    return moved;
}

// Scheduler::RunJob -- runs a job in its own context and queues it again until it is complete. Invented name.
void Scheduler::RunJob(Job *job, const Time &now)
{
    unsigned int previous = Context::GetCurrent();
    Context::SetCurrent(job->GetContext());
    if (Log::GetTraceLog()->IsTraced(Log::TRACE_JOBS)) {
        TraceIndent indent(2);
        job->Trace(Log::TRACE_JOBS);
    }
    if (job->GetState() == Job::Ready) {
        job->SetState(Job::Running);
        job->Run(now);
        if (Log::GetTraceLog()->IsTraced(Log::TRACE_JOBS)) {
            TraceIndent indent(2);
        }
    }
    if (job->GetState() != Job::Complete) {
        Queue(job, false);
    } else {
        job->ReleaseReference();
    }
    Context::SetCurrent(previous);
}

// Scheduler::AddCurrentThread -- the calling thread dispatches jobs from now on. The name is invented.
void Scheduler::AddCurrentThread()
{
    ScopedLock lock(m_dispatcherLock);
    m_dispatchers.push_back(GetCurrentThreadNumber());
}

// Scheduler::AddPeriodicJob -- adds a job that runs in every round. The name is invented.
void Scheduler::AddPeriodicJob(Job *job)
{
    m_periodic.push_back(job);
}

// Scheduler::RunPeriodicJobs -- runs the jobs that run in every round. The name is invented.
void Scheduler::RunPeriodicJobs(const Time &now)
{
    for (List<Job *>::iterator i = m_periodic.begin(); i != m_periodic.end(); ++i) {
        Job *job = *i;
        job->AddReference();
        job->SetState(Job::Ready);
        RunJob(job, now);
    }
}

// Scheduler::RunJobs -- runs ready jobs until there are none or the time is over. The name is invented.
void Scheduler::RunJobs(Time deadline)
{
    bool more = true;
    MoveDueJobs();
    do {
        ScopedLock lock(m_dispatchLock);
        Job *job = TakeReadyJob();
        if (job != 0) {
            RunJob(job, deadline);
        } else if (!MoveDueJobs()) {
            more = false;
        }
        if (GetTimeLeft(deadline) == 0) {
            more = false;
        }
    } while (more);
}

// Scheduler::RunPeriodicJobsOfContext -- for the scheduler of the current context, if no thread works for it.
// The name is invented.
void Scheduler::RunPeriodicJobsOfContext()
{
    Scheduler *scheduler = GetInstance();
    if (scheduler != 0 && scheduler->GetWorkerCount() == 0) {
        scheduler->RunPeriodicJobs(Time(0));
    }
}

// Scheduler::RunAllPeriodicJobs -- for the schedulers of all contexts. The name is invented.
void Scheduler::RunAllPeriodicJobs()
{
    if (!Context::g_bSeveral) {
        RunPeriodicJobsOfContext();
        return;
    }
    unsigned int previous = Context::GetCurrent();
    unsigned int highest = Context::GetHighest();
    for (unsigned int i = 0; i <= highest; i++) {
        if (Context::IsValid(i)) {
            Context::Switch(i);
            RunPeriodicJobsOfContext();
        }
    }
    Context::Switch(previous);
}

// Scheduler::~Scheduler -- stops the threads and gives the periodic jobs back. Scheduler.cpp names the class.
Scheduler::~Scheduler()
{
    while (m_periodic.size() != 0) {
        RemovePeriodicJob(m_periodic.front());
    }
    m_pThreads->Stop();
    delete m_pThreads;
    m_events.ReleaseEvent(m_pWakeUp);
}

// Scheduler::Dispatch -- runs jobs for some time, or for one round. The name is invented.
void Scheduler::Dispatch(unsigned int milliseconds, bool once)
{
    Time deadline = milliseconds == FOREVER ? Time(0) : Clock::GetNow() + (int)milliseconds;
    AddCurrentThread();
    RunPeriodicJobs(deadline);
    do {
        bool alone = m_dispatchers.size() == 1;
        if (alone) {
            UpdateBusyRatio();
        }
        RunJobs(deadline);
        if (alone) {
            NoteWorkEnd();
        }
        if (once) {
            break;
        }
        unsigned int left = GetTimeLeft(deadline);
        if (left <= 0) {
            break;
        }
        WaitForWork(left);
    } while (GetTimeLeft(deadline) != 0);
    if (GetTimeLeft(deadline) != 0) {
        RunPeriodicJobs(deadline);
    }
    RemoveCurrentThread();
}

// Scheduler::DispatchContext -- one round for the current context, if no thread works for it. Invented name.
void Scheduler::DispatchContext(unsigned int milliseconds)
{
    Scheduler *scheduler;
    {
        ScopedLock lock(s_lock);
        if (!Context::IsValid(Context::GetCurrent())) {
            return;
        }
        scheduler = GetInstance();
        if (scheduler == 0 || scheduler->GetWorkerCount() > 0 || scheduler->GetWorkerCount() > 0) {
            return;
        }
        Core::BeginDispatch();
    }
    scheduler->Dispatch(milliseconds, true);
    Core::EndDispatch();
}

// Scheduler::DispatchAll -- one round for every context. The name is invented.
void Scheduler::DispatchAll(unsigned int milliseconds)
{
    if (!Context::g_bSeveral) {
        DispatchContext(milliseconds);
        return;
    }
    unsigned int previous = Context::GetCurrent();
    unsigned int highest = Context::GetHighest();
    for (unsigned int i = 0; i <= highest; i++) {
        if (Context::IsValid(i)) {
            Context::Switch(i);
            DispatchContext(milliseconds);
        }
    }
    Context::Switch(previous);
}

// SchedulerThreads::Work -- one round of a thread. The name is invented.
void SchedulerThreads::Work()
{
    m_pScheduler->Dispatch(100, false);
}

// Scheduler::Scheduler -- works with the given threads, or with a group of its own. Scheduler.cpp names the class.
Scheduler::Scheduler(SchedulerThreads *threads)
    : m_events(1), m_jobCount(L"Scheduler Jobs", 60000), m_busyRatio(L"Scheduler Busy Ratio", 60000)
{
    m_workStart = 0;
    m_workEnd = 0;
    m_bAskJobs = false;
    m_pWakeUp = m_events.CreateEvent(0, 0);
    if (threads != 0) {
        m_pThreads = threads;
    } else {
        m_pThreads = new (L"Scheduler.cpp", 0x3b) SchedulerThreads;
    }
    m_pThreads->SetScheduler(this);
}

} // namespace Quazal
