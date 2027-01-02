// change_master_station_operation.cpp -- makes another station the master of an object
#include "object_operation.h"
#include "station_definition.h"

namespace Quazal {

// ChangeMasterStationOperation::ChangeMasterStationOperation -- notes the change. The name is invented.
ChangeMasterStationOperation::ChangeMasterStationOperation(DOHandle station, DuplicatedObject *object, DOHandle from,
    DOHandle to, Generation generation, List<DOHandle> *duplicas, unsigned int origin)
    : DOOperation(station, object), m_from(from), m_to(to), m_generation(generation)
{
    m_pDuplicas = duplicas;
    m_origin = origin;
}

// ChangeMasterStationOperation::Trace -- writes nothing.
void ChangeMasterStationOperation::Trace()
{
}

// ChangeMasterStationOperation::GetKind -- says what happens.
int ChangeMasterStationOperation::GetKind()
{
    return KIND_CHANGE_MASTER_STATION;
}

// ChangeMasterStationOperation::GetName -- the name in the trace log.
const wchar_t *ChangeMasterStationOperation::GetName()
{
    return L"ChangeMasterStation";
}

// ChangeMasterStationOperation::TraceDetails -- writes nothing. The name is invented.
void ChangeMasterStationOperation::TraceDetails(int event, unsigned int kinds)
{
}

// ChangeMasterStationOperation::Copy -- a second operation with the same change. The name is invented.
Operation *ChangeMasterStationOperation::Copy()
{
    return new (L"ChangeMasterStationOperation.cpp", 0x33) ChangeMasterStationOperation(m_station,
        m_target.Get(), m_from.GetHandle(), m_to.GetHandle(), m_generation, m_pDuplicas, m_origin);
}

// ChangeMasterStationOperation::GetNewStation -- the new master unless it is this station. The name is invented.
DOHandle ChangeMasterStationOperation::GetNewStation()
{
    if (m_to.IsValid() && m_to.GetObject()->IsADuplicationMaster()) {
        return DOHandle(0);
    }
    if (GetNewMaster() == GetLocalStation()) {
        return DOHandle(0);
    }
    return m_to.GetHandle();
}

} // namespace Quazal
