// call_context.cpp -- a call that has not come back yet, from CallContext.cpp
#include "call_context.h"
#include "last_error.h"

namespace Quazal {

// CallContext::ExecuteOnSuccess -- carries out an action if the call has succeeded. The name is invented.
void CallContext::ExecuteOnSuccess(CallContext *context, const ReceiverData &data)
{
    CallAction *action = data.m_pAction;
    if (context->GetState() == CallSuccess) {
        action->Execute();
    }
    delete action;
}

// CallContext::ExecuteAlways -- carries out an action whatever has become of the call. The name is invented.
void CallContext::ExecuteAlways(CallContext *, const ReceiverData &data)
{
    CallAction *action = data.m_pAction;
    action->Execute();
    delete action;
}

// CallContext::MayChange -- whether one state can follow another. The name is invented.
bool CallContext::MayChange(State from, State to)
{
    if (from == Available) {
        if (to == CallInProgress) {
            return true;
        }
    } else if (from == CallInProgress) {
        if (IsComplete(to)) {
            return true;
        }
    } else if (IsComplete(from)) {
        if (to == Available) {
            return true;
        }
    }
    return false;
}

// CallContext::IsRegistered -- whether the call has a number. The name is invented.
bool CallContext::IsRegistered() const
{
    return m_registerId != 0;
}

// CallContext::GetStateName -- the text for a state. The name is invented.
const wchar_t *CallContext::GetStateName(State state)
{
    switch (state) {
    case Available:
        return L"Available";
    case CallInProgress:
        return L"CallInProgress";
    case CallSuccess:
        return L"CallSuccess";
    case CallFailure:
        return L"CallFailure";
    case CallCancelled:
        return L"CallCancelled";
    default:
        return L"InvalidState";
    }
}

// CallContext::SetCancelAction -- names what to do when the call is given up. The name is invented.
void CallContext::SetCancelAction(CallAction *action)
{
    m_pCancelAction = action;
}

// CallContext::SetFlag -- turns flags on. The name is invented.
void CallContext::SetFlag(unsigned int flag)
{
    m_flags |= flag;
}

// CallContext::ClearFlag -- turns flags off. The name is invented.
void CallContext::ClearFlag(unsigned int flag)
{
    m_flags &= ~flag;
}

// CallContext::HasFlag -- whether all of these flags are on. The name is invented.
bool CallContext::HasFlag(unsigned int flag) const
{
    return (m_flags & flag) == flag;
}

// CallContext::Trace -- does nothing in this build. The name is invented.
void CallContext::Trace(unsigned int) const
{
}

// CallContext::unk_slot_3 -- guess: whether the call may go out now.
bool CallContext::unk_slot_3()
{
    if (HasFlag(FLAG_8) && !HasFlag(FLAG_4)) {
        return false;
    }
    return true;
}

// CallContext::GetValue -- one of the values that the caller keeps with the call. The name is invented.
CallContext::ReceiverData &CallContext::GetValue(unsigned int index)
{
    return m_values[index];
}

// CallContext::GetRegister -- the register of the current context. The name is invented.
CallContextRegister *CallContext::GetRegister()
{
    return Core::GetInstance()->GetCallContextRegister();
}

// CallContext::Register -- gets a number for the call. The name is invented.
void CallContext::Register()
{
    m_registerId = Core::GetInstance()->GetCallContextRegister()->Register(this);
}

// CallContext::Unregister -- gives the number back. The name is invented.
void CallContext::Unregister()
{
    Core::GetInstance()->GetCallContextRegister()->Unregister(m_registerId);
    m_registerId = 0;
}

// CallContext::Wait -- waits until the call is complete and dispatches jobs meanwhile. A text names the function.
bool CallContext::Wait(unsigned int milliseconds)
{
    if (GetState() == CallInProgress) {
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
                if (!timeout.Wait(L"CallContext.cpp", 0xf6, L"(vResult=Wait(0))==false")) {
                    break;
                }
            }
            if (!vResult) {
                SignalError(0, 0, 0xe000000c, 0);
            }
            return vResult;
        }
        Timeout timeout(10, milliseconds == FOREVER ? 0xffffffff : milliseconds);
        timeout.FailWhenExceeded();
        while (GetState() == CallContext::CallInProgress) {
            Scheduler::DispatchAll(timeout.GetRemaining());
            if (!timeout.Wait(L"CallContext.cpp", 0xfa, L"GetState()==CallContext::CallInProgress")) {
                break;
            }
        }
    }
    return IsComplete();
}

// CallContext::SetState -- changes the state and tells the receivers when the call is complete. The name is invented.
void CallContext::SetState(State state, Result result, bool hasResult)
{
    {
        ScopedLock lock(Scheduler::GetDispatchLock());
        if (hasResult && !IsComplete(state)) {
            result.Trace(1);
        }
        if (state == CallInProgress) {
            if (!(result == RESULT_FAILURE)) {
                result.Trace(state);
            }
        } else if (state == Available) {
            m_result = Result(RESULT_FAILURE);
        }
        if (GetState() == CallInProgress && m_registerId != 0) {
            Unregister();
        }
        OnStateChange(m_state, state);
        m_state = state;
        if (hasResult) {
            m_result = result;
        }
    }
    if (IsComplete(state)) {
        List<Receiver>::iterator receiver = m_receivers.begin();
        List<ReceiverData>::iterator data = m_receiverData.begin();
        while (receiver != m_receivers.end()) {
            (*receiver)(this, *data);
            ++receiver;
            ++data;
        }
        OnComplete();
        if (m_flags & FLAG_RELEASE_WHEN_COMPLETE) {
            ReleaseReference();
        }
    }
}

// CallContext::Reset -- makes the object ready for another call. The name is invented.
bool CallContext::Reset()
{
    if (GetState() == CallInProgress) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    if (GetState() != Available) {
        SetState(Available);
        m_receivers.clear();
        m_receiverData.clear();
    }
    return true;
}

// CallContext::Begin -- starts a call. The name is invented.
bool CallContext::Begin()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (GetState() == CallInProgress) {
        return false;
    }
    if (IsComplete()) {
        Reset();
    }
    SetState(CallInProgress);
    return true;
}

// CallContext::Complete -- ends a call that somebody can give up. The name is invented.
bool CallContext::Complete(State state)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (IsComplete()) {
        return true;
    }
    if (GetState() != CallInProgress) {
        return false;
    }
    if (m_pCancelAction == 0) {
        return false;
    }
    if (!MayChange(GetState(), state)) {
        return false;
    }
    SetState(state);
    m_pCancelAction->Execute();
    return true;
}

// CallContext::~CallContext -- gives up the call if it is still under way.
CallContext::~CallContext()
{
    if (Scheduler::GetInstance() != 0) {
        ScopedLock lock(Scheduler::GetDispatchLock());
        if (GetState() == CallInProgress) {
            Complete(CallCancelled);
        }
        if (m_registerId != 0) {
            Unregister();
        }
    }
    if (m_pCancelAction != 0) {
        delete m_pCancelAction;
        m_pCancelAction = 0;
    }
}

// CallContext::AddReceiver -- names a function to call at the end. The name is invented.
void CallContext::AddReceiver(Receiver receiver, const ReceiverData &data, bool last)
{
    if (last) {
        m_receivers.push_back(receiver);
        m_receiverData.push_back(data);
    } else {
        m_receivers.push_front(receiver);
        m_receiverData.push_front(data);
    }
}

// CallContext::AddAction -- names an action to carry out at the end. The name is invented.
void CallContext::AddAction(CallAction *action, bool onlyOnSuccess, bool last)
{
    if (onlyOnSuccess) {
        ReceiverData data;
        data.m_pAction = action;
        AddReceiver(ExecuteOnSuccess, data, last);
    } else {
        ReceiverData data;
        data.m_pAction = action;
        AddReceiver(ExecuteAlways, data, last);
    }
}

// CallContext::CallContext -- makes a call that has not begun.
CallContext::CallContext()
    : m_state(Available)
{
    m_registerId = 0;
    m_targetStation = 0;
    m_pCancelAction = 0;
    m_result = Result(RESULT_FAILURE);
    m_flags = 0;
}

// CallContext::InsertValue -- puts a value in front of the one at this place. The name is invented.
void CallContext::InsertValue(unsigned int index, const ReceiverData &value)
{
    if (m_values.size() < index + 1) {
        m_values.resize(index + 1);
    }
    m_values.insert(m_values.begin() + index, 1, value);
}

template class std::list<CallContext::Receiver, MemAllocator<CallContext::Receiver> >;

} // namespace Quazal
