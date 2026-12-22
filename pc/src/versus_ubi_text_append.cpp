// versus_ubi_text_append.cpp -- the append of the ubi.com library's text
#include "versus_ubi_string.h"

namespace _STL {
    // guess: named for what they do. The program keeps both out of line.
    void __cdecl ThrowLengthError( const char* Text );
    char* __stdcall copy_range( const char* First, const char* Last, char* Result );

    inline char* uninitialized_copy( char* First, char* Last, char* Result )
    {
        return copy_range( First, Last, Result );
    }

    // FAKEMATCH: the original is __stl_throw_length_error kept out of line at 0x23b240. The shared
    // header has it inline, so this specialization calls the function that is there.
    template <>
    inline void _String_base<char, ExtAlloc::Allocator<char> >::_M_throw_length_error() const
    {
        ThrowLengthError( "basic_string" );
    }
}

// basic_string::_M_append, with the storage moved when the added range does not fit.
template class _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> >;
