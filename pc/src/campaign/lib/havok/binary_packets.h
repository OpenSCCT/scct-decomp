// binary_packets.h -- hkPacketReader and hkPacketWriter with their binary forms
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_BINARY_PACKETS_H
#define CAMPAIGN_LIB_HAVOK_BINARY_PACKETS_H

#include "io/archives.h"
#include "object_names.h"
#include "object_packet.h"

// Texts by their numbers.
class hkTextTable : public hkArray<const char*> {
public:
    HK_SIZED_ALLOCATION(hkTextTable, HK_USE_ARCHIVE)

    // Returns -1 for an unknown text.
    int find(const char* text) const;
    __forceinline int findInline(const char* text) const
    {
        for (int i = 0; i < getSize(); ++i) {
            if (hkString::compare(text, (*this)[i]) == 0) {
                return i;
            }
        }
        return -1;
    }
    int add(const char* text);
    void set(int index, const char* text); // 0x504840
};

// The table is at 0x1114a1d0.
class hkPacketReader : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_ARCHIVE)

    explicit hkPacketReader(hkTextPool* texts);
    virtual ~hkPacketReader(); // 0x5066c0
    // Returns 0 behind the last packet or after an error.
    virtual hkPacket* read(const hkClassNames* classes) = 0;

    hkTextPool* m_texts;
};

// The table is at 0x1114a12c.
class hkBinaryPacketReader : public hkPacketReader {
public:
    hkBinaryPacketReader(hkStreamReader* reader, hkTextPool* texts);
    virtual ~hkBinaryPacketReader();
    virtual hkPacket* read(const hkClassNames* classes);

    hkTextTable* m_table;
    hkStreamReader* m_reader;
};

// The table is at 0x1114a16c. The numbers returned are 0 for success.
class hkPacketWriter : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_ARCHIVE)

    virtual int writeObject(const hkClass* type, const void* cinfo, const char* name, const char* ownerName) = 0;
    virtual int writeData(const void* data, int numBytes, const char* name, const char* typeName) = 0;
    virtual int write(const hkDataPacket* packet);
    virtual int write(const hkObjectPacket* packet);
    virtual hkTextPool* getTexts() const = 0;
};

// The table is at 0x1114a184.
class hkBinaryPacketWriter : public hkPacketWriter {
public:
    hkBinaryPacketWriter(hkStreamWriter* writer, hkTextPool* texts); // 0x505f10
    virtual ~hkBinaryPacketWriter();                                 // 0x505fa0
    virtual int writeObject(const hkClass* type, const void* cinfo, const char* name, const char* ownerName);
    virtual int writeData(const void* data, int numBytes, const char* name, const char* typeName);
    virtual hkTextPool* getTexts() const;

    hkTextTable* m_table;
    hkStreamWriter* m_writer;
    hkTextPool* m_texts;
};

// The numbers in front of and behind the parts of a file.
enum hkPacketMark {
    HK_TEXT_START = 0xf00d5a33,
    HK_TEXT_END = 0xdead5a33,
    HK_OBJECT_START = 0xf00d0bec,
    HK_OBJECT_END = 0xdead0bec,
    HK_DATA_START = 0xf00dc0c3,
    HK_DATA_END = 0xdeadc0c3
};

#endif // CAMPAIGN_LIB_HAVOK_BINARY_PACKETS_H
