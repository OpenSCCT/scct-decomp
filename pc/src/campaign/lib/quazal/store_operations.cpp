// store_operations.cpp -- forgets objects
#include "object_operation.h"

namespace Quazal {

// RemoveFromStoreOperation::RemoveFromStoreOperation -- notes the object to forget. The name is invented.
RemoveFromStoreOperation::RemoveFromStoreOperation(DOHandle station, DuplicatedObject *object, bool a, bool notify)
    : DOOperation(station, object)
{
    m_b20 = a;
    m_bNotify = notify;
}

// RemoveFromStoreOperation::Trace -- writes nothing.
void RemoveFromStoreOperation::Trace()
{
}

// RemoveFromStoreOperation::GetKind -- says what happens.
int RemoveFromStoreOperation::GetKind()
{
    return KIND_REMOVE_FROM_STORE;
}

// RemoveFromStoreOperation::GetName -- the name in the trace log.
const wchar_t *RemoveFromStoreOperation::GetName()
{
    return L"RemoveFromStore";
}

// RemoveFromStoreOperation::TraceDetails -- writes nothing. The name is invented.
void RemoveFromStoreOperation::TraceDetails(int event, unsigned int kinds)
{
}

} // namespace Quazal
