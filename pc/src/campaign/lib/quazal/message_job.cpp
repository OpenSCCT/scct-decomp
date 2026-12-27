// message_job.cpp -- the job that deals with a message of another station
#include "job_process_message.h"

#include "obj_dup_protocol.h"

namespace Quazal {

// JobProcessMessage::JobProcessMessage -- keeps the message.
JobProcessMessage::JobProcessMessage(ObjDupProtocol *protocol, Message *message)
    : Job(L"JobProcessMessage")
{
    m_pProtocol = protocol;
    m_pMessage = message;
}

// JobProcessMessage::~JobProcessMessage -- deletes the message if somebody has not kept it.
JobProcessMessage::~JobProcessMessage()
{
    if (m_pMessage != 0) {
        m_pProtocol->DeleteMessage(m_pMessage);
    }
}

// JobProcessMessage::ForgetMessage -- somebody else owns the message now. The name is invented.
void JobProcessMessage::ForgetMessage()
{
    m_pMessage = 0;
}

// JobProcessMessage::Prepare -- the work of the job. The name is invented.
void JobProcessMessage::Prepare()
{
    m_pProtocol->Process(this, m_pMessage);
}

// JobProcessMessage::Trace -- writes the job to the trace log. The name is invented.
void JobProcessMessage::Trace(unsigned int kinds) const
{
    Job::Trace(kinds);
}

} // namespace Quazal
