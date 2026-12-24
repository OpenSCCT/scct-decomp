// streams.h -- the files a package is read from
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_STREAMS_H
#define CAMPAIGN_MAGMA_STREAMS_H

#include "allocator.h"

namespace magma {

// How the program opens a file. The manager makes one for each file. Vtable at VA 0x1113b988.
class FileAccess {
public:
    FileAccess() {}
    virtual ~FileAccess() {}
    virtual bool Open(const char *path) = 0;
    virtual void Close() = 0;
    virtual void Read(void *buffer, int size) = 0;
    virtual int GetSize() = 0;
};

// Vtable at VA 0x1113b978.
class Source {
public:
    DECLARE_MAGMA_ALLOCATION

    Source() {}
    virtual ~Source() {}
    virtual bool IsOpen() = 0;
    virtual bool Open() = 0;
    virtual void Close() = 0;
};

// Vtable at VA 0x1113b99c.
class File : public Source {
public:
    File(const String &inPath, FileAccess *inAccess);
    virtual ~File();
    virtual bool IsOpen();
    virtual bool Open();
    virtual void Close();
    virtual void Read(void *buffer, int size);

    String path;
    FileAccess *access;
    bool open;
};

// Reads values of each type from a file. Vtable at VA 0x1113bafc.
class InputStream {
public:
    DECLARE_MAGMA_ALLOCATION

    InputStream();
    virtual ~InputStream();
    virtual InputStream &operator>>(int &value) = 0;
    virtual InputStream &operator>>(unsigned int &value) = 0;
    virtual InputStream &operator>>(short &value) = 0;
    virtual InputStream &operator>>(unsigned short &value) = 0;
    virtual InputStream &operator>>(unsigned char &value) = 0;
    virtual InputStream &operator>>(char &value) = 0;
    virtual InputStream &operator>>(float &value) = 0;
    virtual InputStream &operator>>(bool &value) = 0;
    virtual void Read(char *buffer, unsigned int count) = 0;
    virtual void Read(wchar_t *buffer, unsigned int count) = 0;

    File *GetFile() const { return file; }
    void SetFile(File *inFile) { file = inFile; }

    File *file;
};

// Takes the bytes of a value as they are in the file. Vtable at VA 0x1113ac74.
class BinaryInputStream : public InputStream {
public:
    BinaryInputStream();
    virtual ~BinaryInputStream();
    virtual InputStream &operator>>(int &value);
    virtual InputStream &operator>>(unsigned int &value);
    virtual InputStream &operator>>(short &value);
    virtual InputStream &operator>>(unsigned short &value);
    virtual InputStream &operator>>(unsigned char &value);
    virtual InputStream &operator>>(char &value);
    virtual InputStream &operator>>(float &value);
    virtual InputStream &operator>>(bool &value);
    virtual void Read(char *buffer, unsigned int count);
    virtual void Read(wchar_t *buffer, unsigned int count);
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_STREAMS_H
