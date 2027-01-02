// master_election.cpp -- the election of a new master for one object of a station that has gone
#include "job_process_fault.h"

namespace Quazal {

// MasterElection::MasterElection -- an election that has not begun. The name is invented.
MasterElection::MasterElection()
    : m_formerMaster(0), m_master(0), m_call(DOHandle(0), true), m_referee(0)
{
    m_state = Ready;
}

// MasterElection::Trace -- shows the call while it runs. The name is invented.
void MasterElection::Trace(unsigned int kinds)
{
    switch (m_state) {
    case ElectionInProgress:
        m_call.unk_slot_8(kinds);
        break;
    }
}

// MasterElection::IsComplete -- whether the object has a master. The name is invented.
bool MasterElection::IsComplete() const
{
    return m_state == FaultProcessingComplete;
}

// MasterElection::GetStateName -- the text for the log. The name is invented.
const wchar_t *MasterElection::GetStateName() const
{
    switch (m_state) {
    case Ready:
        return L"Ready";
    case ElectionInProgress:
        return L"ElectionInProgress";
    case ElectionComplete:
        return L"ElectionComplete";
    case ConfirmingElection:
        return L"ConfirmingElection";
    case FaultProcessingComplete:
        return L"FaultProcessingComplete";
    default:
        return L"Unknown state";
    }
}

// MasterElection::Begin -- asks the referee for a new master. The name is invented.
void MasterElection::Begin(DuplicatedObject *object, PromotionReferee *referee)
{
    if (IsNew()) {
        m_formerMaster = object->GetMaster();
    }
    object->Trace(0x20);
    m_referee = referee->GetHandle();
    m_object = object;
    if (((PromotionRefereeCalls *)referee)->BeginElection(&m_call, &m_master, &m_generation, object->GetHandle(),
            m_formerMaster, object->GetGeneration())) {
        m_state = ElectionComplete;
    } else {
        m_state = ElectionInProgress;
    }
}

// MasterElection::ProcessElection -- looks at the answer of the referee. The name is invented.
void MasterElection::ProcessElection()
{
    switch (m_call.GetState()) {
    case CallContext::CallSuccess:
        m_state = ElectionComplete;
        break;
    case CallContext::CallInProgress:
        if (!m_call.IsLate()) {
            break;
        }
    case CallContext::CallFailure: {
        PromotionRefereeRef referee(m_referee);
        if (!referee.IsValid()) {
            m_state = FaultProcessingComplete;
            break;
        }
        m_call.Reset();
        m_state = Ready;
        Begin(m_object.Get(), referee.GetObject());
        break;
    }
    }
}

// MasterElection::ApplyElection -- gives the object its new master. The name is invented.
void MasterElection::ApplyElection()
{
    if (!m_object.Get()->RecoverFromFault(m_master, Generation(m_generation))) {
        PromotionRefereeRef referee(m_referee);
        if (!referee.IsValid()) {
            m_state = FaultProcessingComplete;
            return;
        }
        referee.GetObject()->CallDeclinePromotion(&m_call, GetObjectHandle(), m_formerMaster);
        m_state = DecliningPromotion;
    } else if (m_master == GetLocalStation()) {
        PromotionRefereeRef referee(m_referee);
        if (!referee.IsValid()) {
            m_state = FaultProcessingComplete;
            return;
        }
        m_call.ClearFlag(0x3e00);
        m_call.SetTargetStation(DOHandle(0));
        m_call.SetFlag(DOCallContext::FLAG_80);
        m_call.SetFlag(DOCallContext::FLAG_TO_MASTER);
        m_call.ClearFlag(DOCallContext::FLAG_SYNCHRONOUS);
        referee.GetObject()->CallConfirmElection(&m_call, GetObjectHandle(), m_formerMaster, m_master);
        m_state = ConfirmingElection;
    } else {
        m_state = FaultProcessingComplete;
    }
}

// MasterElection::Update -- whether the election has gone on. The name is invented.
bool MasterElection::Update()
{
    State before = m_state;
    switch (m_state) {
    case ElectionInProgress:
        ProcessElection();
        break;
    case ElectionComplete:
        ApplyElection();
        break;
    case ConfirmingElection:
        ProcessConfirmation();
        break;
    case FaultProcessingComplete:
        break;
    case DecliningPromotion:
        SetComplete();
        break;
    }
    return m_state != before ? true : false;
}

} // namespace Quazal
