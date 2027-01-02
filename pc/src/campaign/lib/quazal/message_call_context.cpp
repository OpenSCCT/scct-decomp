// message_call_context.cpp -- a call that goes out as one message, from DOCoreTypes.cpp
#include "do_call_context.h"
#include "selection.h"
#include "station_definition.h"

namespace Quazal {


// MessageCallContext::MessageCallContext -- makes a call to a station.
MessageCallContext::MessageCallContext(DOHandle station, bool synchronous)
    : DOCallContext(station, synchronous)
{
    m_pMessage = 0;
}

// MessageCallContext::GetMessage -- the message that goes out. The name is invented.
Message *MessageCallContext::GetMessage()
{
    return m_pMessage;
}

// MessageCallContext::IsRepeated -- whether the call goes out again when the object has moved. The name is invented.
bool MessageCallContext::IsRepeated()
{
    return HasFlag(FLAG_REPEAT) ? true : false;
}

// MessageCallContext::~MessageCallContext -- deletes the message.
MessageCallContext::~MessageCallContext()
{
    if (m_pMessage != 0) {
        delete m_pMessage;
        m_pMessage = 0;
    }
}

// MessageCallContext::SendTo -- sends the message to one station. The name is invented.
bool MessageCallContext::SendTo(Message *message, DOHandle station, unsigned int flags)
{
    DORefOf<Station, StationClass> target(station);
    if (!target.IsValid()) {
        return false;
    }
    if (!target.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
        return false;
    }
    return target.GetObject()->Send(message, flags);
}

// MessageCallContext::Send -- sends the message and ends the call if that fails. The name is invented.
bool MessageCallContext::Send()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (GetResultCode() == RESULT_INVALID_PARAMETERS) {
        DeleteMessage();
        SetFailure(RESULT_INVALID_PARAMETERS);
        return false;
    }
    m_pCompleted->Reset();
    bool sent = Send(m_pMessage);
    if (!HasFlag(FLAG_REPEAT) || !sent) {
        DeleteMessage();
    }
    if (sent) {
        if (HasFlag(FLAG_ONE_WAY)) {
            SetSuccess();
        }
        return true;
    }
    SetFailure(RESULT_STATION_NOT_REACHED);
    return false;
}

// MessageCallContext::Call -- sends the message and waits for the answer if the call is synchronous. The name is
// invented.
bool MessageCallContext::Call()
{
    AddReference();
    bool result = Send();
    if (result && HasFlag(FLAG_SYNCHRONOUS) && !HasFlag(FLAG_ONE_WAY)) {
        Wait(FOREVER);
        result = GetState() == CallSuccess;
    }
    ReleaseReference();
    return result;
}

// MessageCallContext::Send -- sends a message to everybody whom the flags name. The name is invented.
bool MessageCallContext::Send(Message *message)
{
    m_target.Poll();
    unsigned int targets = CountTargets();
    if (targets == 0) {
        return false;
    }
    if (targets == 2 && !HasFlag(FLAG_ONE_WAY)) {
        return false;
    }
    if (!unk_slot_3()) {
        return false;
    }
    unsigned int flags = HasFlag(FLAG_UNRELIABLE) ? 0 : 1;
    if (HasFlag(FLAG_4000)) {
        flags |= 2;
    }
    if (HasFlag(FLAG_10)) {
        flags |= 8;
    }
    if (HasFlag(FLAG_TO_STATION)) {
        if (!SendTo(message, m_station.GetHandle(), flags)) {
            return false;
        }
    }
    if (HasFlag(FLAG_TO_MASTER)) {
        if (m_target.Get() == 0) {
            return false;
        }
        if (!HasFlag(FLAG_ONE_WAY)) {
            m_station = m_target.Get()->GetMaster();
        }
        if (!SendTo(message, m_target.Get()->GetMaster(), flags)) {
            return false;
        }
    }
    if (HasFlag(FLAG_TO_SELF)) {
        if (!HasFlag(FLAG_ONE_WAY)) {
            m_station = GetLocalStation();
        }
        if (!SendTo(message, GetLocalStation(), flags)) {
            return false;
        }
    }
    if (HasFlag(FLAG_TO_ALL_STATIONS)) {
        StationIterator station(1);
        while (!station.IsAtEnd()) {
            SendTo(message, station.GetHandle(), flags);
            station.Advance(false);
        }
    }
    if (HasFlag(FLAG_TO_DUPLICAS)) {
        m_target.Get()->SendToDuplicas(message, 1);
    }
    if (GetKind() == KIND_METHOD) {
        m_target.Release();
    }
    return true;
}

} // namespace Quazal
