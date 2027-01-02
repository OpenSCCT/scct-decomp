// binary_packet_writer_end.cpp -- the end of a writer of binary packets
#include "binary_packets.h"

// Frees the table of texts and lets go of the writer and the texts. Invented name.
hkBinaryPacketWriter::~hkBinaryPacketWriter()
{
    delete m_table;
    m_writer->removeReference();
    m_texts->removeReference();
}
