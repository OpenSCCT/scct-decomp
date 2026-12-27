// job_process_message.h -- the jobs that deal with the messages of other stations
#ifndef CAMPAIGN_QUAZAL_JOB_PROCESS_MESSAGE_H
#define CAMPAIGN_QUAZAL_JOB_PROCESS_MESSAGE_H

#include "job_base.h"
#include "message.h"

namespace Quazal {

class ObjDupProtocol;

// Deals with a message that has arrived. The name of the job names the class; its members' names are invented.
class JobProcessMessage : public Job {
public:
    JobProcessMessage(ObjDupProtocol *protocol, Message *message);                      // 0x4d6eb0
    virtual ~JobProcessMessage();                                                       // slot 0
    virtual void Prepare();                                                             // slot 3: 0x4d6f40
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4d6f50

    void ForgetMessage();                                                               // 0x4d6f30

private:
    ObjDupProtocol *m_pProtocol;    // +0x64
    Message *m_pMessage;            // +0x68
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOB_PROCESS_MESSAGE_H
