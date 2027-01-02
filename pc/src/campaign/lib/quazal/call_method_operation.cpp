// call_method_operation.cpp -- the call of a method that has arrived from another station
#include "job_scheduler.h"
#include "last_error.h"
#include "network_lock.h"
#include "obj_dup_protocol.h"
#include "remote_call.h"
#include "station_definition.h"

namespace Quazal {

// CallMethodOperation::CallMethodOperation -- keeps what the message holds.
CallMethodOperation::CallMethodOperation(unsigned short callId, DOHandle station, unsigned int flags, DOHandle target,
    unsigned short method, Message *parameters)
    : DOOperation(station, target)
{
    m_callId = callId;
    m_method = method;
    m_pParameters = parameters;
    m_pReply = 0;
    m_flags = flags;
    m_result = Result(RESULT_FAILURE);
    m_dispatchCount = 0;
    m_bPostponed = false;
    m_postponement = 0;
}

// CallMethodOperation::ClearConditions -- the name is invented.
void CallMethodOperation::ClearConditions()
{
    m_flags &= ~(CALL_AS_MASTER | CALL_UNLESS_MIGRATING);
}

// CallMethodOperation::unk_4a22b0 -- does nothing.
void CallMethodOperation::unk_4a22b0(int)
{
}

// CallMethodOperation::Dispatch -- has the object carry out the call. The name is invented.
void CallMethodOperation::Dispatch()
{
    ++m_dispatchCount;
    ClearLastError();
    if (m_target.Get()->PerformOperation(this)) {
        if (m_bPostponed) {
            ClearConditions();
        } else {
            m_result = Result(RESULT_CALL_SUCCESS);
        }
    } else if (GetLastErrorCode() == 0xe000001b) {
        m_result = Result(RESULT_ACCESS_DENIED);
    } else {
        m_result = Result(RESULT_RMC_DISPATCH_FAILED);
    }
}

// CallMethodOperation::HasConditions -- the name is invented.
bool CallMethodOperation::HasConditions(unsigned int flags)
{
    return (flags & (CALL_AS_MASTER | CALL_UNLESS_MIGRATING)) != 0;
}

// CallMethodOperation::GetTarget -- the object whose method is called. The name is invented.
DuplicatedObject *CallMethodOperation::GetTarget()
{
    return m_target.Get();
}

// CallMethodOperation::GetParameters -- the name is invented.
Message *CallMethodOperation::GetParameters()
{
    return m_pParameters;
}

// CallMethodOperation::MakeReplyMessage -- the name is invented.
void CallMethodOperation::MakeReplyMessage()
{
    m_pReply = ObjDupProtocol::GetInstance()->MakeReply(this);
}

// CallMethodOperation::AppendResult -- puts the result into the answer. The name is invented.
void CallMethodOperation::AppendResult()
{
    *m_pReply << (int)m_result.GetCode();
}

// CallMethodOperation::DeleteReply -- the name is invented.
void CallMethodOperation::DeleteReply()
{
    delete m_pReply;
    m_pReply = 0;
}

// CallMethodOperation::Postpone -- the object wants to be asked again later. The name is invented.
void CallMethodOperation::Postpone(unsigned int duration)
{
    m_result = Result(RESULT_CALL_POSTPONED);
    m_bPostponed = true;
    m_postponement = duration;
}

// CallMethodOperation::IsPostponed -- the name is invented.
bool CallMethodOperation::IsPostponed()
{
    return m_bPostponed;
}

// CallMethodOperation::unk_4a2440 -- the use of the handle is not known.
void CallMethodOperation::unk_4a2440(const DOHandle &handle)
{
    unk_28 = handle;
}

// CallMethodOperation::unk_4a2450 -- the use of the handle is not known.
const DOHandle &CallMethodOperation::unk_4a2450() const
{
    return unk_28;
}

// CallMethodOperation::MakeReply -- begins the answer of a call that worked. The name is invented.
Message *CallMethodOperation::MakeReply()
{
    if (m_result == RESULT_FAILURE) {
        m_result = Result(RESULT_CALL_SUCCESS);
    }
    *m_pReply << (int)m_result.GetCode();
    return m_pReply;
}

// CallMethodOperation::SendReply -- sends the answer to the station that has called. The name is invented.
void CallMethodOperation::SendReply()
{
    DORefOf<Station, StationClass> station(m_station);
    if (station.IsValid()) {
        station.GetObject()->Send(m_pReply, 1);
    }
    DeleteReply();
}

// CallMethodOperation::Execute -- carries out the call if its conditions hold. The name is invented.
void CallMethodOperation::Execute()
{
    m_bPostponed = false;
    MakeReplyMessage();
    m_result = Result(RESULT_FAILURE);
    if (m_target.Get() != 0) {
        if (!HasConditions(m_flags)) {
            Dispatch();
        } else {
            ScopedLock lock(Scheduler::GetDispatchLock());
            bool mayDispatch = true;
            if ((m_flags & CALL_AS_MASTER) != 0 && !m_target.Get()->IsADuplicationMaster()) {
                m_result = Result(RESULT_INVALID_ROLE);
                mayDispatch = false;
            }
            if ((m_flags & CALL_UNLESS_MIGRATING) != 0) {
                DuplicatedObject *object = m_target.Get();
                if (!object->IsADuplicationMaster() || object->IsMigrating()) {
                    m_result = Result(RESULT_NO_AUTHORITY);
                    mayDispatch = false;
                }
            }
            if (mayDispatch) {
                Dispatch();
            }
        }
    } else {
        m_result = Result(RESULT_OBJECT_NOT_FOUND);
    }
    if (m_result == false) {
        AppendResult();
    }
}

} // namespace Quazal
