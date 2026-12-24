// hk_streams.h -- the byte readers and the formatted input stream of the Havok library
//
// All names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_STREAMS_H
#define CAMPAIGN_LIB_HAVOK_HK_STREAMS_H

#include "havok_base.h"
#include "text_string.h"

// A source of bytes.
class hkStreamReader : public hkCountedObject {
public:
    virtual hkBool isGood() = 0;
    virtual int read(void* buffer, int numBytes) = 0;
    virtual int skip(int numBytes);             // 0x4fc4d0
    virtual hkBool canMark();                   // 0x4fc5a0
    virtual int setMark(int numBytes);          // 0x4fc550
    virtual int returnToMark();                 // 0x4fc560
    virtual hkBool canSeek();                   // 0x4fc570
    virtual int seek(int offset, int origin);   // 0x4fc580
    virtual int tell();                         // 0x4fc590
};

// Reads values from a source of bytes: numbers and words from text, or bytes as they are.
class hkInStream : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    hkInStream(hkStreamReader* reader);  // 0x500f70
    hkInStream(const char* fileName);    // 0x500f90
    virtual ~hkInStream();               // 0x501000

    hkBool isGood();                     // 0x5009f0
    hkInStream& operator>>(hkBool& value);           // 0x500c10
    hkInStream& operator>>(char& value);             // 0x500d00
    hkInStream& operator>>(short& value);            // 0x500d20
    hkInStream& operator>>(unsigned short& value);   // 0x500d40
    hkInStream& operator>>(int& value);              // 0x500d60
    hkInStream& operator>>(unsigned int& value);     // 0x500d80
    hkInStream& operator>>(float& value);            // 0x500da0
    hkInStream& operator>>(double& value);           // 0x500dc0
    hkInStream& operator>>(__int64& value);          // 0x500de0
    hkInStream& operator>>(unsigned __int64& value); // 0x500e00
    int getLine(char* text, int size, char end);     // 0x500e20
    int read(void* buffer, int numBytes);            // 0x500f10
    hkInStream& operator>>(hkString& value);         // 0x501150

    hkStreamReader* m_reader;
};

#endif // CAMPAIGN_LIB_HAVOK_HK_STREAMS_H
