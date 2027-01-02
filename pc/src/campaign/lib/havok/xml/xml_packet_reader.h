// xml_packet_reader.h -- hkXmlPacketReader, which reads packets from XML text
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_XML_XML_PACKET_READER_H
#define CAMPAIGN_LIB_HAVOK_XML_XML_PACKET_READER_H

#include "../binary_packets.h"
#include "xml_parser.h"

// VIEW: part of hkClassMember, to be joined with hk_serializable.h
struct hkLinkedClassMember : public hkClassMember {
    const hkClass* getClass() const;    // 0x502da0
    const hkClassEnum* getEnum() const; // 0x502dd0
};

// VIEW: part of hkXmlToken, to be joined with xml_parser.h
class hkXmlTypedToken : public hkXmlToken {
public:
    // The token as the start of an element, or 0 when it is something else. An invented name.
    hkXmlStart* asStart() { return m_type == START ? (hkXmlStart*)this : 0; }
    // The same for the end of an element. An invented name.
    hkXmlEnd* asEnd() { return m_type == END ? (hkXmlEnd*)this : 0; }
    // The same for the text between two elements. An invented name.
    hkXmlCharacters* asCharacters() { return m_type == CHARACTERS ? (hkXmlCharacters*)this : 0; }
};

// VIEW: part of hkXmlParser, to be joined with xml_parser.h
class hkXmlPacketParser : public hkXmlParser {
public:
    hkStreamReader* getReader() const; // 0x7917c0
};

// The table is at 0x1116fff0.
class hkXmlPacketReader : public hkPacketReader {
public:
    hkXmlPacketReader(hkStreamReader* reader, hkTextPool* texts); // 0x6eff70
    virtual ~hkXmlPacketReader();                                 // 0x6effb0
    virtual hkPacket* read(const hkClassNames* classes);

    hkXmlPacketParser* m_parser;
};

#endif // CAMPAIGN_LIB_HAVOK_XML_XML_PACKET_READER_H
