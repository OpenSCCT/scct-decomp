// connection_requests.cpp -- opens and closes connections to other stations, from ConnectionManager.cpp
#include "connect_end_point_job.h"

namespace Quazal {

// GetDeadline -- the point in time so many milliseconds from now, 0 for never. The name is invented.
Time GetDeadline(int milliseconds);                                                     // 0x4962a0

// ConnectionManager::ConnectionManager -- starts the component at once.
ConnectionManager::ConnectionManager(Protocol *protocol)
    : m_component(L"ConnectionManager"), m_pProtocol(protocol)
{
    m_filter = 0;
    m_bStarted = false;
    m_context = Context::GetCurrent();
    m_component.Initialize();
}

// ConnectionManager::~ConnectionManager -- nothing of its own.
ConnectionManager::~ConnectionManager()
{
}

// ConnectionManager::Terminate -- stops the component. The name is invented.
void ConnectionManager::Terminate()
{
    m_component.Terminate();
}

// ConnectionManager::IsTerminated -- the name is invented.
bool ConnectionManager::IsTerminated()
{
    return m_component.GetState() == SystemComponent::Terminated;
}

// ConnectionManager::IsTerminating -- the name is invented.
bool ConnectionManager::IsTerminating()
{
    return m_component.GetState() == SystemComponent::Terminating
        || m_component.GetState() == SystemComponent::TerminatingInUse;
}

// ConnectionManager::AddTransport -- the transport reports its connections here. The name is invented.
void ConnectionManager::AddTransport(Transport *transport, bool own)
{
    transport->SetConnectionManager(this);
    m_transports.Add(transport, own);
}

// ConnectionManager::SetRequestFilter -- the function that accepts or refuses requests. The name is invented.
void ConnectionManager::SetRequestFilter(RequestFilter filter, FilterData data)
{
    m_filter = filter;
    m_filterData = data;
}

// ConnectionManager::Open -- makes an end point for the address, 0 without a transport for it. The name is invented.
EndPoint *ConnectionManager::Open(StationURL *url)
{
    Transport *transport = m_transports.Find(url);
    if (transport == 0) {
        return 0;
    }
    EndPoint *endPoint = transport->CreateEndPoint(url);
    if (endPoint != 0) {
        endPoint->SetProtocol(m_pProtocol);
    }
    return endPoint;
}

// ConnectionManager::AcceptRequest -- asks the program. The name is invented.
bool ConnectionManager::AcceptRequest(int, int, Buffer *request, EndPoint *endPoint)
{
    if (m_filter != 0) {
        Buffer answer(0x400);
        if (!m_filter(m_filterData, request, &answer, endPoint)) {
            return false;
        }
        *request = answer;
    }
    return true;
}

// ConnectionManager::OnConnectionRequest -- a station wants to connect. The name is invented.
bool ConnectionManager::OnConnectionRequest(int first, int second, Buffer *request, EndPoint *endPoint)
{
    Context::SetCurrent(m_context);
    if (!m_bStarted) {
        return false;
    }
    if (!AcceptRequest(first, second, request, endPoint)) {
        return false;
    }
    endPoint->SetProtocol(m_pProtocol);
    return true;
}

// ConnectionManager::Connect -- starts the job that tries the addresses. The name is invented.
bool ConnectionManager::Connect(CallContext *context, Buffer *data, Buffer *answer, const List<StationURL> &urls,
    EndPoint **result, int milliseconds)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!context->Begin()) {
        return false;
    }
    context->Register();
    Job *job = new (L"ConnectionManager.cpp", 0x51) JobConnectEndPoint(this, context->GetRegisterId(), data, answer,
        urls, result, GetDeadline(milliseconds));
    Scheduler::GetInstance()->Queue(job, false);
    return true;
}

// ConnectionManager::OnDisconnected -- tells the caller how it went. The name is invented.
void ConnectionManager::OnDisconnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    unsigned int callId = (unsigned int)data.m_pointer;
    CallContextRegister *calls = Core::GetInstance()->GetCallContextRegister();
    CallContext *context = calls->Find(callId);
    if (context != 0) {
        if (result == true) {
            context->SetState(CallContext::CallSuccess, result, true);
        } else {
            context->SetState(CallContext::CallFailure, result, true);
        }
    }
    endPoint->ReleaseReference();
}

// ConnectionManager::Disconnect -- closes a connection. The name is invented.
bool ConnectionManager::Disconnect(CallContext *context, EndPoint *endPoint)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (context->Begin()) {
        context->Register();
        EndPoint::CallbackData data((void *)context->GetRegisterId());
        bool success = true;
        Result result = endPoint->Disconnect(OnDisconnected, data, 5000);
        if (result == success) {
            return true;
        }
    }
    return false;
}

// ConnectionManager::Disconnect -- closes a connection and waits until it is closed. The name is invented.
bool ConnectionManager::Disconnect(EndPoint *endPoint)
{
    CallContext context;
    if (!Disconnect(&context, endPoint)) {
        return false;
    }
    return context.Wait(CallContext::FOREVER);
}

} // namespace Quazal
