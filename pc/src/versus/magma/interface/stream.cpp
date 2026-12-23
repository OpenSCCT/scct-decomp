// w4_item_0104.cpp -- Versus work item 0104 (RVA 0x151210 - 0x151337)

#include "../../core/core_globals.h"

typedef unsigned int UINT;
typedef unsigned long DWORD;

// ---------------------------------------------------------------------------
// 0x151210, 0x151250, 0x151280: Dinkumware basic_string<char> with custom allocator
// ---------------------------------------------------------------------------

class FCustomHeap {
public:
    virtual void *Alloc(UINT Size) = 0;
    virtual void *Realloc(void *Ptr, UINT Size) = 0;
    virtual void Free(void *Ptr) = 0;
};

// Global allocator pointer (retail 0x10c73bf0; vtable +0x08 is Free).

struct FCustomCharAllocator {
    void deallocate(char *Ptr, UINT) {
        GCustomHeap->Free(Ptr);
    }
};

extern "C" UINT __cdecl strlen(const char *);
#pragma intrinsic(strlen)

extern "C" void * __cdecl memcpy(void *, const void *, UINT);
#pragma intrinsic(memcpy)

class FCustomAnsiString {
public:
    enum { _BUF_SIZE = 16 };

    FCustomCharAllocator _Alval;
    union _Bxty {
        char _Buf[_BUF_SIZE];
        char *_Ptr;
    } _Bx;
    UINT _Mysize;
    UINT _Myres;

    FCustomAnsiString(const char *_Ptr);
    ~FCustomAnsiString();
    FCustomAnsiString &assign(const char *_Ptr, UINT _Count);
    char &operator[](UINT _Off);

    char *_Myptr() {
        return (_BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf);
    }

    void _Eos(UINT _Newsize) {
        _Bx._Buf[_Mysize = _Newsize] = '\0';
    }

    void _Tidy(bool _Built = false, UINT _Newsize = 0) {
        if (_Built && _BUF_SIZE <= _Myres) {
            char *_Ptr = _Bx._Ptr;
            if (0 < _Newsize) {
                memcpy(_Bx._Buf, _Ptr, _Newsize);
            }
            _Alval.deallocate(_Ptr, _Myres + 1);
        }
        _Myres = _BUF_SIZE - 1;
        _Eos(_Newsize);
    }
};

// FCustomAnsiString::FCustomAnsiString (RVA 0x151210)
// Initializes the small-string buffer and assigns a C string.
FCustomAnsiString::FCustomAnsiString(const char *_Ptr)
{
    _Tidy(false);
    assign(_Ptr, strlen(_Ptr));
}

// FCustomAnsiString::~FCustomAnsiString (RVA 0x151250)
// Releases heap storage if allocated and resets to an empty small string.
FCustomAnsiString::~FCustomAnsiString()
{
    _Tidy(true);
}

// FCustomAnsiString::operator[] (RVA 0x151280)
// Returns a reference to the character at _Off in heap or inline storage.
char &FCustomAnsiString::operator[](UINT _Off)
{
    return *(_Myptr() + _Off);
}

// ---------------------------------------------------------------------------
// 0x1512a0: std::basic_ostringstream<char, char_traits<char>, CustomAlloc>
// ---------------------------------------------------------------------------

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

// CustomOstringstream::CustomOstringstream (RVA 0x1512a0)
// Constructs the basic_ostream base and custom basic_stringbuf member with ios_base::out.
CustomOstringstream::CustomOstringstream(int _Mode)
    : BasicOstream(&_Stringbuffer, false)
    , _Stringbuffer(_Mode | 2)
{
}
