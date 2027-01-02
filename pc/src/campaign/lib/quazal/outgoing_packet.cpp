// outgoing_packet.cpp -- a packet on its way to another station
#include "packet.h"
#include "packet_streams.h"
#include "resend_timeout.h"

namespace Quazal {

// PacketOut::PacketOut -- a packet with its own use of the payload.
PacketOut::PacketOut(PRUDPEndPoint *endPoint, unsigned char type, unsigned char flags, Buffer *payload)
{
    SetType(type);
    SetFlag(flags);
    m_resendCount = 0;
    m_sendTime = (unsigned __int64)0;
    m_pEndPoint = endPoint;
    if (payload != 0) {
        SetPayload((Buffer *)payload->AddReference());
    }
    if (HasFlag(FLAG_W)) {
        m_pResendTimeout = new (L"PacketOut.cpp", 0x25) ResendTimeout;
    } else {
        m_pResendTimeout = 0;
    }
}

// PacketOut::~PacketOut -- deletes the timeout.
PacketOut::~PacketOut()
{
    delete m_pResendTimeout;
}

// PacketOut::Write -- appends the header, the payload and the checksum. The name is invented.
bool PacketOut::Write(Buffer *data)
{
    if (!data->Append(&m_source, 1, Buffer::AT_END)) {
        return false;
    }
    if (!data->Append(&m_destination, 1, Buffer::AT_END)) {
        return false;
    }
    if (!data->Append(&m_typeAndFlags, 1, Buffer::AT_END)) {
        return false;
    }
    if (!data->Append(&m_sessionId, 1, Buffer::AT_END)) {
        return false;
    }
    if (!data->Append(&m_signature, 4, Buffer::AT_END)) {
        return false;
    }
    unsigned short sequenceId = m_sequenceId.GetValue();
    if (!data->Append(&sequenceId, 2, Buffer::AT_END)) {
        return false;
    }
    if (GetType() == TYPE_SYN || GetType() == TYPE_CONNECT) {
        data->Append(&m_connectionSignature, 4, Buffer::AT_END);
    }
    if (GetType() == TYPE_DATA) {
        data->Append(&m_fragmentId, 1, Buffer::AT_END);
    }
    unsigned int streamType = GetSource().GetStreamType();
    if (GetPayload() != 0) {
        PacketFilter *filter = GetRootTransport()->GetFilter(streamType);
        if (filter != 0) {
            Buffer changed(GetPayload()->GetSize() + 0x40);
            filter->Apply(GetPayload(), &changed);
            *data += changed;
        } else {
            *data += *GetPayload();
        }
    }
    data->AppendChecksum(GetRootTransport()->GetChecksumSeed(streamType));
    return true;
}

} // namespace Quazal
