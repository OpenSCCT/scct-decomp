// job_process_protocol_message.h -- the job that deals with a call of another station
#ifndef CAMPAIGN_QUAZAL_JOB_PROCESS_PROTOCOL_MESSAGE_H
#define CAMPAIGN_QUAZAL_JOB_PROCESS_PROTOCOL_MESSAGE_H

#include "job_base.h"
#include "protocol.h"

namespace Quazal {

// Its text, "ProcessProtocoMessage", names the class. The other names are invented.
class JobProcessProtocolMessage : public Job {
public:
    // 0x4e9a20
    JobProcessProtocolMessage(ProtocolRequestBroker *broker, EndPoint *endPoint, Buffer *packet);
    virtual ~JobProcessProtocolMessage();                                               // slot 0: 0x4e9aa0
    virtual void Prepare();                                                             // slot 3: 0x4e9ad0
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4e9a90

private:
    ProtocolOperation m_operation;      // +0x64
    ProtocolRequestBroker *m_pBroker;   // +0x90
    EndPoint *m_pEndPoint;              // +0x94
    Buffer *m_pPacket;                  // +0x98
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOB_PROCESS_PROTOCOL_MESSAGE_H
