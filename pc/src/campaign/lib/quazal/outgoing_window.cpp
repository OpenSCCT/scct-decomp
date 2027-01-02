// outgoing_window.cpp -- the packets that wait until they may be sent or until they are acknowledged
#include "critical_section_object.h"

#include "job_scheduler.h"
#include "packet_window.h"

namespace Quazal {

// OutgoingWindow::GetPacket -- the packet at a place, or 0 at the end. The name is invented.
PacketOut *OutgoingWindow::GetPacket(Iterator position)
{
    if (position != m_packets.end()) {
        return position->second;
    }
    return 0;
}

// OutgoingWindow::CanSend -- whether a packet waits and the other station has room for it. The name is invented.
bool OutgoingWindow::CanSend()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    return m_sendId.GetDistance(m_firstId) < m_size && m_nextId != m_sendId;
}

// OutgoingWindow::IsEmpty -- whether every packet has been acknowledged. The name is invented.
bool OutgoingWindow::IsEmpty()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    return m_firstId == m_nextId;
}

// OutgoingWindow::LockFirst -- the first place; Unlock has to follow. The name is invented.
OutgoingWindow::Iterator OutgoingWindow::LockFirst()
{
    CriticalSection &section = Scheduler::GetDispatchLock();
    if (!g_bLockingDisabled) {
        section.Enter();
    }
    return m_packets.begin();
}

// OutgoingWindow::Unlock -- the name is invented.
void OutgoingWindow::Unlock()
{
    CriticalSection &section = Scheduler::GetDispatchLock();
    if (!g_bLockingDisabled) {
        section.Leave();
    }
}

// OutgoingWindow::HasData -- whether a packet with data waits. The name is invented.
bool OutgoingWindow::HasData()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    return m_dataCount > 0;
}

// OutgoingWindow::GetDataCount -- the name is invented.
unsigned int OutgoingWindow::GetDataCount()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    return m_dataCount;
}

// OutgoingWindow::Trace -- a line in the log for each packet. The name is invented.
void OutgoingWindow::Trace() const
{
    for (PacketMap::const_iterator i = m_packets.begin(); i != m_packets.end(); ++i) {
        i->second->Trace(1);
    }
}

// OutgoingWindow::GetNextToSend -- 0 if nothing waits or if the other station has no room. The name is invented.
PacketOut *OutgoingWindow::GetNextToSend()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    PacketOut *packet = 0;
    if (m_sendId.GetDistance(m_firstId) < m_size) {
        Iterator position;
    position = m_packets.find(m_sendId);
        if (position != m_packets.end()) {
            m_sendId++;
            packet = position->second;
        }
    }
    return packet;
}

// OutgoingWindow::Find -- the packet with a number, or 0. The name is invented.
PacketOut *OutgoingWindow::Find(SequenceNumber id)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Iterator position;
    position = m_packets.find(id);
    if (position != m_packets.end()) {
        position->second->GetSequenceId();
        return position->second;
    }
    return 0;
}

// OutgoingWindow::Clear -- the name is invented.
void OutgoingWindow::Clear()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Iterator i = m_packets.begin();
    while (i != m_packets.end()) {
        Iterator current = i++;
        s_waterMark.Decrease(1);
        current->second->ReleaseReference();
        m_packets.erase(current);
    }
    m_firstId = m_sendId = m_nextId;
    m_dataCount = 0;
}

// OutgoingWindow::Acknowledge -- the other station has got the packet with the number. The name is invented.
void OutgoingWindow::Acknowledge(SequenceNumber id)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Iterator position;
    position = m_packets.find(id);
    if (position != m_packets.end()) {
        PacketOut *packet = position->second;
        if (id == m_firstId) {
            Iterator next = position;
            ++next;
            if (next == m_packets.end()) {
                m_firstId = m_nextId;
            } else {
                m_firstId = next->first;
            }
        }
        m_packets.erase(position);
        if (packet->GetType() == Packet::TYPE_DATA) {
            m_dataCount--;
        }
        s_waterMark.Decrease(1);
        packet->ReleaseReference();
    }
}

// OutgoingWindow::Add -- gives the packet its number. The name is invented.
void OutgoingWindow::Add(PacketOut *packet)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    packet->AddReference();
    s_waterMark.Increase(1);
    if (packet->GetType() == Packet::TYPE_DATA) {
        m_dataCount++;
    }
    m_packets[m_nextId] = packet;
    packet->SetSequenceId(m_nextId);
    m_nextId++;
}

// OutgoingWindow::~OutgoingWindow -- gives up the packets.
OutgoingWindow::~OutgoingWindow()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Clear();
}

// OutgoingWindow::OutgoingWindow -- the first packet gets the number 1.
OutgoingWindow::OutgoingWindow(unsigned int size)
{
    m_size = (unsigned short)size;
    m_nextId = 1;
    m_sendId = 1;
    m_firstId = 1;
    m_dataCount = 0;
}

} // namespace Quazal
