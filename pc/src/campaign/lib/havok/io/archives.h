// archives.h -- hkInArchive and hkOutArchive, which read and write plain values as bytes
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IO_ARCHIVES_H
#define CAMPAIGN_LIB_HAVOK_IO_ARCHIVES_H

#include "../hk_streams.h"

// The table is at 0x1116fc7c.
class hkInArchive : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    hkInArchive(hkStreamReader* reader, hkBool swapsBytes);
    hkInArchive(const char* fileName, hkBool swapsBytes);
    virtual ~hkInArchive();

    // Reads values of 1, 2, 4 or 8 bytes and turns their bytes around when the file needs it.
    void readArray(void* values, int size, int numValues);
    int readRaw(void* data, int numBytes);
    int readInt()
    {
        int value;
        readArray(&value, sizeof(value), 1);
        return value;
    }
    unsigned int readUnsigned()
    {
        unsigned int value;
        readArray(&value, sizeof(value), 1);
        return value;
    }
    hkBool isGood() const; // 0x6ed5f0
    void setReader(hkStreamReader* reader);
    void setSwapsBytes(hkBool swapsBytes) { m_swapsBytes = swapsBytes; }

    hkStreamReader* m_reader;
    hkBool m_swapsBytes;
};

// The table is at 0x1116fc80.
class hkOutArchive : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    hkOutArchive(hkStreamWriter* writer, hkBool swapsBytes);
    hkOutArchive(const char* fileName, hkBool swapsBytes);
    hkOutArchive(char* buffer, int size, hkBool swapsBytes);
    virtual ~hkOutArchive(); // 0x6edbf0

    void writeArray(const void* values, int size, int numValues);
    int writeRaw(const void* data, int numBytes);
    void writeInt(int value); // 0x6edfc0
    hkBool isGood() const;    // 0x6ede30
    void setSwapsBytes(hkBool swapsBytes); // 0x6ede10

    hkStreamWriter* m_writer;
    hkBool m_swapsBytes;
};

#endif // CAMPAIGN_LIB_HAVOK_IO_ARCHIVES_H
