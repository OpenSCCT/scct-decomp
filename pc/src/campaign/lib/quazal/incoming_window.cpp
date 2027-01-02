// incoming_window.cpp -- the packets that have come too early
#include "packet_window.h"

namespace Quazal {

// IncomingWindow::Trace -- a line in the log for each packet. The name is invented.
void IncomingWindow::Trace() const
{
    for (PacketMap::const_iterator i = m_packets.begin(); i != m_packets.end(); ++i) {
        i->second->Trace(1);
    }
}

// IncomingWindow::GetNext -- the packet whose turn it is, or 0. The name is invented.
PacketIn *IncomingWindow::GetNext()
{
    PacketIn *packet = 0;
    PacketMap::iterator position;
    position = m_packets.find(m_nextId);
    if (position != m_packets.end()) {
        packet = position->second;
        m_nextId++;
    }
    return packet;
}

// IncomingWindow::Clear -- the name is invented.
void IncomingWindow::Clear()
{
    PacketMap::iterator i = m_packets.begin();
    while (i != m_packets.end()) {
        PacketMap::iterator current = i++;
        s_waterMark.Decrease(1);
        current->second->ReleaseReference();
        m_packets.erase(current);
    }
}

// IncomingWindow::Remove -- the name is invented.
void IncomingWindow::Remove(PacketIn *packet)
{
    m_packets.erase(packet->GetSequenceId());
    s_waterMark.Decrease(1);
    packet->ReleaseReference();
}

// IncomingWindow::~IncomingWindow -- gives up the packets.
IncomingWindow::~IncomingWindow()
{
    Clear();
}

// IncomingWindow::Add -- forgets a packet that has come before. The name is invented.
void IncomingWindow::Add(PacketIn *packet)
{
    if (packet->GetSequenceId() >= m_nextId) {
        PacketMap::iterator position;
        position = m_packets.find(packet->GetSequenceId());
        if (position == m_packets.end()) {
            s_waterMark.Increase(1);
            packet->AddReference();
            m_packets[packet->GetSequenceId()] = packet;
        }
    }
}

// IncomingWindow::IncomingWindow -- the first packet has the number 1.
IncomingWindow::IncomingWindow()
{
    m_nextId = 1;
}

} // namespace Quazal
