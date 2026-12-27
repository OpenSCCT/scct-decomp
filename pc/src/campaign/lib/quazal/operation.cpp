// operation.cpp -- what all operations have in common
#include "log.h"
#include "object_operation.h"

namespace Quazal {

// Operation::Operation -- notes where the operation comes from.
Operation::Operation(unsigned int station) : m_userValue(0), m_station(station)
{
    m_bDenied = false;
}

// Operation::GetEventName -- the text for the trace log. The name is invented.
const wchar_t *Operation::GetEventName(int event) const
{
    switch (event) {
    case EVENT_BEGIN:
        return L"begin operation";
    case EVENT_END:
        return L"end operation";
    case EVENT_APPROVED:
        return L"approved operation";
    case EVENT_DENIED:
        return L"denied operation";
    case EVENT_CUSTOM:
        return L"custom trace";
    default:
        return L"invalid event";
    }
}

// Operation::GetUserValue -- what the object has kept in the operation. The name is invented.
Operation::UserValue Operation::GetUserValue() const
{
    return m_userValue;
}

// Operation::SetUserValue -- keeps something in the operation. The name is invented.
void Operation::SetUserValue(UserValue value)
{
    m_userValue = value;
}

// Operation::TraceEvent -- writes to the trace log if the program wants to see operations. The name is invented.
void Operation::TraceEvent(int event)
{
    if (Log::GetTraceLog()->IsTraced(Log::TRACE_OPERATIONS)) {
        if (s_traceFilter == 0 || s_traceFilter(this)) {
            TraceDetails(event, Log::TRACE_OPERATIONS);
        }
    }
}

// Operation::TraceNow -- writes to the trace log at the wish of the program. The name is invented.
void Operation::TraceNow(unsigned int kinds)
{
    TraceDetails(EVENT_CUSTOM, kinds);
}

} // namespace Quazal
