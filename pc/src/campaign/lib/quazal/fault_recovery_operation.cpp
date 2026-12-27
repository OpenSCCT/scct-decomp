// fault_recovery_operation.cpp -- a station takes over an object whose master has gone
#include "object_operation.h"

namespace Quazal {

// FaultRecoveryOperation::FaultRecoveryOperation -- notes the new master. The name is invented.
FaultRecoveryOperation::FaultRecoveryOperation(DuplicatedObject *object, DOHandle master, Generation generation)
    : DOOperation(GetLocalStation(), object), m_master(master), m_generation(generation)
{
}

// FaultRecoveryOperation::Trace -- writes nothing.
void FaultRecoveryOperation::Trace()
{
}

// FaultRecoveryOperation::GetKind -- says what happens.
int FaultRecoveryOperation::GetKind()
{
    return KIND_FAULT_RECOVERY;
}

// FaultRecoveryOperation::GetName -- the name in the trace log.
const wchar_t *FaultRecoveryOperation::GetName()
{
    return L"FaultRecovery";
}

// FaultRecoveryOperation::TraceDetails -- writes nothing. The name is invented.
void FaultRecoveryOperation::TraceDetails(int event, unsigned int kinds)
{
}

// FaultRecoveryOperation::ChangesObject -- leaves the data alone. The name is invented.
bool FaultRecoveryOperation::ChangesObject()
{
    return false;
}

// FaultRecoveryOperation::Concerns -- leaves the data alone. The name is invented.
bool FaultRecoveryOperation::Concerns(unsigned char dataSet)
{
    return false;
}

} // namespace Quazal
