// remote_method_context.cpp -- the call of a method on another station, from RMCContext.cpp
#include "do_class.h"
#include "obj_dup_protocol.h"
#include "remote_call.h"

namespace Quazal {

// RMCContext::GetReply -- the answer to the call. The name is invented.
Message *RMCContext::GetReply()
{
    return m_pReply;
}

// RMCContext::unk_slot_8 -- does what the base class does.
void RMCContext::unk_slot_8(int value)
{
    MessageCallContext::unk_slot_8(value);
}

// RMCContext::GetTarget -- the object whose method is called. The name is invented.
DOHandle RMCContext::GetTarget() const
{
    return m_target.GetHandle();
}

// Keeps the answer in the call while it is read. The names are invented.
class ReplyScope {
public:
    ReplyScope(Message **place, Message *reply) : m_place(place) { *m_place = reply; }
    ~ReplyScope() { *m_place = 0; }

private:
    Message **m_place;              // +0x00
};

// RMCContext::ProcessResponse -- takes the results from the answer or sends the call again. The name is invented.
void RMCContext::ProcessResponse(Response response, State *state, ResultCode *result)
{
    ReplyScope scope(&m_pReply, response.message);
    ResultCode code;
    *response.message >> (int &)code;
    *result = code;
    if (code == RESULT_CALL_SUCCESS) {
        DOClass::Find(GetTarget().GetClassId())->DispatchResult(this);
        *state = CallSuccess;
        return;
    }
    if (code == RESULT_INVALID_ROLE || code == RESULT_NO_AUTHORITY) {
        if (HasFlag(FLAG_REPEAT)) {
            DORefOf<DuplicatedObject, RootClassNumber> object(m_target.GetHandle());
            if (!object.IsValid()) {
                *result = RESULT_OBJECT_NOT_FOUND;
                *state = CallFailure;
            }
            if (Send(m_pMessage)) {
                *state = CallInProgress;
                *result = RESULT_FAILURE;
            } else {
                *state = CallFailure;
                *result = RESULT_STATION_NOT_REACHED;
            }
            return;
        }
    }
    *result = code;
    *state = CallFailure;
}

// RMCContext::GetResult -- where one of the results goes. The name is invented.
void *RMCContext::GetResult(unsigned int index)
{
    if (m_results[index] != 0) {
        return m_results[index];
    }
    if (m_pUnusedResult != 0) {
        MemoryManager::Release(MemoryManager::GetDefault(), m_pUnusedResult, ALLOC_TABLE);
        m_pUnusedResult = 0;
    }
    m_pUnusedResult = AllocateBlock(m_pReply->GetContentSize(), L"RMCContext.cpp", 0x86, ALLOC_TABLE);
    return m_pUnusedResult;
}

// RMCContext::~RMCContext -- waits for the end of the call.
RMCContext::~RMCContext()
{
    Finish();
    if (m_pUnusedResult != 0) {
        MemoryManager::Release(MemoryManager::GetDefault(), m_pUnusedResult, ALLOC_TABLE);
    }
}

// RMCContext::RMCContext -- makes a call to a station.
RMCContext::RMCContext(DOHandle station, bool synchronous)
    : MessageCallContext(station, synchronous)
{
    m_target = DOHandle(0);
    m_method = 0;
    m_pUnusedResult = 0;
    m_pReply = 0;
}

// RMCContext::AddResult -- names the place for the next result. The name is invented.
void RMCContext::AddResult(void *result)
{
    m_results.push_back(result);
}

// RMCContext::ClearResults -- forgets the places for the results. The name is invented.
void RMCContext::ClearResults()
{
    m_results.resize(0);
}

// RMCContext::Begin -- starts the call of a method. The name is invented.
bool RMCContext::Begin(DOHandle target, unsigned short method)
{
    if (!CallContext::Begin()) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    m_results.resize(0);
    m_target = target;
    m_method = method;
    if (m_pMessage != 0) {
        delete m_pMessage;
        m_pMessage = 0;
    }
    m_pMessage = ObjDupProtocol::GetInstance()->MakeMethodCall(this);
    return true;
}

} // namespace Quazal
