// archive_views.h -- hkInArchive and hkOutArchive with the functions that archives.h does not declare
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IO_ARCHIVE_VIEWS_H
#define CAMPAIGN_LIB_HAVOK_IO_ARCHIVE_VIEWS_H

#include "../hk_streams.h"

// VIEW: part of hkInArchive, to be joined with archives.h
class hkInArchive : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    hkInArchive(void* data, int size, hkBool swapsBytes); // 0x6ed470
    virtual ~hkInArchive();

    hkStreamReader* m_reader;
    hkBool m_swapsBytes;
};

// VIEW: part of hkOutArchive, to be joined with archives.h
class hkOutArchive : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    hkOutArchive(hkArray<char>* array, hkBool swapsBytes); // 0x6ee1c0
    virtual ~hkOutArchive();

    void setWriter(hkStreamWriter* writer); // 0x6ede60

    // One value.
    void writeChar(signed char value);            // 0x6edc20
    void writeUnsignedChar(unsigned char value);  // 0x6edc40
    void writeShort(short value);                 // 0x6edf80
    void writeUnsignedShort(unsigned short value); // 0x6edfa0
    void writeUnsigned(unsigned int value);       // 0x6edfe0
    void writeInt64(__int64 value);               // 0x6ee000
    void writeUnsigned64(unsigned __int64 value); // 0x6ee020
    void writeFloat(float value);                 // 0x6ee040
    void writeDouble(double value);               // 0x6ee060

    // Several values.
    void writeChars(const signed char* values, int numValues);             // 0x6ee080
    void writeUnsignedChars(const unsigned char* values, int numValues);   // 0x6ee0a0
    void writeShorts(const short* values, int numValues);                  // 0x6ee0c0
    void writeUnsignedShorts(const unsigned short* values, int numValues); // 0x6ee0e0
    void writeInts(const int* values, int numValues);                      // 0x6ee100
    void writeUnsigneds(const unsigned int* values, int numValues);        // 0x6ee120
    void writeInt64s(const __int64* values, int numValues);                // 0x6ee140
    void writeUnsigned64s(const unsigned __int64* values, int numValues);  // 0x6ee160
    void writeFloats(const float* values, int numValues);                  // 0x6ee180
    void writeDoubles(const double* values, int numValues);                // 0x6ee1a0

    void writeArray(const void* values, int size, int numValues); // 0x6edc70

    hkStreamWriter* m_writer;
    hkBool m_swapsBytes;
};

#endif // CAMPAIGN_LIB_HAVOK_IO_ARCHIVE_VIEWS_H
