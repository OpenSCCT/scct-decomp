// connect_end_point_job.cpp -- connects to a station by one of its addresses, from JobConnectEndPoint.cpp
#include "connect_end_point_job.h"

namespace Quazal {

// JobConnectEndPoint::IsCancelled -- whether nobody waits for the connection any more. The name is invented.
inline bool JobConnectEndPoint::IsCancelled()
{
    if (Core::GetInstance()->GetCallContextRegister()->Find(m_callId) == 0) {
        return true;
    }
    m_pManager->IsTerminating();
    return false;
}

// JobConnectEndPoint::SetConnectionResult -- lets the job go on. The name is invented.
inline void JobConnectEndPoint::SetConnectionResult(Result result)
{
    Trace(GetTraceKinds());
    m_result = result;
    SetState(Ready);
    ReleaseReference();
}

// JobConnectEndPoint::Trace -- writes the addresses to the log. The name is invented.
void JobConnectEndPoint::Trace(unsigned int kinds) const
{
    StepSequenceJob::Trace(kinds);
    for (List<StationURL>::const_iterator i = m_urls.begin(); i != m_urls.end(); ++i) {
    }
}

// JobConnectEndPoint::CheckResume -- asks whether somebody waits while the job sleeps. The name is invented.
void JobConnectEndPoint::CheckResume()
{
    if (IsCancelled()) {
        return;
    }
}

// JobConnectEndPoint::OnConnected -- goes on when the connection stands or not. The name is invented.
void JobConnectEndPoint::OnConnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    JobConnectEndPoint *job = (JobConnectEndPoint *)data.m_pointer;
    if (job->GetState() == Suspended) {
        job->SetConnectionResult(result);
    }
}

// JobConnectEndPoint::UpdateCurrentURL -- takes the port that the translation reports. The name is invented.
bool JobConnectEndPoint::UpdateCurrentURL()
{
    if (RootTransport::GetInstance()->GetTranslation() != 0) {
        StationURL current;
        if (RootTransport::GetInstance()->GetTranslation()->GetCurrentURL(&*m_url, &current)
            && m_url->GetPort() != current.GetPort()) {
            m_url->SetPort(current.GetPort());
            return true;
        }
    }
    return false;
}

// JobConnectEndPoint::EndCall -- tells the caller how it went. The name is invented.
void JobConnectEndPoint::EndCall(CallContext::State state, Result result)
{
    CallContextRegister *calls = Core::GetInstance()->GetCallContextRegister();
    CallContext *context = calls->Find(m_callId);
    if (context != 0) {
        context->SetState(state, result, true);
    }
}

// JobConnectEndPoint::ConnectionFailed -- a text gives the name.
void JobConnectEndPoint::ConnectionFailed()
{
    EndCall(CallContext::CallFailure, Result((ResultCode)0x80050002));
    SetState(Complete);
}

// JobConnectEndPoint::ConnectionCancelled -- a text gives the name.
void JobConnectEndPoint::ConnectionCancelled()
{
    EndCall(CallContext::CallCancelled, Result((ResultCode)0x80010004));
    SetState(Complete);
}

// JobConnectEndPoint::ConnectionSucceeded -- a text gives the name.
void JobConnectEndPoint::ConnectionSucceeded()
{
    if (m_url->GetCID() != 0) {
        m_pEndPoint->SetContext(m_url->GetCID());
    }
    *m_ppResult = m_pEndPoint;
    EndCall(CallContext::CallSuccess, Result(RESULT_SUCCESS));
    SetState(Complete);
}

// JobConnectEndPoint::CheckStep -- ends the job when nobody waits for it. The name is invented.
void JobConnectEndPoint::CheckStep()
{
    if (IsCancelled()) {
        SetStep(QUAZAL_STEP(JobConnectEndPoint, ConnectionCancelled));
    }
}

// JobConnectEndPoint::SelectConnectionTechnique -- a text gives the name.
void JobConnectEndPoint::SelectConnectionTechnique()
{
    if (m_techniques.size() == 0) {
        SetStep(QUAZAL_STEP(JobConnectEndPoint, ConnectionFailed));
    } else {
        SetStep(m_techniques.front());
        m_techniques.pop_front();
    }
}

// JobConnectEndPoint::ProcessConnectionResult -- a text gives the name.
void JobConnectEndPoint::ProcessConnectionResult()
{
    if (m_result == true) {
        SetStep(QUAZAL_STEP(JobConnectEndPoint, ConnectionSucceeded));
        return;
    }
    m_pEndPoint->ReleaseReference();
    m_pEndPoint = 0;
    if (RootTransport::GetInstance()->GetTranslation() != 0) {
        SetStep(QUAZAL_STEP(JobConnectEndPoint, CheckForUpdatedURL));
    } else {
        ++m_url;
        SetStep(QUAZAL_STEP(JobConnectEndPoint, TestCurrentURL));
    }
}

// JobConnectEndPoint::~JobConnectEndPoint -- lets the two buffers go.
JobConnectEndPoint::~JobConnectEndPoint()
{
    if (m_pData != 0) {
        m_pData->ReleaseReference();
    }
    if (m_pAnswer != 0) {
        m_pAnswer->ReleaseReference();
    }
}

// JobConnectEndPoint::SortURLs -- the best address first. A text gives the name.
void JobConnectEndPoint::SortURLs()
{
    RootTransport::GetInstance()->SortURLs(&m_urls);
    m_url = m_urls.begin();
    SetStep(QUAZAL_STEP(JobConnectEndPoint, SelectConnectionTechnique));
}

// JobConnectEndPoint::PrepareNATTraversal -- a text gives the name.
void JobConnectEndPoint::PrepareNATTraversal()
{
    RootTransport::GetInstance()->GetTranslation()->Prepare(&*m_url);
    SetStep(QUAZAL_STEP(JobConnectEndPoint, TryCurrentURL));
}

// JobConnectEndPoint::CheckForUpdatedURL -- a text gives the name.
void JobConnectEndPoint::CheckForUpdatedURL()
{
    StationURL current;
    if (!UpdateCurrentURL()) {
        ++m_url;
    }
    SetStep(QUAZAL_STEP(JobConnectEndPoint, TestCurrentURL));
}

// JobConnectEndPoint::TryConnectViaURLs -- a text gives the name.
void JobConnectEndPoint::TryConnectViaURLs()
{
    SetStep(QUAZAL_STEP(JobConnectEndPoint, TestCurrentURL));
}

} // namespace Quazal
