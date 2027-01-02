// session_clock_pulse.cpp -- the job that asks the master of a session for the time
#include "session_clock_class.h"

namespace Quazal {

// SessionClock::JobSendPulse::JobSendPulse -- its text gives the name.
inline SessionClock::JobSendPulse::JobSendPulse() : Job(L"SessionClock::JobSendPulse")
{
}

// IsLocalStation -- whether a station is this one. The name is invented.
inline bool IsLocalStation(DOHandle station)
{
    return station == GetLocalStation();
}

// SessionClock::SendRequest -- asks the master for the time, unless a request is under way. The name is invented.
bool SessionClock::SendRequest()
{
    if (m_bRequesting) {
        return false;
    }
    m_bRequesting = true;
    m_lastRequest = Clock::GetLocalTime();
    RMCContext context(DOHandle(0), true);
    context.SetFlag(DOCallContext::FLAG_ONE_WAY | DOCallContext::FLAG_UNRELIABLE | DOCallContext::FLAG_10
        | DOCallContext::FLAG_TO_MASTER);
    bool bSent = CallSyncRequest(&context, Clock::GetLocalTime());
    m_bRequesting = false;
    return bSent;
}

// SessionClock::JobSendPulse::Prepare -- asks often at first and seldom later.
void SessionClock::JobSendPulse::Prepare()
{
    SessionClock *clock = SessionClock::s_instance.Get();
    clock->SendRequest();
    if (clock->m_sampleCount < SessionClock::s_averageCount) {
        SetState(Waiting);
        SetDelay(20);
    } else {
        SetState(Waiting);
        SetDelay(SessionClock::s_interval);
    }
}

// SessionClock::StartPulse -- starts the job that asks for the time. The name is invented.
void SessionClock::StartPulse()
{
    if (m_pPulse == 0) {
        m_pPulse = new (L"SessionClock.cpp", 0x169) JobSendPulse;
        m_pPulse->AddReference();
        Scheduler::GetInstance()->Queue(m_pPulse, false);
    }
}

// SessionClock::StopPulse -- ends the job that asks for the time. The name is invented.
void SessionClock::StopPulse()
{
    if (m_pPulse != 0) {
        Scheduler::GetInstance()->Remove(m_pPulse);
        m_pPulse->ReleaseReference();
        m_pPulse = 0;
    }
}

// SessionClock::unk_slot_9 -- a copy asks the master for the time, the master does not.
void SessionClock::unk_slot_9(Operation *operation)
{
    switch (operation->GetKind()) {
    case Operation::KIND_CHANGE_MASTER_STATION: {
        ChangeMasterStationOperation *change = ChangeMasterStationOperation::Cast(operation);
        if (IsLocalStation(change->GetNewMaster())) {
            StopPulse();
            m_bReady = true;
        }
        if (IsLocalStation(change->GetOldMaster())) {
            StartPulse();
        }
        break;
    }
    case Operation::KIND_REMOVE_FROM_STORE:
        if (m_pPulse != 0) {
            StopPulse();
        }
        break;
    case Operation::KIND_ADD_TO_STORE:
        if (IsADuplica()) {
            StartPulse();
        }
        break;
    }
}

} // namespace Quazal
