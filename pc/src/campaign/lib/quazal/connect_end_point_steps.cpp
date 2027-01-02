// connect_end_point_steps.cpp -- how the job that connects to a station starts and tries an address
//
// Each text stands in the image once for every use: these functions were compiled without string pooling.
#include "connect_end_point_job.h"

namespace Quazal {

// JobConnectEndPoint::TryCurrentURL -- a text gives the name.
void JobConnectEndPoint::TryCurrentURL()
{
    UpdateCurrentURL();
    EndPoint *endPoint = m_pManager->Open(&*m_url);
    if (endPoint == 0) {
        ++m_url;
        SetStep(QUAZAL_STEP(JobConnectEndPoint, TestCurrentURL));
        return;
    }
    m_pEndPoint = endPoint;
    EndPoint::CallbackData data(this);
    Result result = m_pEndPoint->Connect(m_pData, m_pAnswer, OnConnected, data, m_timeout);
    m_result = result;
    if (m_result == false) {
        m_pEndPoint->ReleaseReference();
        m_pEndPoint = 0;
        ++m_url;
        SetStep(QUAZAL_STEP(JobConnectEndPoint, TestCurrentURL));
        return;
    }
    AddReference();
    SetState(Suspended);
    SetStep(QUAZAL_STEP(JobConnectEndPoint, ProcessConnectionResult));
}

// JobConnectEndPoint::TestCurrentURL -- a text gives the name.
void JobConnectEndPoint::TestCurrentURL()
{
    if (m_url == m_urls.end()) {
        SetStep(QUAZAL_STEP(JobConnectEndPoint, SelectConnectionTechnique));
        return;
    }
    if (RootTransport::GetInstance()->GetTranslation() == 0) {
        SetStep(QUAZAL_STEP(JobConnectEndPoint, TryCurrentURL));
        return;
    }
    if (!m_url->IsPublic()) {
        SetStep(QUAZAL_STEP(JobConnectEndPoint, TryCurrentURL));
        return;
    }
    if (!m_url->IsTranslated()) {
        SetStep(QUAZAL_STEP(JobConnectEndPoint, TryCurrentURL));
        return;
    }
    SetStep(QUAZAL_STEP(JobConnectEndPoint, PrepareNATTraversal));
}

// JobConnectEndPoint::JobConnectEndPoint -- a job that tries the addresses one after the other.
JobConnectEndPoint::JobConnectEndPoint(ConnectionManager *manager, unsigned int callId, Buffer *data, Buffer *answer,
    const List<StationURL> &urls, EndPoint **result, Time deadline)
    : StepSequenceJob(L"JobConnectEndPoint"),
      m_componentUse(manager->GetComponent(), (int)L"JobConnectEndPoint"),
      m_urls(urls)
{
    m_deadline = deadline;
    m_callId = callId;
    SetTraceKinds(0x4000);
    m_pData = data;
    if (m_pData != 0) {
        m_pData->AddReference();
    }
    m_pAnswer = answer;
    if (m_pAnswer != 0) {
        m_pAnswer->AddReference();
    }
    m_ppResult = result;
    m_pManager = manager;
    m_url = m_urls.begin();
    m_pEndPoint = 0;
    m_result = Result(RESULT_SUCCESS);
    m_techniques.push_back(QUAZAL_STEP(JobConnectEndPoint, TryConnectViaURLs));
    SetStep(QUAZAL_STEP(JobConnectEndPoint, SortURLs));
    unk_b8 = 0;
    if (m_urls.size() != 0) {
        m_timeout = GetTimeLeft(m_deadline) / m_urls.size();
    } else {
        m_timeout = 0;
    }
}

} // namespace Quazal
