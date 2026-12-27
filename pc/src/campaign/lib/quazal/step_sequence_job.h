// step_sequence_job.h -- a job that goes from one of its methods to the next, from StepSequenceJob.cpp
#ifndef CAMPAIGN_QUAZAL_STEP_SEQUENCE_JOB_H
#define CAMPAIGN_QUAZAL_STEP_SEQUENCE_JOB_H

#include "call_context.h"
#include "job_base.h"

namespace Quazal {

class SystemComponent;

#pragma pack(push, 4)

// StepSequenceJob.cpp names the class. The names of its members are invented.
class StepSequenceJob : public Job {
public:
    typedef void (StepSequenceJob::*Method)();

    // One method and its name for the log.
    class Step : public RootObject {
    public:
        Step() : m_method(0), m_name(0) {}                                              // 0x4db1f0
        Step(Method method, const wchar_t *name) : m_method(method), m_name(name) {}    // 0x4b5020

        void Call(StepSequenceJob *job) const { (job->*m_method)(); }                   // 0x4db200

    private:
        Method m_method;            // +0x00
        const wchar_t *m_name;      // +0x08
    };

    StepSequenceJob(const String &name);                                                // 0x4db210
    virtual ~StepSequenceJob();                                                         // slot 0: 0x4db240
    virtual void Prepare();                                                             // slot 3: 0x4db250
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4db2c0
    virtual void CheckStep() {}                                                         // slot 8: 0x4b55c0

    CallAction *GetResumeAction(Step *step);                                            // 0x4db400
    void ResumeAfter(CallContext *context, Step *step);                                 // 0x4db450

protected:
    // SetStep -- the next method. The name is invented.
    void SetStep(const Step &step) { m_step = step; }                                   // 0x4b5060

    // SetTraceKinds -- the name is a guess.
    void SetTraceKinds(unsigned int kinds) { m_traceKinds = kinds; }                    // 0x4b5050

    // SleepFor -- goes on after a while. The name is invented.
    void SleepFor(unsigned int milliseconds)
    {
        SetState(Waiting);
        SetDelay(milliseconds);
    }

    void AfterTermination(SystemComponent *component, const Step &step);                // 0x4db2d0

private:
    void Resume(Step *step);                                                            // 0x4db3c0

    unsigned int m_stepCount;       // +0x64
    Step m_step;                    // +0x68
    unsigned int m_traceKinds;      // +0x74
};

// Calls a method of an object with an argument at the end of a call. The names are invented.
template<class T, class A> class MethodAction : public CallAction {
public:
    typedef void (T::*Method)(A argument);

    MethodAction(T *object, Method method, A argument)
        : m_pObject(object), m_method(method), m_argument(argument)
    {
    }
    virtual void Execute() { (m_pObject->*m_method)(m_argument); }

private:
    T *m_pObject;                   // +0x04
    Method m_method;                // +0x08
    A m_argument;                   // +0x10
};

#pragma pack(pop)

} // namespace Quazal

// A step with the name that the log shows for it. The macro is invented: each text is made the same way.
#define QUAZAL_STEP(Class, Name) \
    StepSequenceJob::Step(static_cast<StepSequenceJob::Method>(&Class::Name), L#Class L"::" L#Name)

#endif // CAMPAIGN_QUAZAL_STEP_SEQUENCE_JOB_H
