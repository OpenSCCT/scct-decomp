// operation_filter_decision.cpp -- asks the program whether an operation may go on
#include "operation_callbacks.h"

#include "log.h"

namespace Quazal {

// FAKEMATCH: DOHandle, which has a destructor in the original
class StationHandle {
public:
    StationHandle(const StationHandle &other) { m_value = other.m_value; }
    ~StationHandle() {}

    bool operator==(const StationHandle &other) const { return m_value == other.m_value; }

private:
    unsigned int m_value;
};

// FAKEMATCH: DOHandle GetLocalStation(), for the sake of the destructor
StationHandle GetThisStation();                                                         // 0x47dab0

// VIEW: part of Operation, to be joined with object_operation.h
class StationOperation : public RootObject {
public:
    StationHandle GetStation() const { return m_station; }

private:
    unsigned int unk_00[3];
    StationHandle m_station;        // +0x0c
};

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

// OperationFilter::Decide -- whether the operation may go on. The name is invented.
bool OperationFilter::Decide(Operation *operation)
{
    if (m_bLocalOnly && ((StationOperation *)operation)->GetStation() == GetThisStation()) {
        return true;
    }
    if (m_decision == 0 || m_decision(operation)) {
        return true;
    }
    return false;
}

} // namespace Quazal
