// protocol.cpp -- the protocols of remote calls, from Protocol.cpp
#include "protocol.h"

#include "job_scheduler.h"
#include "system_error.h"

namespace Quazal {

// Protocol::Protocol -- belongs to nobody yet.
Protocol::Protocol(unsigned int flags)
    : SystemComponent(L"<unknown>")
{
    m_id = 0;
    m_pBroker = 0;
    m_pIncomingEndPoint = 0;
    m_pOutgoingEndPoint = 0;
    m_bLocal = false;
    m_callingUser = 0;
    m_callingStation = 0;
    m_flags = flags;
}

// Protocol::Trace -- does nothing in this build. The name is invented.
void Protocol::Trace() const
{
}

// Protocol::GetType -- the name of the class. The name is invented.
const wchar_t *Protocol::GetType() const
{
    return L"Protocol";
}

// Protocol::OnDisconnected -- does nothing here. The name is invented.
void Protocol::OnDisconnected(EndPoint *)
{
}

// Protocol::OnFault -- does nothing here. The name is invented.
void Protocol::OnFault(EndPoint *, int)
{
}

// Protocol::CreateCopy -- a protocol cannot be copied unless it says how. The name is invented.
Protocol *Protocol::CreateCopy()
{
    return 0;
}

// Protocol::~Protocol -- has nothing to do.
Protocol::~Protocol()
{
}

// Protocol::SetId -- the name is invented.
void Protocol::SetId(unsigned char id)
{
    m_id = id;
}

// Protocol::CopyFlags -- the name is invented.
void Protocol::CopyFlags(const Protocol &other)
{
    m_flags = other.m_flags;
}

// Protocol::SetBroker -- the name is invented.
void Protocol::SetBroker(ProtocolRequestBroker *broker)
{
    m_pBroker = broker;
}

// Protocol::TraceStatus -- does nothing in this build. The name is invented.
void Protocol::TraceStatus(int)
{
}

// Protocol::HasFlags -- whether all these flags are set. The name is invented.
bool Protocol::HasFlags(unsigned int flags) const
{
    return (m_flags & flags) == flags;
}

// Protocol::ClearFlags -- the name is invented.
void Protocol::ClearFlags(unsigned int flags)
{
    m_flags &= ~flags;
}

// Protocol::SetFlags -- the name is invented.
void Protocol::SetFlags(unsigned int flags)
{
    m_flags |= flags;
}

// Protocol::BeginInitialization -- enters the protocol in the broker's list. The name is invented.
bool Protocol::BeginInitialization()
{
    if (m_flags & FLAG_REGISTER) {
        m_pBroker->Register(this);
    }
    return true;
}

// Protocol::BeginTermination -- takes the protocol off the broker's list. The name is invented.
bool Protocol::BeginTermination()
{
    if (m_flags & FLAG_REGISTER) {
        m_pBroker->Unregister(this);
    }
    return true;
}

// Protocol::AppendResult -- appends one byte, and the code if the call has failed. The name is invented.
void Protocol::AppendResult(Message *message, Result result)
{
    if (result) {
        *message << (unsigned char)1;
    } else {
        *message << (unsigned char)0;
        *message << (int)result.GetCode();
    }
}

// Protocol::ExtractResult -- reads what AppendResult has written. The name is invented.
void Protocol::ExtractResult(Message *message, Result *result)
{
    unsigned char isSuccess;
    *message >> isSuccess;
    if (isSuccess == 0) {
        ResultCode code;
        *message >> (int &)code;
        *result = Result(code);
    } else {
        *result = Result(RESULT_SUCCESS);
    }
}

// Protocol::ExtractCallId -- the name is invented.
unsigned int Protocol::ExtractCallId(Message *message)
{
    unsigned int callId;
    *message >> callId;
    return callId;
}

// Protocol::AppendCallId -- the name is invented.
void Protocol::AppendCallId(Message *message, unsigned int callId)
{
    *message << callId;
}

// Protocol::AppendProtocolId -- the name is invented.
void Protocol::AppendProtocolId(Message *message, unsigned char id)
{
    *message << id;
}

// Protocol::ExtractProtocolId -- the name is invented.
unsigned char Protocol::ExtractProtocolId(Message *message)
{
    unsigned char id;
    *message >> id;
    return id;
}

// Protocol::AppendMethodId -- the name is invented.
void Protocol::AppendMethodId(Message *message, unsigned int method)
{
    *message << method;
}

// Protocol::ExtractMethodId -- the name is invented.
unsigned int Protocol::ExtractMethodId(Message *message)
{
    unsigned int method;
    *message >> method;
    return method;
}

// Protocol::GetCallbacks -- the callbacks of the broker. The name is invented.
OperationCallbacks *Protocol::GetCallbacks() const
{
    return m_pBroker->GetCallbacks();
}

// Protocol::GetIncomingEndPoint -- who has sent the current message. The name is invented.
EndPoint *Protocol::GetIncomingEndPoint() const
{
    return m_pIncomingEndPoint;
}

// Protocol::GetOutgoingEndPoint -- who gets the calls. The name is invented.
EndPoint *Protocol::GetOutgoingEndPoint() const
{
    return m_pOutgoingEndPoint;
}

// Protocol::SetIncomingEndPoint -- notes the sender of the current message. The name is invented.
void Protocol::SetIncomingEndPoint(EndPoint *endPoint)
{
    if (m_bLocal && endPoint == 0) {
        return;
    }
    m_bLocal = false;
    m_pIncomingEndPoint = endPoint;
    if (endPoint == 0) {
        m_callingUser = 0;
        m_callingStation = 0;
    } else {
        m_callingUser = endPoint->GetUser();
        m_callingStation = endPoint->GetStation().GetValue();
    }
}

// Protocol::SetLocalCaller -- the caller is in the same program. The name is invented.
void Protocol::SetLocalCaller(unsigned int user, unsigned int station)
{
    m_bLocal = true;
    m_pIncomingEndPoint = 0;
    m_callingUser = user;
    m_callingStation = station;
}

// Protocol::SetOutgoingEndPoint -- the name is invented.
void Protocol::SetOutgoingEndPoint(EndPoint *endPoint)
{
    m_pOutgoingEndPoint = endPoint;
}

// Protocol::GetCallingUser -- the name is a guess.
unsigned int Protocol::GetCallingUser() const
{
    return m_callingUser;
}

// Protocol::GetCallingStation -- the name is invented.
unsigned int Protocol::GetCallingStation() const
{
    return m_callingStation;
}

// Protocol::GetTargetUser -- the name is a guess.
unsigned int Protocol::GetTargetUser() const
{
    if (m_pOutgoingEndPoint == 0) {
        return 0;
    }
    return m_pOutgoingEndPoint->GetUser();
}

// Protocol::GetCurrentOperation -- the call that is answered at the moment. The name is invented.
ProtocolOperation *Protocol::GetCurrentOperation() const
{
    return m_pBroker->GetCurrentOperation();
}

// Protocol::BeginRequest -- gives a call its number and writes it. The name is invented.
bool Protocol::BeginRequest(Message *message, CallContext *context)
{
    if (!context->Begin()) {
        return false;
    }
    context->Register();
    *message << context->GetRegisterId();
    return true;
}

// Protocol::AppendResponse -- writes the answer to a call. The name is invented.
void Protocol::AppendResponse(Message *message, ProtocolOperation *operation, unsigned int callId,
    const Message *content)
{
    Result result = operation->GetResult();
    AppendResult(message, operation->GetResult());
    AppendCallId(message, callId);
    if (result) {
        message->AppendContent(*content);
    }
}

// Protocol::FindCall -- the call that a message answers. The name is invented.
CallContext *Protocol::FindCall(Message *message)
{
    return Core::GetInstance()->GetCallContextRegister()->Find(ExtractCallId(message));
}

// Protocol::BreakOnError -- stops in the debugger. The name is invented.
void Protocol::BreakOnError(Result)
{
    BreakToDebugger();
}

} // namespace Quazal
