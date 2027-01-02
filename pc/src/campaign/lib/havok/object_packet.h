// object_packet.h -- hkObjectPacket, an object on its way between the memory and a file
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_OBJECT_PACKET_H
#define CAMPAIGN_LIB_HAVOK_OBJECT_PACKET_H

#include "hk_serializable.h"
#include "text_string.h"

// A piece of a file with a name (table at 0x1114a124).
class hkPacket : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_ARCHIVE)

    enum Kind { DATA = 1, OBJECT = 2 };

    hkPacket(int kind, const hkString& name) : m_kind(kind), m_name(name) {}

    int m_kind;
    hkString m_name;
};

// Bytes that the archive does not look into (table at 0x1114a128).
class hkDataPacket : public hkPacket {
public:
    hkDataPacket(const hkString& name) : hkPacket(DATA, name), m_numBytes(0), m_data(0) {}
    virtual ~hkDataPacket();

    const void* getData() const { return m_data; }
    int getNumBytes() const { return m_numBytes; }
    void setTypeName(const hkString& typeName);
    __forceinline void setTypeNameInline(const hkString& typeName) { m_typeName = typeName; }
    // Takes over the bytes.
    void setData(void* data, int numBytes);

    hkString m_typeName;
    int m_numBytes;
    void* m_data;
};

// The construction record of an object (table at 0x1114a1cc).
class hkObjectPacket : public hkPacket {
public:
    hkObjectPacket(const hkString& name, const hkClass* type);
    virtual ~hkObjectPacket();

    void setClass(const hkClass* type);
    void setOwnerName(const hkString& ownerName) { m_ownerName = ownerName; }
    void swapCinfo(hkArray<char>& cinfo) { m_cinfo.swap(cinfo); }

    // The name of the object that this one belongs to.
    hkString m_ownerName;
    const hkClass* m_class;
    hkArray<char> m_cinfo;
};

#endif // CAMPAIGN_LIB_HAVOK_OBJECT_PACKET_H
