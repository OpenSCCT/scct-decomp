// periodic_job.h -- jobs that call a method of an object, once or again and again
#ifndef CAMPAIGN_QUAZAL_PERIODIC_JOB_H
#define CAMPAIGN_QUAZAL_PERIODIC_JOB_H

#include "job_base.h"

namespace Quazal {

#pragma pack(push, 4)

// A job that runs again after a while. The names are invented.
class PeriodicJob : public Job {
public:
    PeriodicJob(const String &name);                                                    // 0x4c7560
    virtual ~PeriodicJob() {}                                                           // slot 0: 0x4a55e0
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4c7590
    virtual void Execute();                                                             // slot 6: 0x4c75a0
    virtual bool IsReady();                                                             // slot 7: 0x4c75d0

    void SetPeriod(unsigned int milliseconds) { m_period = milliseconds; }

private:
    unsigned int m_period;          // +0x64: milliseconds, 0 to stop
};

// Calls a method of an object with an argument once. The names are invented.
template<class T, class A> class MethodJob : public Job {
public:
    typedef void (T::*Method)(A argument);

    MethodJob(const String &name, T *object, Method method, A argument)
        : Job(name), m_argument(0)
    {
        m_pObject = object;
        m_method = method;
        m_argument = argument;
    }
    virtual ~MethodJob() {}
    virtual void Prepare() { (m_pObject->*m_method)(m_argument); }
    virtual void Execute() { SetState(Complete); }
    virtual bool IsReady() { return false; }

private:
    T *m_pObject;                   // +0x64
    Method m_method;                // +0x68
    A m_argument;                   // +0x70
};

// Calls a method of an object with an argument in each period. The names are invented.
template<class T, class A> class PeriodicMethodJob : public PeriodicJob {
public:
    typedef void (T::*Method)(A argument);

    PeriodicMethodJob(const String &name, T *object, Method method, A argument)
        : PeriodicJob(name)
    {
        m_pObject = object;
        m_method = method;
        m_argument = argument;
    }
    virtual ~PeriodicMethodJob() {}
    virtual void Prepare() { (m_pObject->*m_method)(m_argument); }

private:
    T *m_pObject;                   // +0x68
    Method m_method;                // +0x6c
    A m_argument;                   // +0x74
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PERIODIC_JOB_H
