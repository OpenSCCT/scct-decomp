// duplicated_object_core_trace.cpp -- shows the state of the parts of a context in the log
#include "call_register.h"
#include "instance_table.h"
#include "job_scheduler.h"

namespace Quazal {

// VIEW: what the trace asks of the directory, to be joined with object_directory.h
class TracedDirectory {
public:
    static TracedDirectory *GetInstance()
    {
        InstanceControl *control = InstanceTable::GetControl(InstanceControl::INDEX_OBJECT_DIRECTORY);
        if (control == 0) {
            return 0;
        }
        return (TracedDirectory *)control->GetInstance();
    }

    void Trace(unsigned int kinds, int unread);                                         // 0x4bbfe0
};

// VIEW: what the trace asks of the protocol, to be joined with obj_dup_protocol.h
class TracedProtocol {
public:
    void Trace(unsigned int kinds);                                                     // 0x4a7920
};

// VIEW: what the trace asks of the calls, to be joined with call_register.h
class TracedCalls {
public:
    static TracedCalls *GetInstance();                                                  // 0x4a5460
    void Trace(unsigned int kinds);                                                     // 0x4a6230
};

// VIEW: the part of DOCore that the trace reads, to be joined with duplicated_object_core.cpp
class TracedCore : public InstanceControl {
public:
    void Trace(unsigned int kinds);                                                     // 0x4c4310

private:
    unsigned int unk_14[4];
    TracedProtocol *m_pObjDupProtocol;      // +0x24
};

// TracedCore::Trace -- shows the objects, the jobs and the calls. The name is invented.
void TracedCore::Trace(unsigned int kinds)
{
    if (TracedDirectory::GetInstance() != 0) {
        TracedDirectory::GetInstance()->Trace(kinds, 0);
    }
    if (Scheduler::GetInstance() != 0) {
        Scheduler::GetInstance()->Trace(kinds);
    }
    m_pObjDupProtocol->Trace(kinds);
    TracedCalls::GetInstance()->Trace(kinds);
}

} // namespace Quazal
