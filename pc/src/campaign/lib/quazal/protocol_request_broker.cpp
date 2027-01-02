// protocol_request_broker.cpp -- passes messages on to the protocols, from ProtocolRequestBroker.cpp
#include "protocol.h"

#include "job_process_protocol_message.h"
#include "job_scheduler.h"
#include "log.h"

namespace Quazal {

// ProtocolRequestBroker::GetCurrentUser -- who has made the call that this thread answers. The name is a guess.
unsigned int ProtocolRequestBroker::GetCurrentUser()
{
    return CallerStack::GetInstance()->GetUser();
}

// ProtocolRequestBroker::GetCurrentStation -- where the call comes from that this thread answers. The name is
// invented.
unsigned int ProtocolRequestBroker::GetCurrentStation()
{
    return CallerStack::GetInstance()->GetStation();
}

// ProtocolRequestBroker::Dispatch -- passes a call on to its protocol. The name is invented.
void ProtocolRequestBroker::Dispatch(ServerProtocol *protocol, Message *request, Message *response, bool *handled,
    EndPoint *endPoint)
{
    unsigned int callId = Protocol::ExtractCallId(request);
    Message content;
    *handled = false;
    if (protocol == 0) {
        *handled = true;
        GetCurrentOperation()->SetResult(Result(RESULT_NOT_IMPLEMENTED));
    } else {
        protocol->Receive(request, &content, handled, endPoint);
    }
    if (*handled) {
        Protocol::AppendResponse(response, GetCurrentOperation(), callId, &content);
    }
}

// ProtocolRequestBroker::MakeId -- the number of a protocol with the bit for its side. The name is invented.
unsigned char ProtocolRequestBroker::MakeId(unsigned char id, Protocol::Side side)
{
    if (side == Protocol::SIDE_SERVER) {
        return id | PROTOCOL_SERVER_BIT;
    }
    return id;
}

// ProtocolRequestBroker::GetNumber -- the number of a protocol without the bit for its side. The name is
// invented.
unsigned int ProtocolRequestBroker::GetNumber(unsigned char id)
{
    return id & PROTOCOL_ID_MASK;
}

// ProtocolRequestBroker::IsServerId -- the name is invented.
bool ProtocolRequestBroker::IsServerId(unsigned char id)
{
    return (id & PROTOCOL_SERVER_BIT) == PROTOCOL_SERVER_BIT;
}

// ProtocolRequestBroker::GetPartnerId -- the number of the other side. The name is invented.
unsigned char ProtocolRequestBroker::GetPartnerId(unsigned char id)
{
    return id ^ PROTOCOL_SERVER_BIT;
}

// ProtocolRequestBroker::AppendId -- writes the number of a protocol. The name is invented.
void ProtocolRequestBroker::AppendId(Message *message, unsigned char id, Protocol::Side side)
{
    *message << MakeId(id, side);
}

// ProtocolRequestBroker::Receive -- leaves a message to a job. The name is a guess.
void ProtocolRequestBroker::Receive(EndPoint *endPoint, Buffer *packet)
{
    Job *job = new (L"ProtocolRequestBroker.cpp", 0x90) JobProcessProtocolMessage(this, endPoint, packet);
    Scheduler::GetInstance()->Queue(job, false);
}

// ProtocolRequestBroker::CallUnlocked -- lets a protocol of this program answer a call. The name is invented.
Result ProtocolRequestBroker::CallUnlocked(Message *request, ClientProtocol *client, ServerProtocol *server,
    EndPoint *endPoint)
{
    Message response;
    bool handled = true;
    if (client->IsLocal()) {
        server->SetLocalCaller(client->GetCallingUser(), client->GetCallingStation());
    }
    Result result;
    {
        ProtocolOperation operation;
        ProtocolScope scope(&m_callbacks, &operation);
        Dispatch(server, request, &response, &handled, endPoint);
        result = GetCurrentOperation()->GetResult();
    }
    if (handled) {
        ScopedLock lock(Scheduler::GetDispatchLock());
        client->ReceiveResponse(&response, 0);
    }
    return result;
}

// ProtocolRequestBroker::OnDisconnected -- tells the protocols and gives up the calls. The name is a guess.
void ProtocolRequestBroker::OnDisconnected(EndPoint *endPoint)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (endPoint->GetStation() != DOHandle(0) && endPoint->GetUser() != 0) {
        ProtocolMap::iterator i = m_protocols.begin();
        ProtocolMap::iterator end = m_protocols.end();
        while (i != end) {
            Protocol *protocol = i->second;
            {
                unsigned int station = endPoint->GetStation().GetValue();
                unsigned int user = endPoint->GetUser();
                CallerScope caller(user, station);
                protocol->OnDisconnected(endPoint);
            }
            ++i;
        }
        Core::GetInstance()->GetCallContextRegister()->CancelCallsTo(endPoint->GetStation().GetValue());
    }
}

// ProtocolRequestBroker::OnFault -- tells the protocols and gives up the calls. The name is a guess.
void ProtocolRequestBroker::OnFault(EndPoint *endPoint, int reason)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (endPoint->GetStation() != DOHandle(0) && endPoint->GetUser() != 0) {
        ProtocolMap::iterator i = m_protocols.begin();
        ProtocolMap::iterator end = m_protocols.end();
        while (i != end) {
            Protocol *protocol = i->second;
            {
                unsigned int station = endPoint->GetStation().GetValue();
                unsigned int user = endPoint->GetUser();
                CallerScope caller(user, station);
                protocol->OnFault(endPoint, reason);
            }
            ++i;
        }
        Core::GetInstance()->GetCallContextRegister()->CancelCallsTo(endPoint->GetStation().GetValue());
    }
}

// ProtocolRequestBroker::Call -- lets a protocol of this program answer a call. The name is invented.
Result ProtocolRequestBroker::Call(Message *request, ClientProtocol *client, ServerProtocol *server,
    EndPoint *endPoint)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (server->GetBroker() == 0) {
        server->SetBroker(this);
    }
    return CallUnlocked(request, client, server, endPoint);
}

// ProtocolRequestBroker::Unregister -- takes a protocol off the list. The name is invented.
void ProtocolRequestBroker::Unregister(Protocol *protocol)
{
    unsigned char id = MakeId(protocol->GetId(), protocol->GetSide());
    ProtocolMap::iterator i = m_protocols.find(id);
    if (i == m_protocols.end()) {
        protocol->LogStatus(1);
        return;
    }
    m_protocols.erase(i);
}

// ProtocolRequestBroker::Register -- puts a protocol on the list. The name is invented.
bool ProtocolRequestBroker::Register(Protocol *protocol)
{
    if (protocol->GetBroker() != this) {
        protocol->SetBroker(this);
    }
    unsigned char id = MakeId(protocol->GetId(), protocol->GetSide());
    ProtocolMap::iterator i = m_protocols.find(id);
    if (i != m_protocols.end()) {
        protocol->LogStatus(1);
        return false;
    }
    m_protocols[id] = protocol;
    return true;
}

// ProtocolRequestBroker::~ProtocolRequestBroker -- has nothing to do.
ProtocolRequestBroker::~ProtocolRequestBroker()
{
}

// ProtocolRequestBroker::Find -- the protocol with this number, or a copy of the parent's. The name is invented.
Protocol *ProtocolRequestBroker::Find(unsigned char id)
{
    ProtocolMap::iterator i = m_protocols.find(id);
    if (i == m_protocols.end()) {
        if (m_pParent != 0) {
            ScopedLock lock(Scheduler::GetDispatchLock());
            Protocol *original = m_pParent->Find(id);
            if (original == 0) {
                return 0;
            }
            Protocol *copy = original->CreateCopy();
            if (copy == 0) {
                original->LogStatus(1);
            }
            if (copy->GetId() == 0) {
                copy->SetId(original->GetId());
            }
            Register(copy);
            return copy;
        }
        return 0;
    }
    return i->second;
}

// ProtocolRequestBroker::CopyServers -- copies those of the parent's protocols that this list lacks. The name is
// invented.
bool ProtocolRequestBroker::CopyServers()
{
    if (m_pParent == 0) {
        return true;
    }
    ScopedLock lock(Scheduler::GetDispatchLock());
    ProtocolMap::iterator i = m_pParent->m_protocols.begin();
    while (i != m_pParent->m_protocols.end()) {
        if (i->second->GetSide() == Protocol::SIDE_SERVER && m_protocols.find(i->first) == m_protocols.end()) {
            Protocol *original = i->second;
            Protocol *copy = original->CreateCopy();
            if (copy == 0) {
                original->LogStatus(1);
            } else {
                if (copy->GetId() == 0) {
                    copy->SetId(original->GetId());
                }
                Register(copy);
            }
        }
        ++i;
    }
    return true;
}

// ProtocolRequestBroker::Dispatch -- passes a call on to the protocol with this number. The name is invented.
void ProtocolRequestBroker::Dispatch(unsigned char id, Message *request, Message *response, bool *handled,
    EndPoint *endPoint)
{
    ServerProtocol *protocol = (ServerProtocol *)Find(id);
    if (protocol == 0 && (id & PROTOCOL_ID_MASK) == 1) {
        *handled = false;
        return;
    }
    unsigned int callId = Protocol::ExtractCallId(request);
    Message content;
    *handled = false;
    if (protocol == 0) {
        Log::Printf(3, L"Received a message sent to an unknown protocol (ID %d, Type %s)", GetNumber(id),
            (id & PROTOCOL_SERVER_BIT) != 0 ? L"server" : L"client");
        *handled = true;
        GetCurrentOperation()->SetResult(Result(RESULT_NOT_IMPLEMENTED));
    } else {
        protocol->Receive(request, &content, handled, endPoint);
    }
    if (*handled) {
        Protocol::AppendProtocolId(response, id ^ PROTOCOL_SERVER_BIT);
        Protocol::AppendResponse(response, GetCurrentOperation(), callId, &content);
    }
}

// ProtocolRequestBroker::DispatchResponse -- passes an answer on to the protocol with this number. The name is
// invented.
void ProtocolRequestBroker::DispatchResponse(unsigned char id, Message *message, EndPoint *endPoint)
{
    ClientProtocol *protocol = (ClientProtocol *)Find(id);
    if (protocol == 0) {
        Log::Printf(3, L"Received a message sent to an unknown client protocol (ID %d)", GetNumber(id));
        return;
    }
    protocol->ReceiveResponse(message, endPoint);
}

// ProtocolRequestBroker::Register -- puts a protocol on the list under this number. The name is invented.
void ProtocolRequestBroker::Register(Protocol *protocol, unsigned char id)
{
    protocol->SetId(id);
    protocol->SetFlags(Protocol::FLAG_REGISTER);
    Register(protocol);
}

// ProtocolRequestBroker::ProtocolRequestBroker -- starts without protocols.
ProtocolRequestBroker::ProtocolRequestBroker(ProtocolRequestBroker *parent)
{
    m_pParent = parent;
    m_pEndPoint = 0;
    m_pListener = 0;
    if (!s_bQueriesSet) {
        SetStationQuery(GetCurrentStation);
        SetUserQuery(GetCurrentUser);
        s_bQueriesSet = true;
    }
}

// ProtocolRequestBroker::Find -- the protocol with this number on one side. The name is invented.
Protocol *ProtocolRequestBroker::Find(unsigned char id, Protocol::Side side)
{
    return Find(MakeId(id, side));
}

// ProtocolRequestBroker::Receive -- deals with a message. The name is invented.
void ProtocolRequestBroker::Receive(ProtocolOperation *operation, EndPoint *endPoint, Buffer *packet)
{
    m_pEndPoint = endPoint;
    bool isListening = false;
    if (m_pListener != 0) {
        isListening = m_pListener->BeginReceive(endPoint);
    }
    Message message(packet);
    unsigned char id;
    message >> id;
    if ((id & PROTOCOL_SERVER_BIT) != 0) {
        ProtocolScope scope(&m_callbacks, operation);
        Message response;
        bool handled = false;
        Dispatch(id, &message, &response, &handled, endPoint);
        if (!operation->IsPostponed() && handled) {
            endPoint->Send(response.GetBuffer(), 1);
        }
    } else {
        ScopedLock lock(Scheduler::GetDispatchLock());
        if (m_pParent != 0) {
            m_pParent->DispatchResponse(id, &message, endPoint);
        } else {
            DispatchResponse(id, &message, endPoint);
        }
    }
    if (m_pListener != 0 && isListening == true) {
        m_pListener->EndReceive(endPoint);
    }
    m_pEndPoint = 0;
}

} // namespace Quazal
