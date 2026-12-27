// change_dup_set_operation.cpp -- changes the stations that have a copy of an object
#include "object_operation.h"

namespace Quazal {

// ChangeDupSetOperation::SetCallId -- notes the call that asks for the change. The name is invented.
void ChangeDupSetOperation::SetCallId(unsigned short id)
{
    m_callId = id;
}

// ChangeDupSetOperation::ChangeDupSetOperation -- notes the change. The name is invented.
ChangeDupSetOperation::ChangeDupSetOperation(DOHandle caller, DuplicatedObject *object, DOHandle station, bool add,
    unsigned int flags)
    : DOOperation(caller, object), m_changed(station)
{
    m_bAdd = add;
    m_flags = flags;
    m_callId = 0;
    m_b34 = true;
}

// ChangeDupSetOperation::Trace -- writes nothing.
void ChangeDupSetOperation::Trace()
{
}

// ChangeDupSetOperation::GetKind -- says what happens.
int ChangeDupSetOperation::GetKind()
{
    return KIND_CHANGE_DUP_SET;
}

// ChangeDupSetOperation::GetName -- the name in the trace log.
const wchar_t *ChangeDupSetOperation::GetName()
{
    return L"ChangeDupSet";
}

// ChangeDupSetOperation::TraceDetails -- writes nothing. The name is invented.
void ChangeDupSetOperation::TraceDetails(int event, unsigned int kinds)
{
}

// ChangeDupSetOperation::GetNewStation -- the station that gets a copy, or 0. The name is invented.
DOHandle ChangeDupSetOperation::GetNewStation()
{
    if (m_bAdd) {
        return m_changed.GetHandle();
    }
    return DOHandle(0);
}

// ChangeDupSetOperation::Copy -- a second operation with the same change. The name is invented.
Operation *ChangeDupSetOperation::Copy()
{
    ChangeDupSetOperation *copy = new (L"ChangeDupSetOperation.cpp", 0x2d) ChangeDupSetOperation(m_station,
        m_target.Get(), m_changed.GetHandle(), m_bAdd, m_flags);
    copy->m_b34 = m_b34;
    copy->m_callId = m_callId;
    return copy;
}

} // namespace Quazal
