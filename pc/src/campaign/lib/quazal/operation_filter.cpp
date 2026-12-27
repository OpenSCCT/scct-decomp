// operation_filter.cpp -- lets the program refuse operations
#include "log.h"
#include "operation_callbacks.h"

namespace Quazal {

// OperationFilter::OperationFilter -- accepts everything. The name is invented.
OperationFilter::OperationFilter() : InstanceControl(INDEX_OPERATION_FILTER)
{
    m_decision = 0;
    m_notice = 0;
    m_bLocalOnly = true;
}

// OperationFilter::~OperationFilter -- leaves the table. The name is invented.
OperationFilter::~OperationFilter()
{
}

// OperationFilter::SetDecision -- says who decides. The name is invented.
void OperationFilter::SetDecision(Decision decision)
{
    m_decision = decision;
}

// OperationFilter::SetNotice -- says who hears about refused operations. The name is invented.
void OperationFilter::SetNotice(Notice notice)
{
    m_notice = notice;
}

// OperationFilter::Decide -- whether the operation may go on. The name is invented.
bool OperationFilter::Decide(Operation *operation)
{
    if (m_bLocalOnly && operation->GetStation() == GetLocalStation()) {
        return true;
    }
    if (m_decision == 0) {
        return true;
    }
    if (m_decision(operation)) {
        return true;
    }
    return false;
}

// OperationFilter::Accepts -- asks the program and tells it about a refusal. The name is invented.
bool OperationFilter::Accepts(Operation *operation)
{
    if (!Decide(operation)) {
        Log::Printf(3, L"An operation has been denied.");
        operation->TraceEvent(Operation::EVENT_DENIED);
        if (m_notice != 0) {
            m_notice(operation);
        }
        return false;
    }
    return true;
}

} // namespace Quazal
