// versus_stlport_node_alloc.h -- the STLport allocator that keeps small blocks on free lists

#ifndef VERSUS_STLPORT_NODE_ALLOC_H
#define VERSUS_STLPORT_NODE_ALLOC_H

#include "versus_stlport_lock.h"

void* __cdecl operator new( size_t Size );
void __cdecl operator delete( void* Memory );

inline void* __cdecl operator new( size_t, void* Where )
{
    return Where;
}

namespace _STL {
    // __new_alloc: large blocks come straight from the heap.
    class __new_alloc {
    public:
        static void* __cdecl allocate( size_t Size )
        {
            return ::operator new( Size );
        }

        static void __cdecl deallocate( void* Memory, size_t )
        {
            ::operator delete( Memory );
        }
    };

    struct _Node_alloc_obj {
        _Node_alloc_obj* _M_free_list_link;
    };

    // _Node_Alloc_Lock: holds the allocator's lock for as long as it lives.
    template <bool Threads, int Instance>
    class _Node_Alloc_Lock {
    public:
        _Node_Alloc_Lock()
        {
            if ( Threads ) {
                _S_lock._M_acquire_lock();
            }
        }

        ~_Node_Alloc_Lock()
        {
            if ( Threads ) {
                _S_lock._M_release_lock();
            }
        }

        static _STL_mutex_base _S_lock;
    };

    // __node_alloc: blocks of up to 128 bytes, in 16 lists by size; larger ones go to the heap.
    template <bool Threads, int Instance>
    class __node_alloc {
    public:
        enum { _ALIGN = 8, _MAX_BYTES = 128, _NFREELISTS = 16 };

        static size_t __cdecl _S_round_up( size_t Size )
        {
            return ( Size + (size_t)_ALIGN - 1 ) & ~( (size_t)_ALIGN - 1 );
        }

        static void* __cdecl _S_refill( size_t Size );
        static char* __cdecl _S_chunk_alloc( size_t Size, int& Count );
        static void* __cdecl _M_allocate( size_t Size );
        static void __cdecl _M_deallocate( void* Memory, size_t Size );

        static void* __cdecl allocate( size_t Size )
        {
            return Size > (size_t)_MAX_BYTES ? __new_alloc::allocate( Size ) : _M_allocate( Size );
        }

        static void __cdecl deallocate( void* Memory, size_t Size )
        {
            if ( Size > (size_t)_MAX_BYTES ) {
                __new_alloc::deallocate( Memory, Size );
            } else {
                _M_deallocate( Memory, Size );
            }
        }

        static _Node_alloc_obj* volatile _S_free_list[_NFREELISTS];
        static size_t _S_heap_size;
        static char* _S_end_free;
        static char* _S_start_free;
    };

    // __node_alloc::_M_allocate: takes the first block off the list for the size.
    template <bool Threads, int Instance>
    inline void* __cdecl __node_alloc<Threads, Instance>::_M_allocate( size_t Size )
    {
        void* Result;
        _Node_alloc_obj* volatile* List = _S_free_list + ( Size - 1 ) / (size_t)_ALIGN;
        _Node_Alloc_Lock<Threads, Instance> Lock;

        if ( ( Result = *List ) != 0 ) {
            *List = ( (_Node_alloc_obj*)Result )->_M_free_list_link;
        } else {
            Result = _S_refill( Size );
        }
        return Result;
    }

    // __node_alloc::_M_deallocate: puts a block at the head of the list for its size.
    template <bool Threads, int Instance>
    inline void __cdecl __node_alloc<Threads, Instance>::_M_deallocate( void* Memory, size_t Size )
    {
        _Node_alloc_obj* volatile* List = _S_free_list + ( Size - 1 ) / (size_t)_ALIGN;
        _Node_Alloc_Lock<Threads, Instance> Lock;

        ( (_Node_alloc_obj*)Memory )->_M_free_list_link = *List;
        *List = (_Node_alloc_obj*)Memory;
    }

    // __node_alloc::_S_chunk_alloc: carves Count blocks out of the reserve, which it refills
    // from the heap; it may come back with fewer blocks than were asked for.
    template <bool Threads, int Instance>
    inline char* __cdecl __node_alloc<Threads, Instance>::_S_chunk_alloc( size_t Size, int& Count )
    {
        char* Result;
        size_t TotalBytes = Size * Count;
        size_t BytesLeft = _S_end_free - _S_start_free;

        if ( BytesLeft >= TotalBytes ) {
            Result = _S_start_free;
            _S_start_free += TotalBytes;
            return Result;
        } else if ( BytesLeft >= Size ) {
            Count = (int)( BytesLeft / Size );
            TotalBytes = Size * Count;
            Result = _S_start_free;
            _S_start_free += TotalBytes;
            return Result;
        } else {
            size_t BytesToGet = 2 * TotalBytes + _S_round_up( _S_heap_size >> 4 );

            if ( BytesLeft > 0 ) {
                _Node_alloc_obj* volatile* List =
                    _S_free_list + ( BytesLeft - 1 ) / (size_t)_ALIGN;

                ( (_Node_alloc_obj*)_S_start_free )->_M_free_list_link = *List;
                *List = (_Node_alloc_obj*)_S_start_free;
            }
            _S_start_free = (char*)__new_alloc::allocate( BytesToGet );
            if ( 0 == _S_start_free ) {
                size_t i;
                _Node_alloc_obj* volatile* List;
                _Node_alloc_obj* Block;

                for ( i = Size; i <= (size_t)_MAX_BYTES; i += (size_t)_ALIGN ) {
                    List = _S_free_list + ( i - 1 ) / (size_t)_ALIGN;
                    Block = *List;
                    if ( 0 != Block ) {
                        *List = Block->_M_free_list_link;
                        _S_start_free = (char*)Block;
                        _S_end_free = _S_start_free + i;
                        return _S_chunk_alloc( Size, Count );
                    }
                }
                _S_end_free = 0;
                _S_start_free = (char*)__new_alloc::allocate( BytesToGet );
            }
            _S_heap_size += BytesToGet;
            _S_end_free = _S_start_free + BytesToGet;
            return _S_chunk_alloc( Size, Count );
        }
    }

    // __node_alloc::_S_refill: returns one new block and puts up to 19 more on the list.
    template <bool Threads, int Instance>
    inline void* __cdecl __node_alloc<Threads, Instance>::_S_refill( size_t Size )
    {
        int Count = 20;
        Size = _S_round_up( Size );
        char* Chunk = _S_chunk_alloc( Size, Count );
        _Node_alloc_obj* volatile* List;
        _Node_alloc_obj* Result;
        _Node_alloc_obj* Current;
        _Node_alloc_obj* Next;
        int i;

        if ( 1 == Count ) {
            return Chunk;
        }
        List = _S_free_list + ( Size - 1 ) / (size_t)_ALIGN;
        Result = (_Node_alloc_obj*)Chunk;
        *List = Next = (_Node_alloc_obj*)( Chunk + Size );
        for ( i = 1;; i++ ) {
            Current = Next;
            Next = (_Node_alloc_obj*)( (char*)Next + Size );
            if ( Count - 1 == i ) {
                Current->_M_free_list_link = 0;
                break;
            } else {
                Current->_M_free_list_link = Next;
            }
        }
        return Result;
    }
}

#endif
