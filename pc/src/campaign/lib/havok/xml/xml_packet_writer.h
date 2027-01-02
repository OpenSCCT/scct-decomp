// xml_packet_writer.h -- hkXmlPacketWriter, which writes packets as XML text
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_XML_XML_PACKET_WRITER_H
#define CAMPAIGN_LIB_HAVOK_XML_XML_PACKET_WRITER_H

#include "../binary_packets.h"

// VIEW: part of hkOutStream, to be joined with hk_streams.h
class hkCheckedOutStream : public hkOutStream {
public:
    hkBool isGood(); // 0x5017d0
};

// VIEW: part of hkClassMember, to be joined with hk_serializable.h
struct hkLinkedClassMember : public hkClassMember {
    const hkClass* getClass() const;    // 0x502da0
    const hkClassEnum* getEnum() const; // 0x502dd0
};

// The table is at 0x1116fdd8.
class hkXmlPacketWriter : public hkPacketWriter {
public:
    // Files of version 2 name only the class of an object and leave out the types of its members.
    enum { SHORT_FORM = 2 };

    hkXmlPacketWriter(hkStreamWriter* writer, hkTextPool* texts, int version); // 0x6efe70
    virtual ~hkXmlPacketWriter();                                              // 0x6eedf0
    virtual int writeObject(const hkClass* type, const void* cinfo, const char* name, const char* ownerName);
    virtual int writeData(const void* data, int numBytes, const char* name, const char* typeName);
    virtual hkTextPool* getTexts() const;

    void writeDeclaration(); // 0x6ef1e0
    void writeStart();       // 0x6ef210
    void writeEnd();         // 0x6ef280

    hkStreamWriter* m_writer;
    hkTextPool* m_texts;
    int m_version;
};

#endif // CAMPAIGN_LIB_HAVOK_XML_XML_PACKET_WRITER_H
