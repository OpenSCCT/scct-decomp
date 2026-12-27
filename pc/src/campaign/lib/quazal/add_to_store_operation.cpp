// add_to_store_operation.cpp -- makes an object known on this station
#include "object_operation.h"

namespace Quazal {

// AddToStoreOperation::AddToStoreOperation -- notes the object. The name is invented.
AddToStoreOperation::AddToStoreOperation(DOHandle station, DuplicatedObject *object, bool discovered, Message *message)
    : DOOperation(station, object)
{
    m_bDiscovered = discovered;
    m_pMessage = message;
}

// AddToStoreOperation::Trace -- writes nothing.
void AddToStoreOperation::Trace()
{
}

// AddToStoreOperation::GetKind -- says what happens.
int AddToStoreOperation::GetKind()
{
    return KIND_ADD_TO_STORE;
}

// AddToStoreOperation::GetName -- the name in the trace log.
const wchar_t *AddToStoreOperation::GetName()
{
    return L"AddToStore";
}

// AddToStoreOperation::TraceDetails -- writes nothing. The name is invented.
void AddToStoreOperation::TraceDetails(int event, unsigned int kinds)
{
}

} // namespace Quazal
