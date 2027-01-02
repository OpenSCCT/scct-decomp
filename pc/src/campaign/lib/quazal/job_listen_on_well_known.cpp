// job_listen_on_well_known.cpp -- tries again and again to open the port that all know, from JobListenOnWellKnown.cpp
#include "job_base.h"
#include "job_scheduler.h"
#include "network_parts.h"
#include "obj_dup_protocol.h"
#include "object_directory.h"

namespace Quazal {

// Its own text gives the name. The members' names are invented.
class JobListenOnWellKnown : public Job {
public:
    // JobListenOnWellKnown -- a job that tries a number of times. Its own text gives the name.
    JobListenOnWellKnown(unsigned int tries, unsigned int delay) : Job(L"JobListenOnWellKnown"), m_tries(tries)
    {
        SetDelay(delay);
    }
    virtual ~JobListenOnWellKnown() {}
    virtual void Prepare();                                                             // slot 3: 0x4b2780
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4b26e0
    virtual void Execute();                                                             // slot 6: 0x4b27e0

private:
    unsigned int m_tries;           // +0x64
};

// JobListenOnWellKnown::Trace -- shows nothing of its own. The name is from the base class.
void JobListenOnWellKnown::Trace(unsigned int kinds) const
{
    Job::Trace(kinds);
}

// ObjDupProtocol::ListenOnWellKnownPort -- begins the job. The name is invented.
void ObjDupProtocol::ListenOnWellKnownPort()
{
    JobListenOnWellKnown *job = new (L"JobListenOnWellKnown.cpp", 0x17) JobListenOnWellKnown(10, 500);
    Scheduler::GetInstance()->Queue(job, false);
}

// JobListenOnWellKnown::Prepare -- tries once more. The name is from the base class.
void JobListenOnWellKnown::Prepare()
{
    if (ObjectDirectory::GetInstance()->IsStarted()) {
        SetState(Complete);
    }
    ObjDupProtocol *protocol = NetworkControl::GetCurrent()->GetObjDupProtocol();
    if (protocol->MayUseWellKnownPort()) {
        protocol->OpenWellKnownPort();
    }
}

// JobListenOnWellKnown::Execute -- ends the job or lets it wait. The name is from the base class.
void JobListenOnWellKnown::Execute()
{
    if (NetworkControl::GetCurrent()->GetObjDupProtocol()->HasWellKnownPort()) {
        SetState(Complete);
        return;
    }
    if (m_tries == 0) {
        SetState(Complete);
        return;
    }
    m_tries--;
    SetState(Waiting);
}

} // namespace Quazal
