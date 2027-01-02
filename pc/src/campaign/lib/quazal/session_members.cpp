// session_members.cpp -- what the session keeps, from Session.cpp
#include "session_class_views.h"

#include <wchar.h>

namespace Quazal {

// Session::GetCurrent -- the number of the session.
DOHandle Session::GetCurrent()
{
    return s_handle;
}

// Session::GetName -- the name that the station gave it that made it. The name is invented.
const wchar_t *Session::GetName() const
{
    return m_dsSessionInfo.GetName();
}

// Session::HoldStation -- keeps a station alive, if there is none yet. The name is invented.
void Session::HoldStation(DOHandle station)
{
    if (m_station.Get() == 0) {
        m_station = station;
    }
}

// Session::ReleaseStation -- lets the station go. The name is invented.
void Session::ReleaseStation()
{
    if (m_station.Get() != 0) {
        m_station.Release();
    }
}

// Session::SetState -- changes the state for all stations. The name is invented.
void Session::SetState(unsigned char state)
{
    m_dsSessionState.Set(state);
    DuplicatedObject::Update(&m_dsSessionState);
}

// Session::GetState -- how far the session has come. The name is invented.
unsigned char Session::GetState() const
{
    return m_dsSessionState.Get();
}

// Session::SetUserDefinedState -- changes the program's own state for all stations. The name is invented.
void Session::SetUserDefinedState(unsigned int state)
{
    m_dsUserDefinedState.Set(state);
    DuplicatedObject::Update(&m_dsUserDefinedState);
}

// Session::GetUserDefinedState -- the program's own state. The name is invented.
unsigned int Session::GetUserDefinedState() const
{
    return m_dsUserDefinedState.Get();
}

// Session::Trace -- writes the session to the log. The name is invented.
void Session::Trace(unsigned int kinds)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (Log::GetTraceLog()->HasLevel(kinds)) {
        DuplicatedObject::Trace(kinds);
        TraceIndent indent(2);
    }
}

// Session::Session -- a session without stations.
Session::Session() : m_leavingMaster(0), m_lastStation(0)
{
    m_leavingMaster = DOHandle(0);
    m_lastStation = DOHandle(0);
}

} // namespace Quazal
