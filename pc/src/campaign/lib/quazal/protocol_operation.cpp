// protocol_operation.cpp -- the work on a call of a protocol
#include "protocol_callbacks.h"

namespace Quazal {

// ProtocolOperation::Postpone -- the protocol wants to be asked again later. The name is invented.
void ProtocolOperation::Postpone(unsigned int duration)
{
    m_bPostponed = true;
    m_postponement = duration;
}

// ProtocolOperation::Begin -- one more attempt. The name is invented.
void ProtocolOperation::Begin()
{
    ++m_dispatchCount;
    m_bPostponed = false;
    m_result = Result(RESULT_SUCCESS);
}

// ProtocolOperation::unk_4d5ce0 -- the use of the handle is not known.
void ProtocolOperation::unk_4d5ce0(const DOHandle &handle)
{
    unk_18 = handle;
}

// ProtocolOperation::unk_4d5cf0 -- the use of the handle is not known.
const DOHandle &ProtocolOperation::unk_4d5cf0() const
{
    return unk_18;
}

// ProtocolOperation::GetDispatchCount -- the number of attempts. The name is invented.
unsigned int ProtocolOperation::GetDispatchCount() const
{
    return m_dispatchCount;
}

// ProtocolOperation::ProtocolOperation -- nothing has been tried yet.
ProtocolOperation::ProtocolOperation()
    : Operation(0)
{
    m_dispatchCount = 0;
    m_bPostponed = false;
    m_postponement = 0;
}

// ProtocolOperation::~ProtocolOperation -- has nothing to do.
ProtocolOperation::~ProtocolOperation()
{
}

// ProtocolOperation::GetKind -- the kind of the operation. The name is invented.
int ProtocolOperation::GetKind()
{
    return 0xd;
}

// ProtocolOperation::GetName -- the name of the kind. The name of the function is invented.
const wchar_t *ProtocolOperation::GetName()
{
    return L"CallProtocolMethod";
}

// ProtocolOperation::Trace -- does nothing in this build. The name is invented.
void ProtocolOperation::Trace()
{
}

// ProtocolOperation::TraceDetails -- does nothing in this build. The name is invented.
void ProtocolOperation::TraceDetails(int, unsigned int)
{
}

} // namespace Quazal
