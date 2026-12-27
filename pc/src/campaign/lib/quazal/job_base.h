// job_base.h -- a piece of work for the scheduler, from Job.cpp
#ifndef CAMPAIGN_QUAZAL_JOB_BASE_H
#define CAMPAIGN_QUAZAL_JOB_BASE_H

#include "performance_profile.h"
#include "reference_counted.h"

namespace Quazal {

#pragma pack(push, 4)

// Is told when a job is complete. The names are invented.
class JobCompletionHandler : public RootObject {
public:
    virtual ~JobCompletionHandler() {}
    virtual void OnComplete() = 0;
};

// Job.cpp names the class; the log lines name GetState and WaitForCompletion. The other names are invented.
class Job : public ReferenceCounted {
public:
    enum State {
        Waiting = 0,
        Suspended = 1,
        Ready = 2,
        Running = 3,
        Complete = 4
    };
    enum { FOREVER = 0xffffffff };

    // What the owner of a callback gets back.
    struct CallbackData {
        CallbackData() : m_pointer(0) {}

        void *m_pointer;
    };
    typedef void (*Callback)(Job *job, CallbackData &data);

    Job(const String &name);                                // 0x4c1560
    virtual ~Job();                                         // 0x4c13b0
    virtual void Prepare() = 0;                             // slot 3
    virtual void CheckResume();                             // slot 4: called while the job is suspended
    virtual void Trace(unsigned int kinds) const;           // 0x4c14c0: slot 5
    virtual void Execute();                                 // slot 6
    virtual bool IsReady();                                 // slot 7

    void Run(const Time &now);                              // 0x4c13e0
    const wchar_t *GetStateName() const;                    // 0x4c1460
    const wchar_t *GetName() const;                         // 0x4c14b0
    void SetState(State state);                             // 0x4c14d0
    void SetReady();                                        // 0x4c14f0
    void SetCallback(Callback callback, const CallbackData &data);      // 0x4c1500
    void SetCompletionHandler(JobCompletionHandler *handler);     // 0x4c1540
    bool WaitForCompletion(unsigned int milliseconds);      // 0x4c1630

    State GetState() const { return m_state; }
    unsigned int GetContext() const { return m_context; }
    unsigned int GetDelay() const { return m_delay; }
    unsigned int GetRunCount() const { return m_runCount; }
    void SetDelay(unsigned int milliseconds) { m_delay = milliseconds; }

private:
    static void CallHandler(Job *job, CallbackData &data);            // 0x4c1520

    Callback m_callback;            // +0x08
    CallbackData m_callbackData;    // +0x0c
    String m_name;                  // +0x10
    unsigned int m_context;         // +0x14
    State m_state;                  // +0x18
    unsigned int m_delay;           // +0x1c: milliseconds
    unsigned int m_runCount;        // +0x20
    PerformanceProfile m_profile;   // +0x24
    Time m_lastRun;                 // +0x5c
};

// Measures the time between its construction and its destruction. The name is invented.
class ProfiledBlock {
public:
    ProfiledBlock(PerformanceProfile *profile)                              // 0x4c1320
    {
        m_profile = profile;
        m_start = TickCount::GetNow();
    }
    ~ProfiledBlock()                                                        // 0x4c1360
    {
        TickCount ticks = TickCount::GetNow() - m_start;
        m_profile->Add(ticks);
    }

private:
    PerformanceProfile *m_profile;  // +0x00
    TickCount m_start;              // +0x04
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOB_BASE_H
