// hk_streams.h -- the byte readers and writers and the formatted streams of the Havok library
//
// All names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_STREAMS_H
#define CAMPAIGN_LIB_HAVOK_HK_STREAMS_H

#include "havok_base.h"
#include "hk_array.h"
#include "singleton_registry.h"
#include "text_string.h"

// Where a seek counts from.
enum hkSeekOrigin { HK_SEEK_START, HK_SEEK_CURRENT, HK_SEEK_END };

// What the functions that can fail give.
enum { HK_STREAM_OK = 0, HK_STREAM_FAILED = 1 };

// A source of bytes.
class hkStreamReader : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    virtual hkBool isGood() = 0;
    virtual int read(void* buffer, int numBytes) = 0;
    virtual int skip(int numBytes);             // 0x4fc4d0
    virtual hkBool canMark();                   // 0x4fc5a0
    virtual int setMark(int numBytes);          // 0x4fc550
    virtual int returnToMark();                 // 0x4fc560
    virtual hkBool canSeek();                   // 0x4fc570
    virtual int seek(int offset, int origin);   // 0x4fc580
    virtual int tell();                         // 0x4fc590

    // The next byte, or -1 behind the last one.
    int readByte(); // 0x4fc530
};

// Something bytes can be written to.
class hkStreamWriter : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    virtual hkBool isGood() = 0;
    virtual int write(const void* data, int numBytes) = 0;
    virtual void flush() {}
    virtual hkBool canSeek();                 // 0x4fc4c0
    virtual int seek(int offset, int origin); // 0x4fc4a0
    virtual int tell();                       // 0x4fc4b0
};

// Reads from a block of memory (table at 0x1114a0d0).
class hkMemoryReader : public hkStreamReader {
public:
    // Whether the reader works on a copy, takes the block over or only looks at it.
    enum Ownership { COPY, TAKE, BORROW };

    hkMemoryReader(void* data, int size, Ownership ownership);
    virtual ~hkMemoryReader();
    virtual hkBool isGood();
    virtual int read(void* buffer, int numBytes);
    virtual int skip(int numBytes);
    virtual hkBool canMark();
    virtual int setMark(int numBytes);
    virtual int returnToMark();
    virtual hkBool canSeek();
    virtual int seek(int offset, int origin);
    virtual int tell();

    char* m_data;
    // One more than the size once something was read beyond the end.
    int m_position;
    int m_size;
    int m_mark;
    Ownership m_ownership;
};

// Reads in larger pieces from another reader (table at 0x11149b38).
class hkBufferedReader : public hkStreamReader {
public:
    hkBufferedReader(hkStreamReader* reader, int size);
    virtual ~hkBufferedReader();
    virtual hkBool isGood();
    virtual int read(void* buffer, int numBytes); // 0x5021f0
    virtual int skip(int numBytes);
    virtual hkBool canMark();
    virtual int setMark(int numBytes);
    virtual int returnToMark();
    virtual hkBool canSeek();
    virtual int seek(int offset, int origin);
    virtual int tell();

    // Gets the next bytes and keeps those behind the mark.
    int fill();

    hkStreamReader* m_reader;
    char* m_buffer;
    int m_position;
    int m_end;
    int m_size;
    int m_mark;
    int m_markLimit;
};

// Writes to an array and keeps a 0 behind the text (table at 0x11149b18).
class hkArrayWriter : public hkStreamWriter {
public:
    enum Ownership { TAKE, BORROW };

    hkArrayWriter(hkArray<char>* array, Ownership ownership);
    virtual ~hkArrayWriter();
    virtual hkBool isGood();
    virtual int write(const void* data, int numBytes); // 0x501ef0
    virtual hkBool canSeek();
    virtual int seek(int offset, int origin);
    virtual int tell();
    virtual void clear();

    void terminate();

    hkArray<char>* m_array;
    int m_position;
    Ownership m_ownership;
};

// Writes in larger pieces to another writer, or only fills its buffer (table at 0x11149b60).
class hkBufferedWriter : public hkStreamWriter {
public:
    hkBufferedWriter(char* buffer, int size, hkBool isText); // 0x502740
    hkBufferedWriter(hkStreamWriter* writer, int size);
    virtual ~hkBufferedWriter();
    virtual hkBool isGood();
    virtual int write(const void* data, int numBytes);
    virtual void flush();

    // Returns how many bytes the other writer took.
    int flushBuffer();

    hkStreamWriter* m_writer;
    char* m_buffer;
    int m_position;
    int m_size;
    hkBool m_ownsBuffer;
};

// Opens files and the console (table at 0x11149868).
class hkFileSystem : public hkSingleton<hkFileSystem> {
public:
    enum Console { OUTPUT = 1, ERRORS = 2 };

    virtual hkStreamWriter* openConsole(int console) = 0;
    virtual hkStreamReader* openReader(const char* fileName) = 0;
    virtual hkStreamWriter* openWriter(const char* fileName) = 0;
};

// Its instance is at 0x1131b438.

// Reads values from a source of bytes: numbers and words from text, or bytes as they are.
class hkInStream : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    hkInStream(hkStreamReader* reader);  // 0x500f70
    hkInStream(const char* fileName);    // 0x500f90
    hkInStream(void* data, int size);    // 0x500fc0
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

// Writes values as text (table at 0x11149b14).
class hkOutStream : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_STREAM)

    hkOutStream(hkStreamWriter* writer);
    hkOutStream(const char* fileName);
    hkOutStream(char* buffer, int size, hkBool isText);
    hkOutStream(hkArray<char>* array);
    virtual ~hkOutStream();

    hkOutStream& operator<<(const void* value);
    hkOutStream& operator<<(hkBool value);
    hkOutStream& operator<<(char value);
    hkOutStream& operator<<(const char* value);
    hkOutStream& operator<<(short value);
    hkOutStream& operator<<(unsigned short value);
    hkOutStream& operator<<(int value);
    hkOutStream& operator<<(unsigned int value);
    hkOutStream& operator<<(float value);
    hkOutStream& operator<<(__int64 value);
    hkOutStream& operator<<(unsigned __int64 value);
    hkOutStream& operator<<(const hkString& value);
    void __cdecl printf(const char* format, ...); // 0x501b60
    void flush();
    int write(const void* data, int numBytes);
    void setWriter(hkStreamWriter* writer);

    hkStreamWriter* m_writer;
};

// Ends a line.
hkOutStream& hkEndLine(hkOutStream& stream); // 0x501c10

// Hands on what the writer holds back.
hkOutStream& hkFlush(hkOutStream& stream); // 0x501c40

#endif // CAMPAIGN_LIB_HAVOK_HK_STREAMS_H
