// packet.cpp -- what the sent and the received packets have in common
#include "packet.h"

namespace Quazal {

// Packet::SetPayload -- the packet takes over the caller's use of the buffer. The name is invented.
bool Packet::SetPayload(Buffer *payload)
{
    m_pPayload = payload;
    return true;
}

// Packet::GetDestination -- the name is invented.
VirtualPort Packet::GetDestination() const
{
    return m_destination;
}

// Packet::SetSource -- the name is invented.
void Packet::SetSource(VirtualPort port)
{
    m_source = port;
}

// Packet::GetSource -- the name is invented.
VirtualPort Packet::GetSource() const
{
    return m_source;
}

// Packet::SetAddress -- the address of the other station. The name is invented.
void Packet::SetAddress(const InetAddress &address)
{
    m_address = address;
}

// Packet::SetType -- clears the flags too. The name is invented.
void Packet::SetType(unsigned char type)
{
    m_typeAndFlags = (unsigned char)(type & 7);
}

// Packet::SetFlag -- the name is invented.
void Packet::SetFlag(unsigned char flag)
{
    m_typeAndFlags |= (unsigned char)(flag & 0xf8);
}

// Packet::ClearFlag -- the name is invented.
void Packet::ClearFlag(unsigned char flag)
{
    m_typeAndFlags &= (unsigned char)~(flag & 0xf8);
}

// Packet::HasFlag -- the name is invented.
bool Packet::HasFlag(unsigned char flag) const
{
    return (m_typeAndFlags & flag) != 0;
}

// Packet::GetTime -- the name is invented.
Time Packet::GetTime() const
{
    return m_time;
}

// Packet::Packet -- an empty packet.
Packet::Packet()
{
    m_sequenceId = SequenceNumber(0);
    m_typeAndFlags = 0;
    m_signature = 0;
    m_sessionId = 0;
    m_pPayload = 0;
    unk_ac = 0;
    unk_b4 = 0;
}

// Packet::~Packet -- gives up the payload.
Packet::~Packet()
{
    if (m_pPayload != 0) {
        m_pPayload->ReleaseReference();
    }
}

// Packet::SetSequenceId -- a text of the library names a sequence id.
void Packet::SetSequenceId(SequenceNumber id)
{
    m_sequenceId = id;
}

// Packet::GetSequenceId -- a text of the library names a sequence id.
SequenceNumber Packet::GetSequenceId() const
{
    return m_sequenceId;
}

// Packet::SetDestination -- the name is invented.
void Packet::SetDestination(VirtualPort port)
{
    m_destination = port;
}

} // namespace Quazal
