// versus_ubi_text_append_guarded.cpp -- the append of the ubi.com library's text, both ways guarded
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

    // basic_string::_M_append: adds a range, with more storage when it does not fit. The end mark is
    // written under a guard in both cases. Nothing in the second one can throw, so only the two
    // empty states it leaves in the exception table show it.
    template <>
    clDataText& clDataText::_M_append(
        const char* First, const char* Last, const forward_iterator_tag& )
    {
        if ( First != Last ) {
            const size_t OldSize = size();
            ptrdiff_t Count = Last - First;

            if ( (size_t)Count > max_size() || OldSize > max_size() - (size_t)Count ) {
                _M_throw_length_error();
            }
            if ( OldSize + (size_t)Count > capacity() ) {
                const size_t Length = OldSize + max( OldSize, (size_t)Count ) + 1;
                char* NewStart = _M_end_of_storage.allocate( Length );
                char* NewFinish = NewStart;

                try {
                    NewFinish = uninitialized_copy( _M_start, _M_finish, NewStart );
                    NewFinish = uninitialized_copy( First, Last, NewFinish );
                    _M_construct_null( NewFinish );
                } catch ( ... ) {
                    destroy_range( NewStart, NewFinish );
                    _M_end_of_storage.deallocate( NewStart, Length );
                    throw;
                }
                destroy_range( _M_start, _M_finish + 1 );
                _M_deallocate_block();
                _M_start = NewStart;
                _M_finish = NewFinish;
                _M_end_of_storage.Data = NewStart + Length;
            } else {
                const char* Next = First;

                ++Next;
                uninitialized_copy( Next, Last, _M_finish + 1 );
                try {
                    _M_construct_null( _M_finish + Count );
                } catch ( ... ) {
                    destroy_range( _M_finish + 1, _M_finish + Count );
                    throw;
                }
                char_traits<char>::assign( *_M_finish, *First );
                _M_finish += Count;
            }
        }
        return *this;
    }
}
