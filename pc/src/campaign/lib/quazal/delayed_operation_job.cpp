// delayed_operation_job.cpp -- carries out an operation that had to wait for a station
#include "duplicated_object.h"
#include "job_base.h"
#include "object_operation.h"

namespace Quazal {

// VIEW: part of DOOperation, to be joined with object_operation.h
class ObjectOperation : public DOOperation {
public:
    DuplicatedObject *GetTarget() const { return m_target.Get(); }
};

#pragma pack(push, 4)

// Its constructor passes the name on. The members' names are invented.
class JobExecuteDelayedOperation : public Job {
public:
    JobExecuteDelayedOperation(Operation *operation);                                   // 0x4dbfd0
    virtual ~JobExecuteDelayedOperation();                                              // slot 0: 0x4dc010
    virtual void Prepare();                                                             // slot 3: 0x4dc040
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4dc070

private:
    Operation *m_pOperation;        // +0x64
};

// Waits for so many milliseconds and does nothing. The names are invented.
class JobWait : public Job {
public:
    JobWait(const String &name, unsigned int milliseconds);                             // 0x4dbdc0
    virtual ~JobWait();                                                                 // slot 0: 0x4dbe00
    virtual void Prepare();                                                             // slot 3: 0x4dbdf0
};

#pragma pack(pop)

// JobWait::JobWait -- sleeps at once.
JobWait::JobWait(const String &name, unsigned int milliseconds)
    : Job(name)
{
    SetState(Waiting);
    SetDelay(milliseconds);
}

// JobWait::Prepare -- there is nothing to do. The name is invented.
void JobWait::Prepare()
{
}

// JobWait::~JobWait -- nothing of its own.
JobWait::~JobWait()
{
}

// JobExecuteDelayedOperation::JobExecuteDelayedOperation -- the job owns the operation.
JobExecuteDelayedOperation::JobExecuteDelayedOperation(Operation *operation)
    : Job(L"JobExecuteDelayedOperation")
{
    m_pOperation = operation;
}

// JobExecuteDelayedOperation::~JobExecuteDelayedOperation -- drops an operation that has not been carried out.
JobExecuteDelayedOperation::~JobExecuteDelayedOperation()
{
    if (m_pOperation != 0) {
        delete m_pOperation;
        m_pOperation = 0;
    }
}

// JobExecuteDelayedOperation::Prepare -- carries the operation out. The name is invented.
void JobExecuteDelayedOperation::Prepare()
{
    ((ObjectOperation *)m_pOperation)->GetTarget()->PerformOperation(m_pOperation);
    delete m_pOperation;
    m_pOperation = 0;
}

// JobExecuteDelayedOperation::Trace -- writes the operation to the log as well. The name is invented.
void JobExecuteDelayedOperation::Trace(unsigned int kinds) const
{
    Job::Trace(kinds);
    m_pOperation->TraceNow(kinds);
}

} // namespace Quazal
