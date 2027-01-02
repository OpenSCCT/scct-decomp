// job_join_session_steps.cpp -- the steps that make this station a part of a session, from JobJoinSession.cpp
#include "join_session_job.h"

#include "do_class_list.h"
#include "job_scheduler.h"
#include "network_parts.h"
#include "obj_dup_protocol.h"
#include "quazal_step_again.h"
#include "session_definition.h"
#include "station_definition.h"
#include "system_component.h"

namespace Quazal {

// FAKEMATCH: the texts of QUAZAL_STEP once more; the original was built without string pooling, each text stands alone
extern const wchar_t g_szCompleteDisconnect2[];                 // "JobJoinSession::CompleteDisconnect"
// FAKEMATCH: the same for the third "JobJoinSession::CompleteDisconnect" of a function
extern const wchar_t g_szCompleteDisconnect3[];
// FAKEMATCH: the same for the second "JobJoinSession::JoinFailed" of a function
extern const wchar_t g_szJoinFailed2[];                         // "JobJoinSession::JoinFailed"
// FAKEMATCH: the same for the next "JobJoinSession::JoinFailed"
extern const wchar_t g_szJoinFailed3[];
// FAKEMATCH: the same for "JobJoinSession::WaitForJoinTermination"
extern const wchar_t g_szWaitForJoinTermination2[];
// FAKEMATCH: the same for the next "JobJoinSession::WaitForJoinTermination"
extern const wchar_t g_szWaitForJoinTermination3[];
// FAKEMATCH: the same for the next "JobJoinSession::WaitForJoinTermination"
extern const wchar_t g_szWaitForJoinTermination4[];
// FAKEMATCH: the same for the next "JobJoinSession::WaitForJoinTermination"
extern const wchar_t g_szWaitForJoinTermination5[];
// FAKEMATCH: the same for the next "JobJoinSession::WaitForJoinTermination"
extern const wchar_t g_szWaitForJoinTermination6[];
// FAKEMATCH: the same for "JobJoinSession::ProcessConnectionResult"
extern const wchar_t g_szProcessConnectionResult2[];

// AreWellKnownObjectsPresent -- whether the session and the other numbered objects exist. The name is invented.
bool AreWellKnownObjectsPresent();                                                      // 0x4b6320

// VIEW: the object that Core keeps at +0x10 and that looks after the end of the session. The names are invented.
class SessionKeeper : public RootObject {
public:
    static SessionKeeper *GetInstance();                                                // 0x4814a0

    SystemComponent *GetComponent() const { return m_pComponent; }

private:
    unsigned int unk_00[11];
    SystemComponent *m_pComponent;  // +0x2c
};

// VIEW: one more function of Station, to be joined with station_definition.h. The name is invented.
class StationWithState : public Station {
public:
    void SetState(unsigned short state);                                                // 0x47ed20
};

// GetJoinJobHolder -- the protocol as the keeper of the job. The name is invented.
inline JoinJobHolder *GetJoinJobHolder() { return (JoinJobHolder *)ObjDupProtocol::GetInstance(); }

// JobJoinSession::OnAccepted -- the other side lets this station in. The name is invented.
void JobJoinSession::OnAccepted(unsigned char answer, DOHandle station, DOHandle master)
{
    m_station = station;
    m_master = master;
    SetLocalStation(m_station);
    m_pEndPoint->SetContext(m_master.GetValue());
    ((StationManagerMaster *)StationManager::GetInstance())->SetMaster(m_master, m_pEndPoint);
    m_answer = answer;
}

// JobJoinSession::Trace -- shows the steps and the connection. The name is from the base class.
void JobJoinSession::Trace(unsigned int kinds) const
{
    StepSequenceJob::Trace(kinds);
    if (m_pEndPoint != 0) {
        m_pEndPoint->Trace(kinds);
    }
}

// operator!= -- whether a result has another code. The name is that of the operator.
bool operator!=(const Result &result, const ResultCode &code)
{
    ResultCode copy = code;
    return !(result == copy);
}

// JobJoinSession::OnResult -- goes on, whatever the result is. The name is invented.
void JobJoinSession::OnResult(Result result)
{
    result == false;
    SetState(Ready);
}

// JobJoinSession::SetCallState -- tells the call that waits for the job. The name is invented.
void JobJoinSession::SetCallState(CallContext::State state, Result result)
{
    CallContext *call = Core::GetInstance()->GetCallContextRegister()->Find(m_callId);
    if (call != 0) {
        call->SetState(state, result, true);
    }
}

// JobJoinSession::OnParticipants -- the other side has sent the addresses of the stations. The name is invented.
void JobJoinSession::OnParticipants(Message *message, bool known)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (known) {
        ParticipantAddresses *addresses = ParticipantAddresses::s_pInstance.Get();
        addresses->Clear();
        ReadParticipants(message, addresses->GetList());
        m_answer = ANSWER_PARTICIPANTS;
    } else {
        m_answer = ANSWER_UNKNOWN_SESSION;
    }
}

// JobJoinSession::CompleteJob -- the last step. The name is from the text beside it.
void JobJoinSession::CompleteJob()
{
    GetJoinJobHolder()->SetJoinJob(0);
    SetState(Complete);
    if (!(m_result == (ResultCode)RESULT_JOINED)) {
        ObjDupProtocol::GetInstance()->ClosePorts();
        SetCallState(CallContext::CallFailure, m_result);
        return;
    }
    StationRef local(GetLocalStation());
    ((StationWithState *)local.GetObject())->SetState(3);
    SetCallState(CallContext::CallSuccess, Result((ResultCode)RESULT_JOINED));
}

// JobJoinSession::OnEndPointResult -- a connection has changed. The name is invented.
void JobJoinSession::OnEndPointResult(EndPoint *endPoint, Result result, EndPoint::CallbackData &data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    JobJoinSession *job = (JobJoinSession *)data.m_pointer;
    job->OnResult(result);
    job->ReleaseReference();
}

// JobJoinSession::CompleteDisconnect -- the connection is closed. The name is from the text beside it.
void JobJoinSession::CompleteDisconnect()
{
    m_pEndPoint = 0;
    SetStep(QUAZAL_STEP(JobJoinSession, CompleteJob));
}

// JobJoinSession::JoinSuccess -- notes the result. The name is from the text beside it.
void JobJoinSession::JoinSuccess()
{
    m_result = (ResultCode)RESULT_JOINED;
    SetStep(QUAZAL_STEP(JobJoinSession, CompleteJob));
}

// JobJoinSession::InitiateDisconnect -- begins to close the connection. The name is from the text beside it.
void JobJoinSession::InitiateDisconnect()
{
    m_disconnectCall.Reset();
    if (!((StationDisconnector *)StationConnector::GetInstance())->Disconnect(&m_disconnectCall, m_pEndPoint)) {
        SetStep(QUAZAL_STEP(JobJoinSession, CompleteDisconnect));
        return;
    }
    if (m_disconnectCall.GetState() == CallContext::CallInProgress) {
        SetState(Suspended);
        ResumeAfter(&m_disconnectCall,
            new (L"JobJoinSession.cpp", 0x131) QUAZAL_STEP_AGAIN(JobJoinSession, CompleteDisconnect, g_szCompleteDisconnect2));
    } else {
        SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, CompleteDisconnect, g_szCompleteDisconnect3));
    }
}

// JobJoinSession::JoinFailed -- notes the result. The name is from the text beside it.
void JobJoinSession::JoinFailed()
{
    m_result = (ResultCode)RESULT_FAILED;
    if (m_pEndPoint == 0) {
        SetStep(QUAZAL_STEP(JobJoinSession, CompleteJob));
    } else {
        SetStep(QUAZAL_STEP(JobJoinSession, InitiateDisconnect));
    }
}

// JobJoinSession::WaitForJoinTermination -- waits for the objects of the session. The name is from the text beside it.
void JobJoinSession::WaitForJoinTermination()
{
    if (!m_pEndPoint->IsConnected()) {
        SetStep(QUAZAL_STEP(JobJoinSession, JoinFailed));
        return;
    }
    if (Session::GetRole() == Session::ROLE_NONE) {
        SleepFor(POLL_DELAY);
        SetStep(QUAZAL_STEP(JobJoinSession, WaitForJoinTermination));
        return;
    }
    SystemComponent *component = SessionKeeper::GetInstance()->GetComponent();
    component->Initialize();
    if (component->IsFaulty()) {
        SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, JoinFailed, g_szJoinFailed2));
        return;
    }
    if (!component->IsUsable()) {
        component->LogStatus(4);
        SleepFor(POLL_DELAY);
        SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, WaitForJoinTermination, g_szWaitForJoinTermination2));
        return;
    }
    if (!AreWellKnownObjectsPresent()) {
        SleepFor(POLL_DELAY);
        SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, WaitForJoinTermination, g_szWaitForJoinTermination3));
        return;
    }
    {
        StationRef local(GetLocalStation());
        if (!local.IsValid()) {
            SleepFor(POLL_DELAY);
            SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, WaitForJoinTermination, g_szWaitForJoinTermination4));
            return;
        }
    }
    if (StationManager::GetInstance()->GetState(StationManager::GetInstance()->GetMaster()) != 0) {
        SleepFor(POLL_DELAY);
        SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, WaitForJoinTermination, g_szWaitForJoinTermination5));
        return;
    }
    DOClassesTable *classes = DOClassesTable::GetInstance();
    unsigned int highest = classes->GetHighest();
    for (unsigned int i = 0; i <= highest; i++) {
        DOClass *description = classes->GetAt(i);
        if (description != 0) {
            DOHandle handle = description->GetNewHandle();
            RootRef generator(handle);
            if (!generator.IsValid()) {
                SleepFor(POLL_DELAY);
                SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, WaitForJoinTermination, g_szWaitForJoinTermination6));
                return;
            }
        }
    }
    SetStep(QUAZAL_STEP(JobJoinSession, JoinSuccess));
}

// JobJoinSession::JoinDenied -- notes the result. The name is from the text beside it.
void JobJoinSession::JoinDenied()
{
    m_result = (ResultCode)RESULT_DENIED;
    SetStep(QUAZAL_STEP(JobJoinSession, InitiateDisconnect));
}

// JobJoinSession::ProcessWelcome -- the other side has let this station in. The name is from the text beside it.
void JobJoinSession::ProcessWelcome()
{
    SetStep(QUAZAL_STEP(JobJoinSession, WaitForJoinTermination));
}

// JobJoinSession::WaitForResponse -- waits for an answer. The name is from the text beside it.
void JobJoinSession::WaitForResponse()
{
    switch (m_answer) {
    case ANSWER_WELCOME:
        SetStep(QUAZAL_STEP(JobJoinSession, ProcessWelcome));
        break;
    case ANSWER_NONE:
        if (!m_pEndPoint->IsConnected()) {
            SetStep(QUAZAL_STEP(JobJoinSession, JoinFailed));
            break;
        }
        if (GetRunCount() > POLL_LIMIT) {
            SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, JoinFailed, g_szJoinFailed2));
            break;
        }
        SleepFor(POLL_DELAY);
        break;
    case ANSWER_DENIED_2:
    case ANSWER_DENIED_3:
        SetStep(QUAZAL_STEP(JobJoinSession, JoinDenied));
        break;
    case ANSWER_PARTICIPANTS:
        SetStep(QUAZAL_STEP(JobJoinSession, TestConnection));
        break;
    case ANSWER_UNKNOWN_SESSION:
        SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, JoinFailed, g_szJoinFailed3));
        break;
    }
}

// JobJoinSession::SendJoinRequest -- asks to be let in. The name is from the text beside it.
void JobJoinSession::SendJoinRequest()
{
    m_answer = ANSWER_NONE;
    Message *message = NetworkControl::GetCurrent()->GetObjDupProtocol()->MakeJoinRequest();
    if (IsResult(NetworkControl::GetCurrent()->GetObjDupProtocol()->Send(m_pEndPoint, message, 1), false)) {
        SetStep(QUAZAL_STEP(JobJoinSession, JoinFailed));
    } else {
        SetStep(QUAZAL_STEP(JobJoinSession, WaitForResponse));
    }
    delete message;
}

// JobJoinSession::TestConnection -- tries the addresses of the stations. The name is from the text beside it.
void JobJoinSession::TestConnection()
{
    ParticipantAddresses *addresses = ParticipantAddresses::s_pInstance.Get();
    if (addresses->GetList()->size() != 0) {
        addresses->SetJob(this);
        if (addresses->Connect()) {
            SetState(Suspended);
            return;
        }
        addresses->SetJob(0);
        SetStep(QUAZAL_STEP(JobJoinSession, JoinFailed));
        return;
    }
    SetStep(QUAZAL_STEP(JobJoinSession, SendJoinRequest));
}

// JobJoinSession::OnAnswer -- a station has been reached or not. The name is invented.
void JobJoinSession::OnAnswer(bool accepted)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    ParticipantAddresses::s_pInstance.Get()->SetJob(0);
    if (accepted) {
        SetStep(QUAZAL_STEP(JobJoinSession, SendJoinRequest));
    } else {
        SetStep(QUAZAL_STEP(JobJoinSession, JoinFailed));
    }
    SetState(Ready);
}

// JobJoinSession::ProcessConnectionResult -- the connection is open or not. The name is from the text beside it.
void JobJoinSession::ProcessConnectionResult()
{
    if (m_connectCall.GetState() == CallContext::CallSuccess) {
        SetStep(QUAZAL_STEP(JobJoinSession, SendGetParticipantsRequest));
    } else {
        SetStep(QUAZAL_STEP(JobJoinSession, JoinFailed));
    }
}

// JobJoinSession::InitiateConnection -- begins to open the connection. The name is from the text beside it.
void JobJoinSession::InitiateConnection()
{
    m_connectCall.Reset();
    {
        ScopedLock lock(AddressedTransport::GetInstance()->GetAddresses()->GetLock());
        for (List<StationURL>::iterator i = AddressedTransport::GetInstance()->GetAddresses()->GetURLs().begin();
             i != AddressedTransport::GetInstance()->GetAddresses()->GetURLs().end(); ++i) {
            (*i).Trace(0x4000);
        }
    }
    Message message;
    message << GetLocalStation().GetValue();
    message << 0u;
    if (!ConnectToStation(&m_connectCall, message.GetBuffer(), 0, m_urls, &m_pEndPoint,
            JobConnectStation::GetConnectTimeout())) {
        SetStep(QUAZAL_STEP(JobJoinSession, JoinFailed));
        return;
    }
    if (m_connectCall.GetState() == CallContext::CallInProgress) {
        SetState(Suspended);
        ResumeAfter(&m_connectCall,
            new (L"JobJoinSession.cpp", 0x58) QUAZAL_STEP(JobJoinSession, ProcessConnectionResult));
    } else {
        SetStep(QUAZAL_STEP_AGAIN(JobJoinSession, ProcessConnectionResult, g_szProcessConnectionResult2));
    }
}

// JobJoinSession::JobJoinSession -- a job for the session at these addresses. Its own text gives the name.
JobJoinSession::JobJoinSession(const List<StationURL> &urls, unsigned int callId)
    : StepSequenceJob(L"JobJoinSession"), m_station(0), m_master(0)
{
    m_urls = urls;
    for (List<StationURL>::iterator i = m_urls.begin(); i != m_urls.end(); ++i) {
        if ((*i).GetPort() == 0) {
            (*i).SetPort(AddressedTransport::GetInstance()->GetWellKnownPort());
        }
        (*i).SetStream(1);
        (*i).SetType(1);
    }
    m_pEndPoint = 0;
    m_answer = ANSWER_NONE;
    unk_98 = 0;
    m_callId = callId;
    GetJoinJobHolder()->SetJoinJob(this);
    SetTraceKinds(4);
    SetStep(QUAZAL_STEP(JobJoinSession, InitiateConnection));
    m_result = (ResultCode)RESULT_PENDING;
}

// JobJoinSession::~JobJoinSession -- nothing of its own.
JobJoinSession::~JobJoinSession()
{
}

} // namespace Quazal
