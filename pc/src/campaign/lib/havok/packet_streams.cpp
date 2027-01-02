// packet_streams.cpp -- hkPacketReader and hkPacketWriter
//
// The names in this file are invented.
#include "binary_packets.h"

hkPacketReader::hkPacketReader(hkTextPool* texts) : m_texts(texts)
{
    if (m_texts) {
        m_texts->addReference();
    } else {
        m_texts = new hkTextPool;
    }
}

int hkPacketWriter::write(const hkDataPacket* packet)
{
    return writeData(packet->getData(), packet->getNumBytes(), packet->m_name.getText(), packet->m_typeName.getText());
}

int hkPacketWriter::write(const hkObjectPacket* packet)
{
    return writeObject(
        packet->m_class, packet->m_cinfo.begin(), packet->m_name.getText(), packet->m_ownerName.getText());
}
