// timeout_queue.cpp -- the packets that wait for an acknowledgement, the next one to send again first
#include "critical_section_object.h"

#include "job_scheduler.h"
#include "packet.h"
#include "resend_timeout.h"
#include "timeout_queue.h"

namespace Quazal {

// VIEW: part of PRUDPEndPoint, to be joined with its header
// PRUDPEndPoint.cpp names the class. The name of its member is invented.
class PRUDPEndPoint {
public:
    void HandleTimeout(PacketOut *packet);                                                  // 0x4e8dd0
};

// TimeoutQueue::~TimeoutQueue -- waits until nobody uses the queue.
TimeoutQueue::~TimeoutQueue()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
}

// TimeoutQueue::Remove -- the name is invented.
void TimeoutQueue::Remove(PacketOut *packet)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    List<PacketOut *>::iterator i;
    for (i = m_packets.begin(); i != m_packets.end(); ++i) {
        if (*i == packet) {
            break;
        }
    }
    if (i != m_packets.end()) {
        m_packets.erase(i);
        packet->ReleaseReference();
        m_waterMark.Decrease(1);
    }
}

// TimeoutQueue::CheckTimeouts -- gives the packets whose time has come to their end points. The name is invented.
void TimeoutQueue::CheckTimeouts()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    while (!m_packets.empty()) {
        PacketOut *packet = m_packets.front();
        if (!packet->GetResendTimeout()->IsDue() && !packet->GetResendTimeout()->IsExpired()) {
            break;
        }
        m_packets.pop_front();
        PRUDPEndPoint *endPoint = packet->GetEndPoint();
        endPoint->HandleTimeout(packet);
        packet->ReleaseReference();
        m_waterMark.Decrease(1);
    }
}

// TimeoutQueue::TimeoutQueue -- an empty queue.
TimeoutQueue::TimeoutQueue()
    : m_waterMark(L"TimeoutQueue", 60000)
{
}

// TimeoutQueue::Add -- starts the packet's timeout and finds its place. The name is invented.
void TimeoutQueue::Add(PacketOut *packet)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    packet->GetResendTimeout()->Restart();
    List<PacketOut *>::iterator i;
    for (i = m_packets.begin(); i != m_packets.end(); ++i) {
        if (!(*(*i)->GetResendTimeout() < *packet->GetResendTimeout())) {
            break;
        }
    }
    packet->AddReference();
    m_packets.insert(i, packet);
    m_waterMark.Increase(1);
}

} // namespace Quazal
