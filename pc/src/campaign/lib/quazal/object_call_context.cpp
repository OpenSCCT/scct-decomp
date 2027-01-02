// object_call_context.cpp -- calls that concern a duplicated object, from DOCallContext.cpp
#include "call_register.h"
#include "do_call_context.h"

namespace Quazal {


// DOCallContext::GetResultName -- the text for a result. The name is invented.
const wchar_t *DOCallContext::GetResultName(ResultCode code)
{
    switch (code) {
    case RESULT_CALL_SUCCESS:
        return L"Success";
    case RESULT_STATION_NOT_REACHED:
        return L"ErrorStationNotReached";
    case RESULT_TARGET_STATION_DISCONNECT:
        return L"ErrorTargetStationDisconnect";
    case RESULT_LOCAL_STATION_LEAVING:
        return L"ErrorLocalStationLeaving";
    case RESULT_OBJECT_NOT_FOUND:
        return L"ErrorObjectNotFound";
    case RESULT_INVALID_ROLE:
        return L"ErrorInvalidRole";
    case RESULT_RMC_DISPATCH_FAILED:
        return L"ErrorRMCDispatchFailed";
    case RESULT_CALL_TIMEOUT:
        return L"ErrorCallTimeout";
    case RESULT_MIGRATION_IN_PROGRESS:
        return L"ErrorMigrationInProgress";
    case RESULT_INVALID_PARAMETERS:
        return L"ErrorInvalidParameters";
    case RESULT_ACCESS_DENIED:
        return L"ErrorAccessDenied";
    case RESULT_NO_AUTHORITY:
        return L"ErrorNoAuthority";
    case RESULT_FAILURE:
        return L"UnknownOutcome";
    case RESULT_CALL_POSTPONED:
        return L"CallPostponed";
    default:
        return L"InvalidOutcome";
    }
}

// DOCallContext::SetId -- keeps the number that the messages carry. The name is invented.
void DOCallContext::SetId(unsigned short id)
{
    m_id = id;
}

// DOCallContext::SetTargetStation -- names the station to call. The name is invented.
void DOCallContext::SetTargetStation(DOHandle station)
{
    if (station == DOHandle(0)) {
        ClearFlag(FLAG_TO_STATION);
    } else {
        SetFlag(FLAG_TO_STATION);
    }
    m_station = station;
}

// DOCallContext::CountTargets -- whether the call goes to nobody, to one or to several (2). The name is invented.
unsigned int DOCallContext::CountTargets()
{
    unsigned int count = 0;
    if (HasFlag(FLAG_TO_MASTER)) {
        count++;
    }
    if (HasFlag(FLAG_TO_SELF)) {
        count++;
    }
    if (HasFlag(FLAG_TO_STATION)) {
        count++;
    }
    if (HasFlag(FLAG_TO_DUPLICAS)) {
        count = 2;
    }
    if (HasFlag(FLAG_TO_ALL_STATIONS)) {
        return 2;
    }
    if (count > 2) {
        return 2;
    }
    return count;
}

// DOCallContext::unk_slot_3 -- guess: whether the call may go out now.
bool DOCallContext::unk_slot_3()
{
    if (!CallContext::unk_slot_3()) {
        return false;
    }
    if (HasFlag(FLAG_TO_DUPLICAS) && !m_target.Get()->IsADuplicationMaster()) {
        return false;
    }
    if (HasFlag(FLAG_ONE_WAY) && GetKind() != KIND_METHOD) {
        return false;
    }
    if (HasFlag(FLAG_40) && !HasFlag(FLAG_TO_MASTER)) {
        return false;
    }
    if (HasFlag(FLAG_80) && !HasFlag(FLAG_TO_MASTER)) {
        return false;
    }
    return true;
}

// DOCallContext::ProcessResponse -- ends the call with the answer. The name is invented.
void DOCallContext::ProcessResponse(Response response)
{
    State state;
    ResultCode code;
    ProcessResponse(response, &state, &code);
    if (state != CallInProgress) {
        ResultCode result = code;
        SetState(state, Result(result), true);
    }
}

// DOCallContext::ProcessResponse -- does not expect an answer. The name is invented.
void DOCallContext::ProcessResponse(Response response, State *state, ResultCode *code)
{
    *state = CallFailure;
    *code = RESULT_FAILURE;
}

// DOCallContext::SetSuccess -- ends the call well. The name is invented.
void DOCallContext::SetSuccess()
{
    SetResult(CallSuccess, RESULT_CALL_SUCCESS);
}

// DOCallContext::SetFailure -- ends the call with an error. The name is invented.
void DOCallContext::SetFailure(ResultCode code)
{
    SetResult(CallFailure, code);
}

// DOCallContext::SetCancelled -- ends the call without a result. The name is invented.
void DOCallContext::SetCancelled()
{
    SetResult(CallCancelled, RESULT_FAILURE);
}

// DOCallContext::OnComplete -- leaves the register and wakes the waiting thread. The name is invented.
void DOCallContext::OnComplete()
{
    if (m_id != 0) {
        CallRegister::GetInstance()->Remove(this);
    }
    m_station.Release();
    m_pCompleted->Signal();
}

// DOCallContext::SetTimeLimit -- how long the call may take. The name is invented.
void DOCallContext::SetTimeLimit(unsigned int milliseconds)
{
    m_timeLimit = Clock::GetLocalTime() + (int)milliseconds;
}

// DOCallContext::IsLate -- whether the time limit has passed. The name is invented.
bool DOCallContext::IsLate()
{
    if (m_timeLimit != Time(0) && Clock::GetLocalTime() > m_timeLimit) {
        return true;
    }
    return false;
}

// DOCallContext::GetResultCode -- how the call has ended. The name is invented.
ResultCode DOCallContext::GetResultCode()
{
    return GetResult().GetCode();
}

// DOCallContext::DOCallContext -- makes a call to a station.
DOCallContext::DOCallContext(DOHandle station, bool synchronous)
    : m_caller(0), m_events(1)
{
    m_id = 0;
    m_caller = GetLocalStation();
    m_pCompleted = m_events.CreateEvent(0, 0);
    m_timeLimit = 0;
    if (synchronous) {
        SetFlag(FLAG_SYNCHRONOUS);
    }
    SetTargetStation(station);
}

// DOCallContext::Complete -- ends the call with the result that a station has sent. The name is invented.
void DOCallContext::Complete(DOHandle station, ResultCode code)
{
    OnResult(station, code);
    if (code == RESULT_CALL_SUCCESS) {
        SetResult(CallSuccess, code);
    } else {
        SetResult(CallFailure, code);
    }
}

// DOCallContext::Wait -- waits until the call is complete and dispatches jobs meanwhile. A text names the function.
bool DOCallContext::Wait(unsigned int milliseconds)
{
    if (milliseconds > 0 && !Scheduler::IsWorkedByOthers()) {
        if (Scheduler::GetInstance()->IsDispatching()) {
            SignalError(0, 0, 0xe000001a, 0);
            return false;
        }
        Timeout timeout(10, milliseconds);
        timeout.FailWhenExceeded();
        bool vResult;
        while ((vResult = Wait(0)) == false) {
            Scheduler::DispatchAll(timeout.GetRemaining());
            if (!timeout.Wait(L"DOCallContext.cpp", 0xaf, L"(vResult=Wait(0))==false")) {
                break;
            }
        }
        if (!vResult) {
            SignalError(0, 0, 0xe000000c, 0);
        }
        return vResult;
    }
    Event *event = 0;
    if (!m_events.Wait(milliseconds, &event)) {
        SignalError(0, 0, 0xe000000c, 0);
        return false;
    }
    event->Reset();
    return true;
}

// DOCallContext::End -- ends the call from this side. The name is invented.
bool DOCallContext::End(State state, ResultCode code)
{
    if (HasFlag(FLAG_FINISH_FIRST) && state == CallCancelled) {
        Wait(FOREVER);
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (GetState() != CallInProgress) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    SetResult(state, code);
    return true;
}

// DOCallContext::End -- ends the call from this side without a result. The name is invented.
bool DOCallContext::End(State state)
{
    if (!End(state, RESULT_FAILURE)) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    return true;
}

// DOCallContext::Finish -- gives up the call and waits until nobody else uses it. The name is invented.
void DOCallContext::Finish()
{
    if (GetState() == CallInProgress) {
        End(CallCancelled);
    }
    Timeout timeout(10, 10000);
    while (GetRefCount() > 1) {
        Scheduler::DispatchAll(FOREVER);
        if (!timeout.Wait(L"DOCallContext.cpp", 0x121, L"GetRefCount()>1")) {
            break;
        }
    }
}

// DOCallContext::~DOCallContext -- gives up the call if it is still under way.
DOCallContext::~DOCallContext()
{
    if (GetState() == CallInProgress) {
        End(CallCancelled);
    }
    m_events.ReleaseEvent(m_pCompleted);
    m_pCompleted = 0;
}

// DOCallContext::OnStationLost -- ends the call because the station has gone. The name is invented.
void DOCallContext::OnStationLost()
{
    End(CallFailure, RESULT_TARGET_STATION_DISCONNECT);
}

} // namespace Quazal
