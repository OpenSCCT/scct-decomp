// station_state.cpp -- how far a station has come
#include "station_definition.h"

#include "log.h"
#include "obj_dup_protocol.h"

namespace Quazal {

// StationState::BeforeOperation -- keeps the state in an operation that brings a new one. The name is invented.
void StationState::BeforeOperation(Operation *operation)
{
    if (operation->GetKind() == Operation::KIND_UPDATE_DATA_SET) {
        operation->SetUserValue(m_state);
    }
}

// StationState::CheckTransition -- takes the old state back if the new one may not follow it. The name is invented.
void StationState::CheckTransition(unsigned short from, unsigned short to)
{
    if (from == Unknown || from == to) {
        return;
    }
    if (from == JoiningSession && (to == Participating || to == LeavingOnFault)) {
        return;
    }
    if (from == CreatingSession && to == Participating) {
        return;
    }
    if (from == Participating && (to == Leaving || to == LeavingOnFault)) {
        return;
    }
    if (from == Leaving && to == LeavingOnFault) {
        return;
    }
    m_state = from;
}

// StationState::GetStateName -- the text of a state for the log. The name is invented.
const wchar_t *StationState::GetStateName(unsigned short state)
{
    switch (state) {
    case Unknown:
        return L"Unknown";
    case JoiningSession:
        return L"JoiningSession";
    case CreatingSession:
        return L"CreatingSession";
    case Participating:
        return L"Participating";
    case Leaving:
        return L"Leaving";
    case LeavingOnFault:
        return L"LeavingOnFault";
    }
    Log::Printf(LOG_CRITICAL, L"About to ASSERT.  Converting invalid state %d to a string", state);
    return L"invalid state";
}

// StationState::StationState -- nothing is known yet.
StationState::StationState()
{
    m_pStation = 0;
    m_state = Unknown;
}

// StationState::Set -- changes the state and gives the old one back. The name is invented.
StationState::State StationState::Set(State state)
{
    State old = (State)m_state;
    m_state = (unsigned short)state;
    return old;
}

// StationState::AfterOperation -- looks at a new state. A fault goes to the job for it. The name is invented.
void StationState::AfterOperation(Operation *operation)
{
    if (operation->GetKind() == Operation::KIND_UPDATE_DATA_SET) {
        CheckTransition((unsigned short)operation->GetUserValue().m_value, m_state);
        if (m_state == LeavingOnFault) {
            ObjDupProtocol::ProcessFault(m_pStation->GetHandle());
        }
    }
}

} // namespace Quazal
