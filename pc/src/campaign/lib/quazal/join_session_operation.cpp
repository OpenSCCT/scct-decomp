// join_session_operation.cpp -- a station joins the session
#include "join_session_operation.h"

namespace Quazal {

// JoinSessionOperation::JoinSessionOperation -- nobody has decided yet.
JoinSessionOperation::JoinSessionOperation(Station *station)
    : SessionOperation(GetLocalStation())
{
    m_station = station;
    m_decision = DECISION_NONE;
}


// JoinSessionOperation::Approve -- the station may join. The name is invented.
void JoinSessionOperation::Approve()
{
    m_decision = DECISION_APPROVED;
}

// JoinSessionOperation::Deny -- the station may not join. The name is invented.
void JoinSessionOperation::Deny()
{
    m_decision = DECISION_DENIED;
}

// JoinSessionOperation::Postpone -- the decision comes later. The name is invented.
void JoinSessionOperation::Postpone(unsigned int milliseconds)
{
    m_decision = DECISION_POSTPONED;
    m_delay = milliseconds;
}

// JoinSessionOperation::Trace -- the name is invented.
void JoinSessionOperation::Trace()
{
}

// JoinSessionOperation::GetKind -- the name is invented.
int JoinSessionOperation::GetKind()
{
    return KIND_JOIN_SESSION;
}

// JoinSessionOperation::GetName -- the name is invented.
const wchar_t *JoinSessionOperation::GetName()
{
    return L"JoinSession";
}

// JoinSessionOperation::~JoinSessionOperation -- releases the station.
JoinSessionOperation::~JoinSessionOperation()
{
}

} // namespace Quazal
