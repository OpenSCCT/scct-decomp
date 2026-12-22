// versus_stlport_copy_traits.cpp -- STLport's answers to whether characters can be copied as memory
//
// The strings of the ubi.com library ask before they copy. versus_stlport_string.h has the same
// templates, but there _OKToMemCpyType is a plain structure, which the compiler returns in a
// register. Retail returns it through a pointer.

namespace _STL {
    struct __true_type {
    };

    // guess: a base makes the type one that is returned through a pointer. A destructor or a
    // private member would do the same; the code does not show which it is. The name is ours.
    struct _CopyAnswer {
    };

    // _OKToMemCpyType: whether memmove can copy one type to another; here it always can.
    template <class T1, class T2>
    struct _OKToMemCpyType : public _CopyAnswer {
        static __true_type __cdecl _Ret()
        {
            return __true_type();
        }
    };

    template <class T1, class T2>
    inline _OKToMemCpyType<T1, T2> _OKToMemCpy( T1*, T2* )
    {
        return _OKToMemCpyType<T1, T2>();
    }

    // _OKToMemCpyType<char, char>::_Ret
    template struct _OKToMemCpyType<char, char>;

    // _OKToMemCpy<char, char>
    template _OKToMemCpyType<char, char> _OKToMemCpy( char*, char* );
}
