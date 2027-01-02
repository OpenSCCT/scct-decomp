// do_protocol_messages.cpp -- sends new objects to other stations and answers a migration
#include "do_protocol.h"

#include "job_scheduler.h"

namespace Quazal {

void AppendHandles(Message *message, List<DOHandle> *handles);                          // invented name
void ExtractHandles(Message *message, List<DOHandle> *handles);                         // invented name

// AppendBuffer -- writes a block of bytes behind its size. The name is invented.
inline void AppendBuffer(Message *message, Buffer *data)
{
    *message << data->GetSize();
    message->Append(data->GetData(), data->GetSize());
}

// DOProtocolClient::Create -- makes a copy of an object. The name is invented.
bool DOProtocolClient::Create(DuplicationProtocol *context, const DOHandle &object, const DOHandle &master,
    const unsigned char &generation, Buffer *data)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Message message;
    m_pBroker->AppendId(&message, m_id, SIDE_SERVER);
    bool begun = BeginRequest(&message, context);
    if (!begun) {
        return begun;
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
    bool begun = BeginRequest(&message, context);
    if (!begun) {
        return begun;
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

// DOProtocolServer::AnswerMigrate -- lets this station become the master. The name is invented.
void DOProtocolServer::AnswerMigrate(Message *request, Message *response, DOProtocolServer *server)
{
    Message *message = request;
    unsigned short callId;
    *message >> callId;
    DOHandle source;
    *message >> source;
    DOHandle object;
    *message >> object;
    DOHandle station;
    *message >> station;
    unsigned char generation;
    *message >> generation;
    List<DOHandle> duplicas;
    ExtractHandles(message, &duplicas);
    server->OnMigrate(callId, source, object, station, generation, &duplicas);
    AppendMethodId(response, METHOD_MIGRATE + METHOD_RESPONSE);
}

} // namespace Quazal
