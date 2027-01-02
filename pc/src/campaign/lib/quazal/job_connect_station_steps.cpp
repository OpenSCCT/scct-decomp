// job_connect_station_steps.cpp -- finds a way to a station and connects to it, from JobConnectStation.cpp
#include "station_jobs.h"

#include "job_scheduler.h"
#include "network_parts.h"
#include "quazal_step_again.h"

namespace Quazal {

// FAKEMATCH: the texts of QUAZAL_STEP once more; the original was built without string pooling, each text stands alone
extern const wchar_t g_szConnectionFailed2[];
extern const wchar_t g_szProcessConnectOrphanResult2[];
extern const wchar_t g_szConnectionCancelled2[];
extern const wchar_t g_szConnectionCancelled3[];
extern const wchar_t g_szCompleteConnection2[];
extern const wchar_t g_szSelectConnectionTechnique2[];
extern const wchar_t g_szSelectConnectionTechnique3[];
extern const wchar_t g_szTryConnectViaIncomingEndPointImpl2[];
extern const wchar_t g_szProcessConnectionResult2[];

// IsTerminating -- whether the component is about to go. The name is invented.
static __forceinline int IsTerminating(SystemComponent *component)
{
    if (component->GetState() == SystemComponent::Terminating
        || component->GetState() == SystemComponent::TerminatingInUse) {
        return 1;
    }
    return 0;
}

// JobConnectStation::Execute -- the steps do the work. The name is from the base class.
void JobConnectStation::Execute()
{
}

// JobConnectStation::ConnectionSucceeded -- a text gives the name.
void JobConnectStation::ConnectionSucceeded()
{
    SetState(Complete);
}

// JobConnectStation::Trace -- shows the job and its station. The name is from the base class.
void JobConnectStation::Trace(unsigned int kinds) const
{
    StationJob::Trace(kinds);
    DuplicatedObject *station = m_station.IsValid() ? m_station.Get() : 0;
    if (station != 0) {
        m_station.GetObject()->Trace(kinds);
        m_station.GetObject()->GetEndPoint();
    }
}

// JobConnectStation::OnConnected -- goes on when the connection stands or not. The name is invented.
void JobConnectStation::OnConnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    JobConnectStation *job = (JobConnectStation *)data.m_pointer;
    if (job->GetState() == Suspended) {
        job->SetConnectionResult(result);
    }
    job->ReleaseReference();
}

// JobConnectStation::RunWaitingJobs -- runs what has waited for the connection. The name is invented.
void JobConnectStation::RunWaitingJobs()
{
    while (!m_waitingJobs.empty()) {
        Job *job = m_waitingJobs.front();
        job->Trace(0x4000);
        m_waitingJobs.pop_front();
        job->SetState(Ready);
        job->SetState(Running);
        job->Run(Time(0));
        job->ReleaseReference();
    }
}

// JobConnectStation::CancelWaitingJobs -- gives up what has waited for the connection. The name is invented.
void JobConnectStation::CancelWaitingJobs()
{
    while (!m_waitingJobs.empty()) {
        Job *job = m_waitingJobs.front();
        m_waitingJobs.pop_front();
        job->SetState(Complete);
        job->ReleaseReference();
    }
}

// JobConnectStation::ConnectionFailed -- a text gives the name.
void JobConnectStation::ConnectionFailed()
{
    if (m_fetch.GetState() == CallContext::CallInProgress) {
        m_fetch.End(CallContext::CallCancelled);
    }
    CancelWaitingJobs();
    SetState(Complete);
    m_station.Poll();
    if (m_station.IsValid()) {
        StationManager::GetInstance()->OnStationRemoved(m_station.GetObject());
    }
}

// JobConnectStation::~JobConnectStation -- nothing of its own.
JobConnectStation::~JobConnectStation()
{
}

// JobConnectStation::GetKind -- tells the two jobs for stations apart. The name is invented.
int JobConnectStation::GetKind() const
{
    return 1;
}

// JobConnectStation::GetStationState -- the state of the station while the job runs. The name is invented.
int JobConnectStation::GetStationState() const
{
    return StationManager::STATE_JOINING;
}

// JobConnectStation::SelectConnectionTechnique -- a text gives the name.
void JobConnectStation::SelectConnectionTechnique()
{
    if (m_techniques.empty()) {
        SetStep(QUAZAL_STEP(JobConnectStation, ConnectionFailed));
    } else {
        SetStep(m_techniques.front());
        m_techniques.pop_front();
    }
}

// JobConnectStation::ConnectOrphanStation -- a text gives the name.
void JobConnectStation::ConnectOrphanStation()
{
    if (!m_station.IsValid()) {
        SetStep(QUAZAL_STEP(JobConnectStation, ConnectionFailed));
        return;
    }
    m_fetch.Reset();
    m_fetch.SetTargetStation(m_station.GetObject()->GetHandle());
    m_fetch.ClearFlag(DOCallContext::FLAG_SYNCHRONOUS);
    m_fetch.SetTimeLimit(2000);
    if (!StartFetch(&m_fetch, m_station.GetObject()->GetHandle())) {
        SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, ConnectionFailed, g_szConnectionFailed2));
        return;
    }
    if (m_fetch.GetState() == CallContext::CallInProgress) {
        m_bCompleting = false;
        SetState(Suspended);
        ResumeAfter(&m_fetch,
            new (L"JobConnectStation.cpp", 0x200) QUAZAL_STEP(JobConnectStation, ProcessConnectOrphanResult));
    } else {
        SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, ProcessConnectOrphanResult, g_szProcessConnectOrphanResult2));
    }
}

// JobConnectStation::ProcessConnectOrphanResult -- a text gives the name.
void JobConnectStation::ProcessConnectOrphanResult()
{
    if (m_fetch.GetState() == CallContext::CallSuccess) {
        SetStep(QUAZAL_STEP(JobConnectStation, ConnectionSucceeded));
    } else {
        SetStep(QUAZAL_STEP(JobConnectStation, ConnectOrphanStation));
    }
}

// JobConnectStation::ConnectionCancelled -- a text gives the name.
void JobConnectStation::ConnectionCancelled()
{
    ConnectionFailed();
}

// JobConnectStation::CheckStep -- gives up when the manager goes or the job is not wanted any more. Invented name.
void JobConnectStation::CheckStep()
{
    if (!m_bCompleting) {
        if (IsTerminating(NetworkControl::GetCurrent()->GetStationManager())) {
            SetStep(QUAZAL_STEP(JobConnectStation, ConnectionCancelled));
        }
        if (IsCancelled()) {
            SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, ConnectionCancelled, g_szConnectionCancelled2));
        }
    }
}

// JobConnectStation::CheckResume -- wakes the job when it has to give up. The name is from the base class.
void JobConnectStation::CheckResume()
{
    if (m_fetch.GetState() == CallContext::CallInProgress) {
        if (m_station.IsValid() && !m_station.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
            SetState(Ready);
            SetStep(QUAZAL_STEP(JobConnectStation, ConnectionCancelled));
        } else if (IsTerminating(NetworkControl::GetCurrent()->GetStationManager())) {
            SetState(Ready);
            SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, ConnectionCancelled, g_szConnectionCancelled2));
        } else if (IsCancelled()) {
            SetState(Ready);
            SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, ConnectionCancelled, g_szConnectionCancelled3));
        }
    }
}

// JobConnectStation::CompleteConnection -- a text gives the name.
void JobConnectStation::CompleteConnection()
{
    m_bCompleting = true;
    if (!m_station.Poll()) {
        Station *station = (Station *)StationManager::GetInstance()->CreateStation(m_station.GetHandle());
        m_pEndPoint->SetContext(m_station.GetHandle().GetValue());
        station->SetEndPoint(m_pEndPoint);
        m_pEndPoint = 0;
        if (!StationManager::GetInstance()->Accepts(station)) {
            m_pEndPoint = station->DetachEndPoint();
            station->Remove();
            SetStep(QUAZAL_STEP(JobConnectStation, ConnectionFailed));
            return;
        }
        ((StationCalls *)station)->GetEndPointOfStation()->SetProtocol(
            (Protocol *)NetworkControl::GetCurrent()->GetObjDupProtocol());
        m_station.Poll();
    } else if (!m_station.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
        if (m_pEndPoint != 0) {
            m_pEndPoint->SetProtocol((Protocol *)NetworkControl::GetCurrent()->GetObjDupProtocol());
            m_pEndPoint->SetContext(m_station.GetHandle().GetValue());
            m_station.GetObject()->SetEndPoint(m_pEndPoint);
            m_pEndPoint = 0;
        }
        m_station.GetObject()->AddAgain();
        m_station.GetObject()->ForgetFault();
    }
    Report();
    RunWaitingJobs();
    SetStep(QUAZAL_STEP(JobConnectStation, ConnectOrphanStation));
}

// JobConnectStation::TryConnectViaUndelete -- a text gives the name.
void JobConnectStation::TryConnectViaUndelete()
{
    m_station.Poll();
    if (m_station.IsValid() && !m_station.GetObject()->HasLostConnection()) {
        if (m_station.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
            m_station.GetObject()->Trace(1);
        }
        switch (m_station.GetObject()->GetState()) {
        case StationState::CreatingSession:
            break;
        case StationState::Participating:
            if (m_station.GetObject()->HasConnection()) {
                SetStep(QUAZAL_STEP(JobConnectStation, CompleteConnection));
            } else {
                SetStep(QUAZAL_STEP(JobConnectStation, SelectConnectionTechnique));
            }
            break;
        case StationState::JoiningSession:
            if (m_station.GetObject()->HasConnection()) {
                SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, CompleteConnection, g_szCompleteConnection2));
            } else {
                SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, SelectConnectionTechnique, g_szSelectConnectionTechnique2));
            }
            break;
        case StationState::Leaving:
        case StationState::LeavingOnFault:
            SetStep(QUAZAL_STEP(JobConnectStation, ConnectionFailed));
            break;
        default:
            SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, ConnectionFailed, g_szConnectionFailed2));
            break;
        }
    } else {
        SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, SelectConnectionTechnique, g_szSelectConnectionTechnique3));
    }
}

// JobConnectStation::TryConnectViaInitialEndPoint -- a text gives the name.
void JobConnectStation::TryConnectViaInitialEndPoint()
{
    DOHandle station = GetStation();
    // FAKEMATCH: a local object of four bytes whose use is gone; only its first value is left in the code
    volatile unsigned int unused = 0;
    if (StationManager::GetInstance()->IsMaster(station)
        && StationManager::GetInstance()->GetInitialEndPoint() != 0
        && StationManager::GetInstance()->GetInitialEndPoint()->IsConnected()) {
        m_pEndPoint = StationManager::GetInstance()->GetInitialEndPoint();
        if (!m_pEndPoint->IsConnected()) {
            SetStep(QUAZAL_STEP(JobConnectStation, SelectConnectionTechnique));
        } else {
            SetStep(QUAZAL_STEP(JobConnectStation, CompleteConnection));
        }
    } else {
        SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, SelectConnectionTechnique, g_szSelectConnectionTechnique2));
    }
}

// JobConnectStation::ProcessIncomingConnectionResult -- a text gives the name.
void JobConnectStation::ProcessIncomingConnectionResult()
{
    if (m_result == true) {
        SetStep(QUAZAL_STEP(JobConnectStation, CompleteConnection));
        return;
    }
    m_pEndPoint->ReleaseReference();
    m_pEndPoint = 0;
    if (m_tries > 0) {
        SetStep(QUAZAL_STEP(JobConnectStation, TryConnectViaIncomingEndPointImpl));
        SleepFor(100);
    } else {
        SetStep(QUAZAL_STEP(JobConnectStation, SelectConnectionTechnique));
    }
}

// JobConnectStation::ProcessConnectionResult -- a text gives the name.
void JobConnectStation::ProcessConnectionResult()
{
    if (m_connectCall.GetState() == CallContext::CallSuccess) {
        SetStep(QUAZAL_STEP(JobConnectStation, CompleteConnection));
    } else {
        SetStep(QUAZAL_STEP(JobConnectStation, SelectConnectionTechnique));
    }
}

// JobConnectStation::TryConnectViaIncomingEndPointImpl -- a text gives the name.
void JobConnectStation::TryConnectViaIncomingEndPointImpl()
{
    m_tries--;
    EndPoint *endPoint = TransportDirectory::FindIncomingEndPoint(GetStation().GetValue());
    if (endPoint == 0) {
        if (m_tries > 0) {
            SetStep(QUAZAL_STEP(JobConnectStation, TryConnectViaIncomingEndPointImpl));
            SleepFor(100);
        } else {
            SetStep(QUAZAL_STEP(JobConnectStation, SelectConnectionTechnique));
        }
        return;
    }
    m_pEndPoint = endPoint;
    Message message;
    message << GetLocalStation().GetValue();
    AppendHandle(&message, GetStation());
    m_result = ((EndPointCalls *)m_pEndPoint)->BeginConnect(message.GetBuffer(), 0, OnConnected,
        EndPoint::CallbackData(this), s_connectTimeout);
    if (m_result == false) {
        m_pEndPoint->ReleaseReference();
        m_pEndPoint = 0;
        if (m_tries > 0) {
            SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, TryConnectViaIncomingEndPointImpl,
                g_szTryConnectViaIncomingEndPointImpl2));
            SleepFor(100);
        } else {
            SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, SelectConnectionTechnique, g_szSelectConnectionTechnique2));
        }
    } else {
        AddReference();
        SetState(Suspended);
        SetStep(QUAZAL_STEP(JobConnectStation, ProcessIncomingConnectionResult));
    }
}

// JobConnectStation::DirectConnectViaURLs -- a text gives the name.
void JobConnectStation::DirectConnectViaURLs()
{
    m_connectCall.Reset();
    Message message;
    message << GetLocalStation().GetValue();
    AppendHandle(&message, GetStation());
    if (!ConnectToStation(&m_connectCall, message.GetBuffer(), 0, m_urls, &m_pEndPoint, s_connectTimeout)) {
        SetStep(QUAZAL_STEP(JobConnectStation, SelectConnectionTechnique));
    } else if (m_connectCall.GetState() == CallContext::CallInProgress) {
        SetState(Suspended);
        ResumeAfter(&m_connectCall,
            new (L"JobConnectStation.cpp", 0x175) QUAZAL_STEP(JobConnectStation, ProcessConnectionResult));
    } else {
        SetStep(QUAZAL_STEP_AGAIN(JobConnectStation, ProcessConnectionResult, g_szProcessConnectionResult2));
    }
}

// JobConnectStation::TryWaitingForIncomingEndPoint -- a text gives the name.
void JobConnectStation::TryWaitingForIncomingEndPoint()
{
    m_tries = 10;
    SetStep(QUAZAL_STEP(JobConnectStation, TryConnectViaIncomingEndPointImpl));
}

// JobConnectStation::AddJob -- a job that waits for the connection. The name is invented.
void JobConnectStation::AddJob(Job *job)
{
    job->AddReference();
    m_waitingJobs.push_back(job);
}

// JobConnectStation::TryConnectViaIncomingEndPoint -- a text gives the name.
void JobConnectStation::TryConnectViaIncomingEndPoint()
{
    SetStep(QUAZAL_STEP(JobConnectStation, TryConnectViaIncomingEndPointImpl));
    m_tries = 1;
}

// JobConnectStation::PrepareURLs -- a text gives the name.
void JobConnectStation::PrepareURLs()
{
    for (List<StationURL>::iterator i = m_urls.begin(); i != m_urls.end(); ++i) {
        (*i).SetStream(1);
        (*i).SetType(1);
    }
    SetStep(QUAZAL_STEP(JobConnectStation, DirectConnectViaURLs));
}

// JobConnectStation::AddOperation -- an operation that waits for the connection. The name is invented.
void JobConnectStation::AddOperation(Operation *operation)
{
    Job *job = new (L"JobConnectStation.cpp", 0x193) JobExecuteDelayedOperation(operation);
    job->SetState(Suspended);
    AddJob(job);
    Scheduler::GetInstance()->Queue(job, false);
}

// JobConnectStation::WaitForURLs -- a text gives the name.
void JobConnectStation::WaitForURLs()
{
    if (m_urlCall.GetState() == CallContext::CallInProgress) {
        SleepFor(50);
    } else {
        m_urlCall.unk_slot_8(0x200000);
        for (List<StationURL>::iterator i = m_urls.begin(); i != m_urls.end(); ++i) {
            (*i).Trace(0x200000);
        }
        SetStep(QUAZAL_STEP(JobConnectStation, PrepareURLs));
    }
}

// JobConnectStation::RetrieveURLs -- a text gives the name.
void JobConnectStation::RetrieveURLs()
{
    m_urlCall.ClearFlag(DOCallContext::FLAG_SYNCHRONOUS);
    m_urlCall.SetFlag(DOCallContext::FLAG_80);
    m_urlCall.SetFlag(DOCallContext::FLAG_TO_MASTER);
    SessionRef session(Session::GetCurrent());
    if (!session.IsValid()) {
        SetStep(QUAZAL_STEP(JobConnectStation, SelectConnectionTechnique));
    } else if (!session.GetObject()->CallRetrieveURLs(&m_urlCall, GetStation(), &m_urls)) {
        SetStep(QUAZAL_STEP(JobConnectStation, ConnectionFailed));
    } else {
        SetStep(QUAZAL_STEP(JobConnectStation, WaitForURLs));
    }
}

// JobConnectStation::TryConnectViaURLs -- a text gives the name.
void JobConnectStation::TryConnectViaURLs()
{
    if (StationManager::GetInstance()->GetURLs(m_station.GetHandle(), &m_urls)) {
        SetStep(QUAZAL_STEP(JobConnectStation, PrepareURLs));
    } else {
        SetStep(QUAZAL_STEP(JobConnectStation, RetrieveURLs));
    }
}

// JobConnectStation::JobConnectStation -- a job that connects to this station. Its own text gives the name.
JobConnectStation::JobConnectStation(DOHandle station)
    : StationJob(L"JobConnectStation", station), m_componentUse(NetworkControl::GetCurrent()->GetStationManager(), 0),
      m_urlCall(DOHandle(0), true), m_fetch(DOHandle(0), true)
{
    m_pEndPoint = 0;
    m_result = Result(RESULT_SUCCESS);
    m_bCompleting = false;
    AddTechnique(QUAZAL_STEP(JobConnectStation, TryConnectViaUndelete));
    AddTechnique(QUAZAL_STEP(JobConnectStation, TryConnectViaInitialEndPoint));
    AddTechnique(QUAZAL_STEP(JobConnectStation, TryConnectViaIncomingEndPoint));
    AddTechnique(QUAZAL_STEP(JobConnectStation, TryConnectViaURLs));
    AddTechnique(QUAZAL_STEP(JobConnectStation, TryWaitingForIncomingEndPoint));
    m_tries = 0;
    if (StationManager::GetInstance()->IsFaulty(GetStation())) {
        SetStep(QUAZAL_STEP(JobConnectStation, ConnectionFailed));
    } else {
        SetStep(QUAZAL_STEP(JobConnectStation, SelectConnectionTechnique));
    }
}

} // namespace Quazal
