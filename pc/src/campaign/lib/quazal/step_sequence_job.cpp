// step_sequence_job.cpp -- a job that goes from one of its methods to the next, from StepSequenceJob.cpp
#include "step_sequence_job.h"

#include "system_component.h"

namespace Quazal {

// StepSequenceJob::StepSequenceJob -- a job without a first step.
StepSequenceJob::StepSequenceJob(const String &name)
    : Job(name)
{
    m_stepCount = 0;
    m_traceKinds = 0;
}

// StepSequenceJob::~StepSequenceJob -- nothing of its own.
StepSequenceJob::~StepSequenceJob()
{
}

// StepSequenceJob::Prepare -- calls steps until the job has to wait. The name is invented.
void StepSequenceJob::Prepare()
{
    if (GetRunCount() == 0) {
        Trace(m_traceKinds);
    }
    do {
        CheckStep();
        if (GetState() == Running) {
            m_step.Call(this);
            m_stepCount++;
        }
        Trace(m_traceKinds);
    } while (GetState() == Running);
}

// StepSequenceJob::Trace -- the name is invented.
void StepSequenceJob::Trace(unsigned int kinds) const
{
    Job::Trace(kinds);
}

// StepSequenceJob::AfterTermination -- goes on when a component has ended. The name is invented.
void StepSequenceJob::AfterTermination(SystemComponent *component, const Step &step)
{
    component->Terminate();
    if (component->GetState() != SystemComponent::Terminated) {
        SleepFor(50);
        return;
    }
    SetStep(step);
}

// StepSequenceJob::Resume -- what the job has waited for is over. The name is invented.
void StepSequenceJob::Resume(Step *step)
{
    SetState(Ready);
    SetStep(*step);
    delete step;
    ReleaseReference();
}

// StepSequenceJob::GetResumeAction -- an action that lets the job go on. The name is invented.
CallAction *StepSequenceJob::GetResumeAction(Step *step)
{
    AddReference();
    return new (L"StepSequenceJob.cpp", 0x2b) MethodAction<StepSequenceJob, Step *>(this,
        &StepSequenceJob::Resume, step);
}

// StepSequenceJob::ResumeAfter -- goes on at the end of a call. The name is invented.
void StepSequenceJob::ResumeAfter(CallContext *context, Step *step)
{
    context->AddAction(GetResumeAction(step), false, true);
}

} // namespace Quazal
