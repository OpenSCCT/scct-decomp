// do_protocol.cpp -- the protocol that makes copies of objects on other stations
#include "do_protocol.h"

#include "job_scheduler.h"

namespace Quazal {

// DuplicationProtocol::~DuplicationProtocol -- gives up a call that is still under way.
DuplicationProtocol::~DuplicationProtocol()
{
    if (GetState() == CallInProgress) {
        ScopedLock lock(Scheduler::GetDispatchLock());
        if (GetState() == CallInProgress) {
            Complete(CallCancelled);
        }
    }
}

// DuplicationProtocol::OnStateChange -- forgets the results before the object is used again. The name is
// invented.
void DuplicationProtocol::OnStateChange(State, State newState)
{
    if (newState == Available) {
        m_results.clear();
    }
}

// DuplicationProtocol::DuplicationProtocol -- has no results yet.
DuplicationProtocol::DuplicationProtocol()
{
}

// AppendBuffer -- writes a block of bytes behind its size. The name is invented.
inline void AppendBuffer(Message *message, Buffer *data)
{
    *message << data->GetSize();
    message->Append(data->GetData(), data->GetSize());
}

// ExtractBuffer -- reads what AppendBuffer has written. The name is invented.
inline void ExtractBuffer(Message *message, Buffer *data)
{
    unsigned int size;
    *message >> size;
    unsigned char *bytes = message->GetBuffer()->GetData() + message->GetPosition();
    data->Append(bytes, size, Buffer::AT_END);
    message->Skip(size);
}

// AppendHandles -- writes a list of objects behind its length. The name is invented.
void AppendHandles(Message *message, List<DOHandle> *handles)
{
    *message << (unsigned int)handles->size();
    List<DOHandle>::iterator i = handles->begin();
    List<DOHandle>::iterator end = handles->end();
    while (i != end) {
        *message << (*i).GetValue();
        ++i;
    }
}

// ExtractHandles -- reads what AppendHandles has written. The name is invented.
void ExtractHandles(Message *message, List<DOHandle> *handles)
{
    handles->clear();
    unsigned int count;
    *message >> count;
    for (unsigned int i = 0; i < count; ++i) {
        DOHandle handle;
        *message >> handle;
        handles->push_back(handle);
    }
}

// DOProtocolServer::AnswerCreate -- the name is invented.
void DOProtocolServer::AnswerCreate(Message *request, Message *response, DOProtocolServer *server)
{
    DOHandle object;
    *request >> object;
    DOHandle master;
    *request >> master;
    unsigned char generation;
    *request >> generation;
    Buffer data(0x400);
    ExtractBuffer(request, &data);
    server->OnCreate(object, master, generation, &data);
    AppendMethodId(response, METHOD_CREATE + METHOD_RESPONSE);
}

// DOProtocolClient::ExtractResults -- the calls have no results. The name is invented.
void DOProtocolClient::ExtractResults(Message *message, CallContext *)
{
    switch ((unsigned short)ExtractMethodId(message)) {
    case METHOD_MIGRATE + METHOD_RESPONSE:
        break;
    case METHOD_CREATE + METHOD_RESPONSE:
        break;
    case METHOD_CREATE_FOR_MIGRATION + METHOD_RESPONSE:
        break;
    default:
        BreakOnError(Result(RESULT_NOT_IMPLEMENTED));
        break;
    }
}

// DuplicationProtocol::WriteMigration -- writes that another station becomes the master. The name is invented.
bool DuplicationProtocol::WriteMigration(DuplicationProtocol *context, Message *message,
    const unsigned short &callId, const DOHandle &source, const DOHandle &object, const DOHandle &station,
    const unsigned char &generation, List<DOHandle> *duplicas)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!Protocol::BeginRequest(message, context)) {
        return false;
    }
    Protocol::AppendMethodId(message, METHOD_MIGRATE);
    *message << callId;
    *message << source.GetValue();
    *message << object.GetValue();
    *message << station.GetValue();
    *message << generation;
    AppendHandles(message, duplicas);
    return true;
}

// DuplicationProtocol::WriteCreation -- writes an object that gets a copy. The name is invented.
bool DuplicationProtocol::WriteCreation(DuplicationProtocol *context, Message *message, const DOHandle &object,
    const DOHandle &master, const unsigned char &generation, Buffer *data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!Protocol::BeginRequest(message, context)) {
        return false;
    }
    Protocol::AppendMethodId(message, METHOD_CREATE);
    *message << object.GetValue();
    *message << master.GetValue();
    *message << generation;
    AppendBuffer(message, data);
    return true;
}

// DuplicationProtocol::WriteCreationForMigration -- writes an object for its new master. The name is invented.
bool DuplicationProtocol::WriteCreationForMigration(DuplicationProtocol *context, Message *message,
    const unsigned short &callId, const DOHandle &object, const DOHandle &master, const unsigned char &generation,
    Buffer *data, List<DOHandle> *duplicas)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!Protocol::BeginRequest(message, context)) {
        return false;
    }
    Protocol::AppendMethodId(message, METHOD_CREATE_FOR_MIGRATION);
    *message << callId;
    *message << object.GetValue();
    *message << master.GetValue();
    *message << generation;
    AppendBuffer(message, data);
    AppendHandles(message, duplicas);
    return true;
}

// DOProtocolClient::Migrate -- tells that another station becomes the master. The name is invented.
bool DOProtocolClient::Migrate(DuplicationProtocol *context, const unsigned short &callId, const DOHandle &source,
    const DOHandle &object, const DOHandle &station, const unsigned char &generation, List<DOHandle> *duplicas)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Message message;
    m_pBroker->AppendId(&message, m_id, SIDE_SERVER);
    if (!BeginRequest(&message, context)) {
        return false;
    }
    AppendMethodId(&message, METHOD_MIGRATE);
    message << callId;
    message << source.GetValue();
    message << object.GetValue();
    message << station.GetValue();
    message << generation;
    AppendHandles(&message, duplicas);
    return SendRequest(context, &message);
}

// DOProtocolClient::Create -- makes a copy of an object. The name is invented.
bool DOProtocolClient::Create(DuplicationProtocol *context, const DOHandle &object, const DOHandle &master,
    const unsigned char &generation, Buffer *data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Message message;
    m_pBroker->AppendId(&message, m_id, SIDE_SERVER);
    if (!BeginRequest(&message, context)) {
        return false;
    }
    AppendMethodId(&message, METHOD_CREATE);
    message << object.GetValue();
    message << master.GetValue();
    message << generation;
    AppendBuffer(&message, data);
    return SendRequest(context, &message);
}

// DOProtocolClient::CreateForMigration -- makes the copy that becomes the master. The name is invented.
bool DOProtocolClient::CreateForMigration(DuplicationProtocol *context, const unsigned short &callId,
    const DOHandle &object, const DOHandle &master, const unsigned char &generation, Buffer *data,
    List<DOHandle> *duplicas)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Message message;
    m_pBroker->AppendId(&message, m_id, SIDE_SERVER);
    if (!BeginRequest(&message, context)) {
        return false;
    }
    AppendMethodId(&message, METHOD_CREATE_FOR_MIGRATION);
    message << callId;
    message << object.GetValue();
    message << master.GetValue();
    message << generation;
    AppendBuffer(&message, data);
    AppendHandles(&message, duplicas);
    return SendRequest(context, &message);
}

// DOProtocolServer::AnswerMigrate -- the name is invented.
void DOProtocolServer::AnswerMigrate(Message *request, Message *response, DOProtocolServer *server)
{
    unsigned short callId;
    *request >> callId;
    DOHandle source;
    *request >> source;
    DOHandle object;
    *request >> object;
    DOHandle station;
    *request >> station;
    unsigned char generation;
    *request >> generation;
    List<DOHandle> duplicas;
    ExtractHandles(request, &duplicas);
    server->OnMigrate(callId, source, object, station, generation, &duplicas);
    AppendMethodId(response, METHOD_MIGRATE + METHOD_RESPONSE);
}

// DOProtocolServer::AnswerCreateForMigration -- the name is invented.
void DOProtocolServer::AnswerCreateForMigration(Message *request, Message *response, DOProtocolServer *server)
{
    unsigned short callId;
    *request >> callId;
    DOHandle object;
    *request >> object;
    DOHandle master;
    *request >> master;
    unsigned char generation;
    *request >> generation;
    Buffer data(0x400);
    ExtractBuffer(request, &data);
    List<DOHandle> duplicas;
    ExtractHandles(request, &duplicas);
    server->OnCreateForMigration(callId, object, master, generation, &data, &duplicas);
    AppendMethodId(response, METHOD_CREATE_FOR_MIGRATION + METHOD_RESPONSE);
}

// DOProtocolServer::Dispatch -- finds the function for a call. The name is invented.
void DOProtocolServer::Dispatch(Message *request, Message *response, bool *handled, EndPoint *)
{
    unsigned short method = ExtractMethodId(request);
    switch (method) {
    case METHOD_MIGRATE:
        AnswerMigrate(request, response, this);
        *handled = true;
        break;
    case METHOD_CREATE:
        AnswerCreate(request, response, this);
        *handled = true;
        break;
    case METHOD_CREATE_FOR_MIGRATION:
        AnswerCreateForMigration(request, response, this);
        *handled = true;
        break;
    default:
        SetResult(Result(RESULT_NOT_IMPLEMENTED));
        break;
    }
}

} // namespace Quazal
