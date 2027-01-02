// incoming_packet.cpp -- a packet that has come from another station
#include "packet.h"
#include "packet_streams.h"

namespace Quazal {

// PacketIn::PacketIn -- a packet with room for its payload.
PacketIn::PacketIn()
{
    SetPayload(new (L"PacketIn.cpp", 0x1b) Buffer(0x400));
}

// PacketIn::Read -- takes the header and the payload from the data, if its checksum is right. The name is invented.
bool PacketIn::Read(Buffer *data)
{
    unsigned int sequenceId;
    if (data->GetSize() > 0
        && data->Read(&m_source, 1, 0)
        && data->Read(&m_destination, 1, 1)
        && data->Read(&m_typeAndFlags, 1, 2)
        && data->Read(&m_sessionId, 1, 3)
        && data->Read(&m_signature, 4, 4)
        && (sequenceId = 0, data->Read(&sequenceId, 2, 8))) {
        unsigned int position = 10;
        m_sequenceId = (unsigned short)sequenceId;
        if (GetType() == TYPE_SYN || GetType() == TYPE_CONNECT) {
            data->Read(&m_connectionSignature, 4, 10);
            position = 14;
        }
        if (GetType() == TYPE_DATA) {
            data->Read(&m_fragmentId, 1, position);
            position++;
        }
        unsigned int streamType = GetSource().GetStreamType();
        if (!data->IsChecksumValid(GetRootTransport()->GetChecksumSeed(streamType))) {
            return false;
        }
        data->DropLastByte();
        GetPayload()->Clear();
        if (!GetPayload()->Append(data->GetData() + position, data->GetSize() - position, Buffer::AT_END)) {
            return false;
        }
        PacketFilter *filter = GetRootTransport()->GetFilter(streamType);
        if (filter != 0 && GetPayload()->GetSize() > 0) {
            filter->Undo(GetPayload());
        }
        return true;
    }
    return false;
}

} // namespace Quazal
