// file_reader_opening.cpp -- how a file is opened for reading
//
// All names in this file are invented.
#include <stdio.h>
#include "../hk_streams.h"

// A reader that remembers one place. Retail sets the place before it names the table of the reader, which speaks for a
// base class of its own.
class hkMarkingReader : public hkStreamReader {
public:
    hkMarkingReader() : m_mark(-1) {}

    int m_mark;
};

// VIEW: part of hkFileReader, to be joined with files.h
class hkFileReader : public hkMarkingReader {
public:
    hkFileReader(const char* fileName);
    virtual ~hkFileReader();
    virtual hkBool isGood();
    virtual int read(void* buffer, int numBytes);
    virtual hkBool canMark();
    virtual int setMark(int numBytes);
    virtual int returnToMark();
    virtual hkBool canSeek();
    virtual int seek(int offset, int origin);
    virtual int tell();

    FILE* m_file;
    hkBool m_isGood;
};

// Opens a file. The reader is good when that works.
hkFileReader::hkFileReader(const char* fileName)
    : m_isGood(true)
{
    m_file = fopen(fileName, "rb");
    m_isGood = m_file != 0;
}
