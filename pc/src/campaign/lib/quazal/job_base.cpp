// job_base.cpp -- a piece of work for the scheduler, from Job.cpp
#include "instance_table.h"
#include "job_base.h"
#include "job_scheduler.h"
#include "last_error.h"
#include "timeout.h"

namespace Quazal {

// Job::~Job -- drops the name and the profile. Job.cpp names the class.
Job::~Job()
{
}

// Job::Run -- does the work and measures it. The name is invented.
void Job::Run(const Time &now)
{
    ProfiledBlock block(&m_profile);
    m_lastRun = now;
    Prepare();
    if (m_state == Running) {
        Execute();
    }
    m_runCount++;
}

// Job::GetStateName -- the state for the log. The texts name the states; the function's name is invented.
const wchar_t *Job::GetStateName() const
{
    switch (m_state) {
    case Waiting:
        return L"Waiting";
    case Ready:
        return L"Ready";
    case Suspended:
        return L"Suspended";
    case Running:
        return L"Running";
    case Complete:
        return L"Complete";
    }
    return L"Unknown";
}

// Job::GetName -- the name of the job. The name is invented.
const wchar_t *Job::GetName() const
{
    return m_name.GetText();
}

// Job::Trace -- a job of the base class shows nothing. The name is invented.
void Job::Trace(unsigned int) const
{
}

// Job::SetState -- changes the state and tells the owner when the job is complete. The name is invented.
void Job::SetState(State state)
{
    m_state = state;
    if (state == Complete && m_callback != 0) {
        m_callback(this, m_callbackData);
    }
}

// Job::Suspend -- takes the job out of the scheduler's work. The state's name comes from the text for it.
void Job::Suspend()
{
    m_state = Suspended;
}

// Job::SetCallback -- names the function to call when the job is complete. The name is invented.
void Job::SetCallback(Callback callback, const CallbackData &data)
{
    m_callback = callback;
    m_callbackData = data;
}

// Job::CallHandler -- the callback that passes the news to a handler and deletes it. The name is invented.
void Job::CallHandler(Job *, CallbackData &data)
{
    JobCompletionHandler *handler = (JobCompletionHandler *)data.m_pointer;
    handler->OnComplete();
    delete handler;
}

// Job::SetCompletionHandler -- names the object to tell when the job is complete. The name is invented.
void Job::SetCompletionHandler(JobCompletionHandler *handler)
{
    m_callback = CallHandler;
    m_callbackData.m_pointer = handler;
}

// Job::Job -- makes a job that nobody has queued. Job.cpp names the class.
Job::Job(const String &name) : m_name(name), m_profile(L"<unknown>", 0)
{
    String profileName;
    String::Format(&profileName, L"Job/%s", name.m_szContent);
    m_profile.SetName(profileName.m_szContent);
    m_context = Context::GetCurrent();
    m_state = Suspended;
    m_delay = 0;
    m_runCount = 0;
    m_callback = 0;
}

// Job::WaitForCompletion -- waits until the job is complete and dispatches other jobs meanwhile. The text of the
// limit names the function.
bool Job::WaitForCompletion(unsigned int milliseconds)
{
    if (milliseconds > 0 && !Scheduler::IsWorkedByOthers()) {
        if (Scheduler::GetInstance()->IsDispatching()) {
            SignalError(0, 0, 0xe000001a, 0);
            return false;
        }
        Timeout timeout(10, milliseconds);
        timeout.FailWhenExceeded();
        bool vResult;
        while ((vResult = WaitForCompletion(0)) == false) {
            Scheduler::DispatchAll(timeout.GetRemaining());
            if (!timeout.Wait(L"Job.cpp", 0x4d, L"(vResult=WaitForCompletion(0))==false")) {
                break;
            }
        }
        if (!vResult) {
            SignalError(0, 0, 0xe000000c, 0);
        }
        return vResult;
    }
    if (milliseconds == FOREVER) {
        milliseconds = 0xffffffff;
    }
    Timeout timeout(10, milliseconds);
    timeout.FailWhenExceeded();
    while (GetState() != Complete && timeout.Wait(L"Job.cpp", 0x51, L"GetState()!=Complete")) {
    }
    return GetState() == Complete;
}

} // namespace Quazal
