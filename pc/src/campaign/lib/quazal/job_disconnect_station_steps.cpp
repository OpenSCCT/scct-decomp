// job_disconnect_station_steps.cpp -- lets a station go and closes the connection to it, from JobDisconnectStation.cpp
#include "station_jobs.h"

#include "job_scheduler.h"
#include "network_parts.h"
#include "obj_dup_protocol.h"
#include "object_directory.h"

namespace Quazal {

// JobDisconnectStation::CompleteDisconnection -- a text gives the name.
void JobDisconnectStation::CompleteDisconnection()
{
    if (m_pEndPoint != 0 && ((EndPointCalls *)m_pEndPoint)->IsUsed()) {
        m_pEndPoint->ReleaseReference();
        m_pEndPoint = 0;
    }
    SetState(Complete);
}

// JobDisconnectStation::CompleteCancellation -- a text gives the name.
void JobDisconnectStation::CompleteCancellation()
{
    SetState(Complete);
}

// JobDisconnectStation::Execute -- the steps do the work. The name is from the base class.
void JobDisconnectStation::Execute()
{
}

// JobDisconnectStation::WaitForCancellationComplete -- a text gives the name.
void JobDisconnectStation::WaitForCancellationComplete()
{
    if (!m_bReported) {
        Report();
    }
    if (m_station.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
        SetState(Complete);
    } else {
        SetStep(QUAZAL_STEP(JobDisconnectStation, CompleteCancellation));
        SleepFor(100);
    }
}

// JobDisconnectStation::Trace -- shows the job and its station. The name is from the base class.
void JobDisconnectStation::Trace(unsigned int kinds) const
{
    StationJob::Trace(kinds);
    m_station.GetObject()->GetEndPoint();
}

// JobDisconnectStation::CheckStep -- gives up when the job is not wanted any more. The name is invented.
void JobDisconnectStation::CheckStep()
{
    if (!m_bReported && IsCancelled()) {
        SetStep(QUAZAL_STEP(JobDisconnectStation, WaitForCancellationComplete));
    }
}

// JobDisconnectStation::OnDisconnected -- goes on when the connection is closed. The name is invented.
void JobDisconnectStation::OnDisconnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    JobDisconnectStation *job = (JobDisconnectStation *)data.m_pointer;
    if (job->GetState() == Suspended) {
        job->SetReady();
    }
    job->ReleaseReference();
}

// JobDisconnectStation::InitiateDisconnection -- a text gives the name.
void JobDisconnectStation::InitiateDisconnection()
{
    m_pEndPoint = m_station.GetObject()->DetachEndPoint();
    SetStep(QUAZAL_STEP(JobDisconnectStation, CompleteDisconnection));
    if (m_pEndPoint != 0 && ((EndPointCalls *)m_pEndPoint)->IsUsed() && m_pEndPoint->IsConnected()) {
        if (((EndPointCalls *)m_pEndPoint)->BeginDisconnect(OnDisconnected, EndPoint::CallbackData(this), 5000) == true) {
            AddReference();
            SetState(Suspended);
        }
    }
}

// JobDisconnectStation::WaitForEOS -- a text gives the name.
void JobDisconnectStation::WaitForEOS()
{
    if (!ObjectDirectory::GetInstance()->IsStarted() && !m_station.GetObject()->HasFault()) {
        SleepFor(100);
    } else {
        SetStep(QUAZAL_STEP(JobDisconnectStation, InitiateDisconnection));
    }
}

// JobDisconnectStation::QueueEOS -- a text gives the name.
void JobDisconnectStation::QueueEOS()
{
    NetworkControl::GetCurrent()->GetObjDupProtocol()->QueueEndOfStream(m_station.GetObject()->GetHandle());
    SetStep(QUAZAL_STEP(JobDisconnectStation, WaitForEOS));
}

// JobDisconnectStation::WaitForLastReference -- a text gives the name.
void JobDisconnectStation::WaitForLastReference()
{
    if (m_station.GetObject()->GetReferenceCount() == 1) {
        SetStep(QUAZAL_STEP(JobDisconnectStation, QueueEOS));
    } else {
        SleepFor(100);
    }
}

// JobDisconnectStation::ReleaseSystemReferences -- a text gives the name.
void JobDisconnectStation::ReleaseSystemReferences()
{
    m_station.GetObject()->Disconnect();
    SetStep(QUAZAL_STEP(JobDisconnectStation, WaitForLastReference));
}

// JobDisconnectStation::DeleteMainReference -- a text gives the name.
void JobDisconnectStation::DeleteMainReference()
{
    if (m_station.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
        m_station.GetObject()->RemoveFromStore(GetLocalStation(), true, false);
    }
    SetStep(QUAZAL_STEP(JobDisconnectStation, ReleaseSystemReferences));
}

// JobDisconnectStation::Init -- a text gives the name.
void JobDisconnectStation::Init()
{
    SetStep(QUAZAL_STEP(JobDisconnectStation, DeleteMainReference));
}

// JobDisconnectStation::JobDisconnectStation -- a job that lets this station go. Its own text gives the name.
JobDisconnectStation::JobDisconnectStation(Station *station)
    : StationJob(L"JobDisconnectStation", station->GetHandle())
{
    m_station.MakeWeak();
    SetStep(QUAZAL_STEP(JobDisconnectStation, Init));
    m_pEndPoint = 0;
}

// JobDisconnectStation::GetKind -- tells the two jobs for stations apart. The name is invented.
int JobDisconnectStation::GetKind() const
{
    return 0;
}

// JobDisconnectStation::GetStationState -- the state of the station while the job runs. The name is invented.
int JobDisconnectStation::GetStationState() const
{
    return StationManager::STATE_JOINED;
}

} // namespace Quazal
