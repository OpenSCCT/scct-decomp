// server_protocol.cpp -- the side of a protocol that answers the calls
#include "protocol.h"

#include "clock.h"
#include "job_scheduler.h"

namespace Quazal {

// ServerProtocol::SetResult -- the result of the current call. The name is invented.
void ServerProtocol::SetResult(Result result)
{
    GetCurrentOperation()->SetResult(result);
}

// ServerProtocol::ServerProtocol -- nothing has been called yet.
ServerProtocol::ServerProtocol(unsigned int flags)
    : Protocol(flags), m_calls(L"<unknown>", Clock::GetNow())
{
}

// ServerProtocol::Trace -- does nothing in this build. The name is invented.
void ServerProtocol::Trace() const
{
}

// ServerProtocol::GetType -- the name of the class. The name is invented.
const wchar_t *ServerProtocol::GetType() const
{
    return L"ServerProtocol";
}

// ServerProtocol::GetSide -- the name is invented.
Protocol::Side ServerProtocol::GetSide() const
{
    return SIDE_SERVER;
}

// ServerProtocol::Dispatch -- a protocol without calls refuses each one. The name is invented.
void ServerProtocol::Dispatch(Message *, Message *, bool *, EndPoint *)
{
    SetResult(Result(RESULT_FAILURE));
}

// ServerProtocol::~ServerProtocol -- has nothing to do.
ServerProtocol::~ServerProtocol()
{
}

// ServerProtocol::Receive -- answers a call. The name is invented.
void ServerProtocol::Receive(Message *request, Message *response, bool *handled, EndPoint *endPoint)
{
    if (m_calls.GetTotal(Clock::GetNow()) == 0) {
        if (m_name != L"<unknown>") {
            m_calls.SetName(m_name.GetText());
        } else {
            String name;
            String::Format(&name, L"Protocol %d", m_id);
            m_calls.SetName(name.GetText());
        }
    }
    m_calls.Increase(1, Clock::GetNow());
    if (endPoint == 0) {
        CallerStack::GetInstance()->Push(GetCallingUser(), GetCallingStation());
    } else {
        CallerStack::GetInstance()->Push(endPoint->GetUser(), endPoint->GetStation().GetValue());
        SetIncomingEndPoint(endPoint);
    }
    if (HasFlags(FLAG_NO_LOCK)) {
        Dispatch(request, response, handled, endPoint);
    } else {
        ScopedLock lock(Scheduler::GetDispatchLock());
        Dispatch(request, response, handled, endPoint);
    }
    SetIncomingEndPoint(0);
    CallerStack::GetInstance()->Pop();
}

} // namespace Quazal
