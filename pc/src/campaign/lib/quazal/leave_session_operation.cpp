// leave_session_operation.cpp -- a station leaves the session
#include "object_operation.h"
#include "station_definition.h"

namespace Quazal {

// VIEW: SessionOperation and the whole of LeaveSessionOperation, to be joined with join_session_operation.h
class SessionOperation : public Operation {
public:
    SessionOperation(DOHandle station);                                                 // 0x4ae3a0
};

// A station leaves the session. The names are invented.
class LeaveSessionOperation : public SessionOperation {
public:
    LeaveSessionOperation(Station *station);                                            // 0x4b1760
    virtual ~LeaveSessionOperation();
    virtual int GetKind();
    virtual const wchar_t *GetName();
    virtual void Trace();
    virtual void TraceDetails(int event, unsigned int kinds);

    Station *GetStation();

private:
    DORefOf<Station, StationClass> m_station;   // +0x10
};

// LeaveSessionOperation::LeaveSessionOperation -- the departure of this station. The name is invented.
LeaveSessionOperation::LeaveSessionOperation(Station *station)
    : SessionOperation(GetLocalStation())
{
    m_station = station;
}

// LeaveSessionOperation::GetKind -- the number of the class. The name is invented.
int LeaveSessionOperation::GetKind()
{
    return 0xc;
}

// LeaveSessionOperation::GetName -- the text gives the class its name.
const wchar_t *LeaveSessionOperation::GetName()
{
    return L"LeaveSession";
}

// LeaveSessionOperation::GetStation -- the station that leaves. The name is invented.
Station *LeaveSessionOperation::GetStation()
{
    return m_station.GetObject();
}

// LeaveSessionOperation::TraceDetails -- shows the station. The name is from the base class.
void LeaveSessionOperation::TraceDetails(int event, unsigned int kinds)
{
    m_station.GetObject()->Trace(kinds);
}

} // namespace Quazal
