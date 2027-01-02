// job_completion_wait.cpp -- waits for a job of the scheduler, from Job.cpp
#include "instance_table.h"
#include "job_base.h"
#include "job_scheduler.h"
#include "last_error.h"
#include "timeout.h"

namespace Quazal {

// FAKEMATCH: L"Job.cpp" once more; the original was built without the merging of equal texts
extern const wchar_t g_szJob2[];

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
    while (GetState() != Complete && timeout.Wait(g_szJob2, 0x51, L"GetState()!=Complete")) {
    }
    return GetState() == Complete;
}

} // namespace Quazal
