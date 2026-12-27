// protocol_message_job.cpp -- the job that deals with a call of another station
#include "job_process_protocol_message.h"

namespace Quazal {

// JobProcessProtocolMessage::JobProcessProtocolMessage -- keeps the message and its sender.
JobProcessProtocolMessage::JobProcessProtocolMessage(ProtocolRequestBroker *broker, EndPoint *endPoint,
    Buffer *packet)
    : Job(L"ProcessProtocoMessage")
{
    m_pBroker = broker;
    m_pEndPoint = endPoint;
    m_pEndPoint->AddReference();
    m_pPacket = packet;
    m_pPacket->AddReference();
}

// JobProcessProtocolMessage::Trace -- does nothing in this build. The name is invented.
void JobProcessProtocolMessage::Trace(unsigned int) const
{
}

// JobProcessProtocolMessage::~JobProcessProtocolMessage -- lets the message and its sender go.
JobProcessProtocolMessage::~JobProcessProtocolMessage()
{
    m_pPacket->ReleaseReference();
    m_pEndPoint->ReleaseReference();
}

// JobProcessProtocolMessage::Prepare -- the work of the job. The name is invented.
void JobProcessProtocolMessage::Prepare()
{
    m_pBroker->Receive(&m_operation, m_pEndPoint, m_pPacket);
    if (m_operation.IsPostponed()) {
        SetState(Waiting);
        SetDelay(m_operation.GetPostponement());
    } else {
        SetState(Complete);
    }
}

} // namespace Quazal
