// versus_magma_stream_users.cpp -- an ordinary caller of the Magma string stream, linked as context
//
// Compiled without /GL. Retail has such callers too (the Magma library), and one is enough to hold
// a function to the ordinary member convention when everything else is generated at link time.

// Invented name for the allocator of the Magma containers.
template <class T>
class MagmaAllocator {
};

namespace std {

template <class _Elem>
struct char_traits;

template <class _Elem, class _Traits>
class __declspec(dllimport) basic_ios {
public:
    virtual ~basic_ios();

private:
    char unk_04[0x30];
};

template <class _Elem, class _Traits>
class __declspec(dllimport) basic_ostream : virtual public basic_ios<_Elem, _Traits> {
public:
    virtual ~basic_ostream();
};

template <class _Elem, class _Traits, class _Ax>
class basic_string {
public:
    basic_string(const basic_string &_Right);
    ~basic_string();
    basic_string &assign(const _Elem *_Ptr, unsigned int _Count);

private:
    char unk_00[0x1c];
};

template <class _Elem, class _Traits, class _Alloc>
class basic_ostringstream : public basic_ostream<_Elem, _Traits> {
public:
    typedef basic_string<_Elem, _Traits, _Alloc> _Mystr;

    explicit basic_ostringstream(int _Mode);
    virtual ~basic_ostringstream();
    _Mystr str() const;

private:
    char unk_04[0x48];
};

template <class _Elem, class _Traits, class _Alloc>
basic_ostream<_Elem, _Traits> &__cdecl operator<<(basic_ostream<_Elem, _Traits> &_Ostr,
                                                  const basic_string<_Elem, _Traits, _Alloc> &_Str);

} // namespace std

typedef std::basic_string<char, std::char_traits<char>, MagmaAllocator<char> > MagmaString;
typedef std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >
    MagmaStringStream;

void UseStream(MagmaString &Text)
{
    MagmaStringStream Stream(2);
    Stream << Text;
    Text.assign("", 1);
    Stream.str();
}
