// job_process_fault_steps.cpp -- finds new masters for the objects of a station that has gone, from JobProcessFault.cpp
#include "job_process_fault.h"

#include "job_scheduler.h"
#include "log.h"
#include "network_parts.h"
#include "object_directory.h"
#include "selection.h"

namespace Quazal {

// JobProcessFault::Execute -- Prepare does the work. The name is from the base class.
void JobProcessFault::Execute()
{
}

// JobProcessFault::~JobProcessFault -- nothing of its own.
JobProcessFault::~JobProcessFault()
{
}

// JobProcessFault::Trace -- shows the job and its elections. The name is from the base class.
void JobProcessFault::Trace(unsigned int kinds) const
{
    Job::Trace(kinds);
    TraceIndent indent(2);
    for (List<MasterElection *>::const_iterator i = m_elections.begin(); i != m_elections.end(); ++i) {
        (*i)->Trace(kinds);
    }
}

// JobProcessFault::IsPointless -- whether nobody needs new masters any more. The name is invented.
bool JobProcessFault::IsPointless()
{
    if (ObjectDirectory::GetInstance()->IsStarted()) {
        return true;
    }
    StationRef local(GetLocalStation());
    if (!local.IsValid()) {
        return true;
    }
    if (!m_station.IsValid()) {
        return true;
    }
    if (GetSessionPhase() == 3) {
        return true;
    }
    m_station.GetObject();
    return false;
}

// JobProcessFault::UpdateElections -- whether an election has gone on. The name is invented.
bool JobProcessFault::UpdateElections()
{
    bool changed = false;
    List<MasterElection *>::iterator i = m_elections.begin();
    while (i != m_elections.end()) {
        if ((*i)->IsComplete()) {
            delete *i;
            i = m_elections.erase(i);
            changed = true;
        } else {
            if ((*i)->Update()) {
                changed = true;
            }
            ++i;
        }
    }
    return changed;
}

// JobProcessFault::JobProcessFault -- a job for the objects of this station. Its own text gives the name.
JobProcessFault::JobProcessFault(DOHandle station)
    : Job(L"JobProcessFault"), m_componentUse(NetworkControl::GetCurrent()->GetFaultComponent(), 0)
{
    m_station = StationRef(station);
}

// JobProcessFault::ProcessFault -- begins a job for a station that has gone. The name is from a caller.
void JobProcessFault::ProcessFault(DOHandle station)
{
    JobProcessFault *job = new (L"JobProcessFault.cpp", 0x134) JobProcessFault(station);
    if (job->IsPointless()) {
        job->ReleaseReference();
    } else {
        job->SetState(Waiting);
        job->SetDelay(1500);
        Scheduler::GetInstance()->Queue(job, false);
    }
}

// JobProcessFault::AddElection -- begins the election for one object. The name is invented.
void JobProcessFault::AddElection(DuplicatedObject *object, PromotionReferee *referee)
{
    if (object->IsWellKnownOrSlot2()) {
        MasterElection *election = new (L"JobProcessFault.cpp", 0x10a) MasterElection;
        election->Begin(object, referee);
        m_elections.push_front(election);
    } else {
        object->Remove();
    }
}

// FAKEMATCH: DOHandle, whose destructor do_handle.h leaves out; the compiler keeps count of such objects in a condition
struct HandleCopy {
    HandleCopy(DOHandle handle) : m_handle(handle) {}
    ~HandleCopy() {}
    bool operator==(const HandleCopy &other) const { return m_handle == other.m_handle; }

    DOHandle m_handle;
};

// JobProcessFault::FindObjects -- begins elections for the objects of the station. The name is invented.
bool JobProcessFault::FindObjects()
{
    if (ObjectDirectory::GetInstance()->IsShutDown()) {
        return false;
    }
    bool found = false;
    PromotionRefereeRef referee(PromotionRefereeCalls::s_handle);
    if (!referee.IsValid()) {
        return false;
    }
    if (HandleCopy(referee.GetObject()->GetMaster()) == HandleCopy(m_station.GetHandle())) {
        AddElection(referee.Get(), referee.GetObject());
        return true;
    }
    {
        ObjectIterator i;
        while (!i.IsAtEnd()) {
            if (!i.GetObject()->IsA(StationClass::s_id)
                && HandleCopy(i.GetObject()->GetMaster()) == HandleCopy(m_station.GetHandle())) {
                found = true;
                AddElection(i.GetObject(), referee.GetObject());
            }
            i.Advance(false);
        }
    }
    if (found) {
        return found;
    }
    {
        StationIterator i;
        while (!i.IsAtEnd()) {
            if (HandleCopy(i.GetObject()->GetMaster()) == HandleCopy(m_station.GetHandle())) {
                found = true;
                AddElection(i.GetObject(), referee.GetObject());
            }
            i.Advance(false);
        }
    }
    return found;
}

// JobProcessFault::Prepare -- begins and watches the elections. The name is from the base class.
void JobProcessFault::Prepare()
{
    if (GetRunCount() == 0) {
        if (!m_station.IsValid()) {
            SetState(Complete);
            return;
        }
        if (m_station.GetObject()->SetEndOfStream()) {
            m_station.GetObject()->Trace(0x20);
            SetState(Complete);
            return;
        }
    }
    if (IsPointless()) {
        while (m_elections.size() > 0) {
            List<MasterElection *>::iterator i = m_elections.begin();
            delete *i;
            m_elections.erase(i);
        }
        SetState(Complete);
        return;
    }
    while (true) {
        if (m_elections.size() == 0) {
            if (!FindObjects()) {
                SetState(Complete);
                return;
            }
        } else if (!UpdateElections()) {
            SetState(Waiting);
            SetDelay(100);
            return;
        }
    }
}

} // namespace Quazal
