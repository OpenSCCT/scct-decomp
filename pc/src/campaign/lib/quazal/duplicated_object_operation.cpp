// duplicated_object_operation.cpp -- what the operations of duplicated objects have in common
#include "object_operation.h"

namespace Quazal {

// DOOperation::DOOperation -- notes the object. The name is invented.
DOOperation::DOOperation(DOHandle station, DuplicatedObject *object) : Operation(0)
{
    m_target = object;
    if (station != DOHandle(0)) {
        m_station = station;
    } else {
        m_station = GetLocalStation();
    }
    m_bHandled = false;
}

// DOOperation::DOOperation -- notes the number of the object. The name is invented.
DOOperation::DOOperation(DOHandle station, DOHandle object) : Operation(station.GetValue())
{
    DORef target(object);
    m_target = target;
}

// DOOperation::~DOOperation -- drops the reference to the object. The name is invented.
DOOperation::~DOOperation()
{
}

} // namespace Quazal
