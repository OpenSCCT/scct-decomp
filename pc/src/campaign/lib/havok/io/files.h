// files.h -- readers and writers of files, and the console
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IO_FILES_H
#define CAMPAIGN_LIB_HAVOK_IO_FILES_H

#include <stdio.h>
#include "../hk_error.h"

// Reads from a file (table at 0x11149898).
class hkFileReader : public hkStreamReader {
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

    int m_mark;
    FILE* m_file;
    hkBool m_isGood;
};

// Writes to a file (table at 0x111498c4).
class hkFileWriter : public hkStreamWriter {
public:
    hkFileWriter(const char* fileName);
    virtual ~hkFileWriter();
    virtual hkBool isGood();
    virtual int write(const void* data, int numBytes);
    virtual void flush();
    virtual hkBool canSeek();
    virtual int seek(int offset, int origin);
    virtual int tell();

    void close();

    FILE* m_file;
    hkBool m_ownsFile;
};

// Opens files through the C library (table at 0x11149868).
class hkStdFileSystem : public hkFileSystem {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    virtual hkStreamWriter* openConsole(int console);
    virtual hkStreamReader* openReader(const char* fileName);
    virtual hkStreamWriter* openWriter(const char* fileName);
};

// Writes messages and errors to the console (table at 0x1114985c).
class hkConsoleErrorHandler : public hkErrorHandler {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    hkConsoleErrorHandler();
    virtual hkOutStream* getStream();
    virtual hkOutStream* getErrorStream();

    hkOutStream m_output;
    hkOutStream m_errors;
};

#endif // CAMPAIGN_LIB_HAVOK_IO_FILES_H
