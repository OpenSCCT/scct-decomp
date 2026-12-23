// versus_stlport_copy_traits.cpp -- STLport's answers to whether characters can be copied as memory

#include "versus_stlport_memory.h"

namespace _STL {
    // _OKToMemCpyType<char, char>::_Ret
    template struct _OKToMemCpyType<char, char>;

    // _OKToMemCpy<char, char>
    template _OKToMemCpyType<char, char> _OKToMemCpy( char*, char* );
}
