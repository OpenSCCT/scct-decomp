// instances.cpp -- the functions of STLport's node allocator and its spin lock

#include "node_alloc.h"
#include "stlport_string.h"
#include "stlport_memory.h"
#include "stlport_vector.h"

template class _STL::_String_base<char, _STL::allocator<char> >;
template class _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> >;

template struct _STL::_STL_mutex_spin<0>;
template class _STL::_Node_Alloc_Lock<true, 0>;
template class _STL::__node_alloc<true, 0>;

namespace _STL {
    // _OKToMemCpyType<char, char>::_Ret
    template struct _OKToMemCpyType<char, char>;

    // _OKToMemCpy<char, char>
    template _OKToMemCpyType<char, char> _OKToMemCpy( char*, char* );
}

template class _STL::_Vector_base<void*, ExtAlloc::Allocator<void*> >;

namespace _STL {
    // FAKEMATCH: the original is a _M_allocate that has no local of its own for the block. This forced
    // inline helper (invented) gives its callers that shape: the unwind code finds their lock one
    // local nearer than it does with the block pointer beside the lock.
    __forceinline void* __cdecl TakeBlock( _Node_alloc_obj* * List, size_t Size )
    {
        void* Result = *List;

        if ( Result != 0 ) {
            *List = ( (_Node_alloc_obj*)Result )->_M_free_list_link;
        } else {
            Result = __node_alloc<true, 0>::_S_refill( Size );
        }
        return Result;
    }

    // __node_alloc::_M_allocate: takes a block from the list for the size while it holds the lock.
    template <>
    inline void* __cdecl __node_alloc<true, 0>::_M_allocate( size_t Size )
    {
        _Node_alloc_obj* * List = _S_free_list + ( Size - 1 ) / (size_t)_ALIGN;
        _Node_Alloc_Lock<true, 0> Lock;

        return TakeBlock( List, Size );
    }
}

template class _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> >;
