// stream.cpp -- the text stream of the Magma interface
#include "../../core/core_globals.h"
#include "../../core/archive.h"
#include "system.h"

typedef unsigned int UINT;

class FCustomHeap {
public:
    virtual void *Alloc(UINT Size) = 0;
    virtual void *Realloc(void *Ptr, UINT Size) = 0;
    virtual void Free(void *Ptr) = 0;
};

// std::basic_ostringstream<char, char_traits<char>, CustomAlloc>

class __declspec(dllimport) BasicStreambuf {
public:
    virtual ~BasicStreambuf();
};

class __declspec(dllimport) BasicIos {
protected:
    BasicIos();
public:
    virtual ~BasicIos();
};

class __declspec(dllimport) BasicOstream : virtual public BasicIos {
public:
    BasicOstream(BasicStreambuf *_Strbuf, bool _Isstd = false);
    virtual ~BasicOstream();
};

class CustomStringbuf : public BasicStreambuf {
public:
    DWORD unk_04[17];
    CustomStringbuf(int _Mode);
    virtual ~CustomStringbuf();
};

class CustomOstringstream : public BasicOstream {
public:
    CustomStringbuf _Stringbuffer;
    CustomOstringstream(int _Mode = 2);
    virtual ~CustomOstringstream();
};

// FMagmaStream::~FMagmaStream
FMagmaStream::~FMagmaStream()
{
    delete Archive;
    Archive = 0;
}

// CustomOstringstream::CustomOstringstream
// Constructs the basic_ostream base and custom basic_stringbuf member with ios_base::out.
CustomOstringstream::CustomOstringstream(int _Mode)
    : BasicOstream(&_Stringbuffer, false)
    , _Stringbuffer(_Mode | 2)
{
}
