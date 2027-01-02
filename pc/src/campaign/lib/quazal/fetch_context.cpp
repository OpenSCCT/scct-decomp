// fetch_context.cpp -- the call that asks for a copy of an object
#include "last_error.h"
#include "fetch_context.h"
#include "job_scheduler.h"
#include "obj_dup_protocol.h"
#include "object_directory.h"

namespace Quazal {

// FetchContext::FetchContext -- makes a call that is not sent yet. The name is invented.
FetchContext::FetchContext(DOHandle station, bool synchronous)
    : MessageCallContext(station, synchronous), m_bRemoveOnFailure(false)
{
}

// FetchContext::~FetchContext -- forgets the object if it has not come. The name is invented.
FetchContext::~FetchContext()
{
    Finish();
    if (m_bRemoveOnFailure && GetResultCode() != RESULT_CALL_SUCCESS) {
        DuplicatedObject *object = m_target.Get();
        if (object != 0 && object->HasFlag(DuplicatedObject::FLAG_10) && object->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
            object->RemoveFromStore(GetLocalStation(), true, false);
        }
    }
}

// FetchContext::RemoveOnFailure -- the object has been added for this call. The name is invented.
void FetchContext::RemoveOnFailure()
{
    m_bRemoveOnFailure = true;
}

// FetchContext::ProcessResponse -- looks for the object that has come. The name is invented.
void FetchContext::ProcessResponse(Response response, State *state, ResultCode *code)
{
    if (response.code == RESULT_CALL_SUCCESS) {
        m_target.Poll();
        *state = CallSuccess;
        *code = RESULT_CALL_SUCCESS;
    } else {
        *state = CallFailure;
        *code = response.code;
    }
}

// FetchContext::unk_slot_8 -- tells the base class. The name is invented.
void FetchContext::unk_slot_8(int value)
{
    MessageCallContext::unk_slot_8(value);
}

// FetchContext::Begin -- asks for a copy unless the object is here. The name is invented.
bool FetchContext::Begin(DOHandle object)
{
    bool sent;
    {
        ScopedLock lock(Scheduler::GetDispatchLock());
        bool isStarted = !ObjectDirectory::GetInstance()->IsShutDown() && CallContext::Begin();
        if (!isStarted) {
            SignalError(0, 0, 0xe000000e, 0);
            return false;
        }
        ObjDupProtocol::GetInstance()->GetCallRegister()->Add(this);
        m_target = object;
        DuplicatedObject *known = m_target.Get();
        if (known != 0 && !known->HasFlag(DuplicatedObject::FLAG_10)) {
            if (!known->HasFlag(DuplicatedObject::FLAG_IN_STORE) && !known->AddDiscovered(0, GetLocalStation())) {
                return false;
            }
            if (GetState() == CallInProgress) {
                Response response;
                response.code = RESULT_CALL_SUCCESS;
                DOCallContext::ProcessResponse(response);
            }
            return true;
        }
        m_pMessage = ObjDupProtocol::GetInstance()->MakeFetch(this);
        sent = MessageCallContext::Send();
    }
    if (sent && HasFlag(FLAG_SYNCHRONOUS)) {
        Wait(FOREVER);
        return GetState() == CallSuccess ? true : false;
    }
    return sent;
}

// FetchContext::Fetch -- asks for a copy unless the object is here. The name is invented.
bool FetchContext::Fetch(DOHandle object)
{
    AddReference();
    bool result = Begin(object);
    ReleaseReference();
    return result;
}

} // namespace Quazal
