// join_request_steps.cpp -- lets a station join the session step by step, from JobProcessJoinRequest.cpp
#include "job_process_join_request.h"

#include "dyn_run_time.h"
#include "id_generator.h"
#include "job_scheduler.h"
#include "join_session_operation.h"
#include "log.h"
#include "network_control.h"
#include "obj_dup_protocol.h"
#include "session_definition.h"
#include "station_manager.h"
#include "station_url.h"

namespace Quazal {

// JobProcessJoinRequest::JoinSuccess -- the job is done. A text gives the name.
void JobProcessJoinRequest::JoinSuccess()
{
    m_pOperation->End();
    SetState(Complete);
}

// JobProcessJoinRequest::~JobProcessJoinRequest -- lets the connection go.
JobProcessJoinRequest::~JobProcessJoinRequest()
{
    delete m_pInfo;
    delete m_pIdentification;
    delete m_pOperation;
    m_pEndPoint->RemoveUse();
}

// JobProcessJoinRequest::Trace -- writes the station and the connection to the log. The name is invented.
void JobProcessJoinRequest::Trace(unsigned int kinds) const
{
    StepSequenceJob::Trace(kinds);
    if (m_station.IsValid()) {
        m_station.GetObject()->Trace(kinds);
    }
    if (m_pEndPoint != 0) {
        m_pEndPoint->Trace(kinds);
    }
}

// JobProcessJoinRequest::AddStationToSession -- a text gives the name.
void JobProcessJoinRequest::AddStationToSession()
{
    SessionRef session(Session::GetCurrent());
    session.GetObject()->OnStationJoined(m_station.GetHandle());
    SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinSuccess));
}

// JobProcessJoinRequest::JoinDenied -- tells the station that it may not join. A text gives the name.
void JobProcessJoinRequest::JoinDenied()
{
    Message *answer = ObjDupProtocol::GetInstance()->MakeJoinResponse(3);
    ObjDupProtocol::GetInstance()->Send(m_pEndPoint, answer, 1);
    delete answer;
    if (m_station.IsValid()) {
        m_station.GetObject()->RemoveAsMaster();
        m_station.Release();
    }
    SetState(Complete);
}

// JobProcessJoinRequest::JoinFailed -- takes the station back. A text gives the name.
void JobProcessJoinRequest::JoinFailed()
{
    if (m_station.IsValid()) {
        m_station.GetObject()->RemoveAsMaster();
        m_station.Release();
    }
    SetState(Complete);
}

// JobProcessJoinRequest::OnConnected -- goes on when the connection stands or not. The name is invented.
void JobProcessJoinRequest::OnConnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    JobProcessJoinRequest *job = (JobProcessJoinRequest *)data.m_pointer;
    if (job->GetState() == Suspended) {
        job->CompleteConnection(result);
    }
    job->ReleaseReference();
}

// JobProcessJoinRequest::CompleteConnection -- goes on when the connection stands or not. The name is invented.
void JobProcessJoinRequest::CompleteConnection(Result result)
{
    if (result == false) {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinFailed));
    }
    SetReady();
}

// JobProcessJoinRequest::WaitForParticipating -- a text gives the name.
void JobProcessJoinRequest::WaitForParticipating()
{
    m_bJoining = true;
    if (m_station.GetObject()->GetState() == 1) {
        SleepFor(50);
        return;
    }
    if (m_station.GetObject()->GetState() == 3) {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, AddStationToSession));
    } else {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinFailed));
    }
}

// JobProcessJoinRequest::CheckStep -- gives up when the connection has gone. The name is invented.
void JobProcessJoinRequest::CheckStep()
{
    if (m_pEndPoint->IsOpen() && !m_pEndPoint->HasFailed()) {
        if (!m_bJoining && !NetworkControl::GetCurrent()->GetJoinComponent()->IsUsable()) {
            SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinFailed));
        }
    } else {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinFailed));
    }
}

// JobProcessJoinRequest::DuplicateOnSessionMaster -- the master of the session gets the station. A text gives the name.
void JobProcessJoinRequest::DuplicateOnSessionMaster()
{
    SessionRef session(Session::GetCurrent());
    if (session.GetObject()->IsADuplicationMaster()) {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, WaitForParticipating));
    } else {
        if (!m_station.GetObject()->IsADuplica()) {
            SleepFor(50);
            return;
        }
        m_station.GetObject()->AddDuplicaLocation(GetLocalStation(), session.GetObject()->GetMaster(), false,
            DOHandle(0));
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, WaitForParticipating));
    }
}

// JobProcessJoinRequest::MigrateStation -- the station becomes its own master. A text gives the name.
void JobProcessJoinRequest::MigrateStation()
{
    if (!m_station.GetObject()->StartMigration(m_station.GetHandle())) {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinFailed));
    } else {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, DuplicateOnSessionMaster));
    }
}

// JobProcessJoinRequest::WelcomeStation -- tells the station that it is in. A text gives the name.
void JobProcessJoinRequest::WelcomeStation()
{
    m_pOperation->Begin();
    m_station.GetObject()->LookForMaster();
    Message *answer = NetworkControl::GetCurrent()->GetObjDupProtocol()->MakeJoinResponse(1);
    *answer << m_station.GetHandle().GetValue();
    *answer << GetLocalStation().GetValue();
    StationManager::GetInstance()->WriteStations(answer);
    if (m_pInfo->HasFlag4()) {
        DynRunTime::s_pInstance.Get()->WriteParseTrees(answer);
    }
    bool sent = m_station.GetObject()->Send(answer, 1);
    delete answer;
    if (!sent) {
        m_station.GetObject()->ForgetMaster();
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinFailed));
    } else {
        m_station.GetObject()->Publish(FOREVER);
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, MigrateStation));
    }
}

// JobProcessJoinRequest::CompleteConnection -- a text gives the name.
void JobProcessJoinRequest::CompleteConnection()
{
    m_pEndPoint->AddUse();
    m_station.GetObject()->SetEndPoint(m_pEndPoint);
    SetStep(QUAZAL_STEP(JobProcessJoinRequest, WelcomeStation));
}

// JobProcessJoinRequest::InitiateConnection -- connects to the station. A text gives the name.
void JobProcessJoinRequest::InitiateConnection()
{
    Message message;
    message << GetLocalStation();
    message << m_station.GetHandle().GetValue();
    Result result = m_pEndPoint->Connect(message.GetBuffer(), 0, OnConnected, EndPoint::CallbackData(this),
        s_connectTimeout);
    if (result == false) {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinFailed));
    } else {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, CompleteConnection));
        SetState(Suspended);
        AddReference();
    }
}

// JobProcessJoinRequest::ApproveJoinOperation -- asks the program. A text gives the name.
void JobProcessJoinRequest::ApproveJoinOperation()
{
    if (m_pOperation == 0) {
        m_pOperation = new (L"JobProcessJoinRequest.cpp", 0xaf) JoinSessionOperation(m_station.GetObject());
    }
    JoinSessionOperation::Decide(m_pOperation);
    switch (m_pOperation->GetDecision()) {
    case JoinSessionOperation::DECISION_POSTPONED:
        SetState(Waiting);
        SetDelay(m_pOperation->GetDelay());
        break;
    case JoinSessionOperation::DECISION_APPROVED:
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, InitiateConnection));
        break;
    case JoinSessionOperation::DECISION_DENIED:
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinDenied));
        break;
    }
}

// JobProcessJoinRequest::CreateStation -- makes the object of the station. A text gives the name.
void JobProcessJoinRequest::CreateStation()
{
    unsigned int id = 0;
    IDGeneratorRef generator(StationData::GetNewHandle());
    if (!generator.GetObject()->GetID(&id, 0)) {
        SleepFor(50);
        return;
    }
    m_station = (Station *)DuplicatedObject::Create(StationClass::s_id, DOHandle(id));
    m_station.MakeStrong();
    m_station.GetObject()->SetIdentification(*m_pIdentification);
    m_station.GetObject()->m_dsStationState.Set(StationState::JoiningSession);
    m_station.GetObject()->m_dsConnectionInfo.AddURL(m_pEndPoint->GetURL()->GetText());
    m_pEndPoint->SetStation(m_station.GetHandle());
    SetStep(QUAZAL_STEP(JobProcessJoinRequest, ApproveJoinOperation));
}

// JobProcessJoinRequest::AuthenticateRequest -- compares the programs. A text gives the name.
void JobProcessJoinRequest::AuthenticateRequest()
{
    AuthenticationInfo own;
    if (own.Accepts(m_pInfo)) {
        if (m_pInfo->HasFlag4() && DynRunTime::s_pInstance.Get() == 0) {
            Log::Printf(LOG_ERROR, L"The joining process requests parse tree tranmission, but the DynRunTime extension "
                L"isn't registered in the current process.  Join request denied.");
            SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinDenied));
        } else {
            SetStep(QUAZAL_STEP(JobProcessJoinRequest, CreateStation));
        }
    } else {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinDenied));
    }
}

// JobProcessJoinRequest::CheckStationState -- a text gives the name.
void JobProcessJoinRequest::CheckStationState()
{
    StationRef local(GetLocalStation());
    if (!m_componentUse.IsValid()) {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinFailed));
    } else if (!Session::IsOpen()) {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinDenied));
    } else if (local.IsValid() && local.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)
        && local.GetObject()->GetState() == 3) {
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, AuthenticateRequest));
    } else {
        if (local.IsValid()) {
            local.GetObject()->Trace(4);
        }
        SetStep(QUAZAL_STEP(JobProcessJoinRequest, JoinDenied));
    }
}

// JobProcessJoinRequest::ReceivedRequest -- the first step. A text gives the name.
void JobProcessJoinRequest::ReceivedRequest()
{
    SetStep(QUAZAL_STEP(JobProcessJoinRequest, CheckStationState));
}

// JobProcessJoinRequest::JobProcessJoinRequest -- begins to deal with a request. A text gives the name.
JobProcessJoinRequest::JobProcessJoinRequest(EndPoint *endPoint, AuthenticationInfo *info,
    StationIdentification *identification)
    : StepSequenceJob(L"JobProcessJoinRequest"), m_componentUse(NetworkControl::GetCurrent()->GetJoinComponent(), 0)
{
    m_pEndPoint = endPoint;
    m_pEndPoint->AddUse();
    m_pInfo = info;
    m_pIdentification = identification;
    SetStep(QUAZAL_STEP(JobProcessJoinRequest, ReceivedRequest));
    SetTraceKinds(4);
    m_pOperation = 0;
    m_bJoining = false;
}

} // namespace Quazal
