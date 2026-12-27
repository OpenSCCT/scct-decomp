// stlport_vector.h -- STLport's vector
//
// Written after STLport 4.5, see lib/stlport/stlport_memory.h.

#ifndef CAMPAIGN_LIB_STLPORT_STLPORT_VECTOR_H
#define CAMPAIGN_LIB_STLPORT_STLPORT_VECTOR_H

#include "stlport_memory.h"

namespace _STL {
    // _Vector_base: the storage of a vector: first, end and end of storage.
    template <class T, class A>
    class _Vector_base {
    public:
        _Vector_base( const A& Allocator )
            : _M_start( 0 )
            , _M_finish( 0 )
            , _M_end_of_storage( Allocator, (T*)0 )
        {
        }

        _Vector_base( size_t Count, const A& Allocator )
            : _M_start( 0 )
            , _M_finish( 0 )
            , _M_end_of_storage( Allocator, (T*)0 )
        {
            _M_start = _M_end_of_storage.allocate( Count );
            _M_finish = _M_start;
            _M_end_of_storage._M_data = _M_start + Count;
        }

        ~_Vector_base()
        {
            if ( _M_start != 0 ) {
                _M_end_of_storage.deallocate( _M_start, _M_end_of_storage._M_data - _M_start );
            }
        }

        T* _M_start;
        T* _M_finish;
        _STLP_alloc_proxy<T*, T, A> _M_end_of_storage;
    };

    template <class T, class A>
    class vector : public _Vector_base<T, A> {
    public:
        typedef T* iterator;
        typedef const T* const_iterator;

        explicit vector( const A& Allocator = A() )
            : _Vector_base<T, A>( Allocator )
        {
        }

        vector( size_t Count, const T& Value, const A& Allocator = A() )
            : _Vector_base<T, A>( Count, Allocator )
        {
            _M_finish = uninitialized_fill_n( _M_start, Count, Value );
        }

        vector( const vector<T, A>& Other )
            : _Vector_base<T, A>( Other.size(), Other.get_allocator() )
        {
            typedef typename __type_traits<T>::is_POD_type _Trivial_copy;

            _M_finish = __uninitialized_copy(
                Other._M_start, Other._M_finish, _M_start, _Trivial_copy() );
        }

        // The body is in lib/stlport/vector_members.h.
        ~vector();

        vector<T, A>& operator=( const vector<T, A>& Other );

        A get_allocator() const
        {
            return (const A&)_M_end_of_storage;
        }

        iterator begin()
        {
            return _M_start;
        }

        const_iterator begin() const
        {
            return _M_start;
        }

        iterator end()
        {
            return _M_finish;
        }

        const_iterator end() const
        {
            return _M_finish;
        }

        size_t size() const
        {
            return size_t( _M_finish - _M_start );
        }

        size_t capacity() const
        {
            return size_t( _M_end_of_storage._M_data - _M_start );
        }

        T& operator[]( size_t Index )
        {
            return *( begin() + Index );
        }

        const T& operator[]( size_t Index ) const
        {
            return *( begin() + Index );
        }

        void reserve( size_t Count );

        void swap( vector<T, A>& Other )
        {
            _STL::swap( _M_start, Other._M_start );
            _STL::swap( _M_finish, Other._M_finish );
            _STL::swap( _M_end_of_storage, Other._M_end_of_storage );
        }

        void push_back( const T& Value )
        {
            if ( _M_finish != _M_end_of_storage._M_data ) {
                _Construct( _M_finish, Value );
                ++_M_finish;
            } else {
                typedef typename __type_traits<T>::is_POD_type _Trivial_copy;

                _M_insert_overflow( _M_finish, Value, _Trivial_copy(), 1UL, true );
            }
        }

        // assign: one value after another.
        template <class I>
        void _M_assign( I First, I Last, const input_iterator_tag& )
        {
            clear();
            for ( ; First != Last; ++First ) {
                push_back( *First );
            }
        }

        template <class I>
        void assign( I First, I Last )
        {
            _M_assign( First, Last, input_iterator_tag() );
        }

        // _M_range_insert: puts a range in front of Position.
        template <class I>
        void _M_range_insert( T* Position, I First, I Last, const forward_iterator_tag& )
        {
            typedef typename __type_traits<T>::is_POD_type _Trivial_copy;

            if ( First != Last ) {
                size_t Count = 0;

                distance( First, Last, Count );
                if ( size_t( _M_end_of_storage._M_data - _M_finish ) >= Count ) {
                    const size_t After = _M_finish - Position;
                    T* OldFinish = _M_finish;

                    if ( After > Count ) {
                        __uninitialized_copy(
                            _M_finish - Count, _M_finish, _M_finish, _Trivial_copy() );
                        _M_finish += Count;
                        __copy_backward_ptrs( Position, OldFinish - Count, OldFinish,
                            _OKToMemCpy( value_type( Position ), value_type( OldFinish ) )._Ret() );
                        copy( First, Last, Position );
                    } else {
                        I Middle = First + After;

                        __uninitialized_copy( Middle, Last, _M_finish, _Trivial_copy() );
                        _M_finish += Count - After;
                        __uninitialized_copy( Position, OldFinish, _M_finish, _Trivial_copy() );
                        _M_finish += After;
                        copy( First, Middle, Position );
                    }
                } else {
                    const size_t OldSize = size();
                    const size_t Length = OldSize + max( OldSize, Count );
                    T* NewStart = _M_end_of_storage.allocate( Length );
                    T* NewFinish = NewStart;

                    try {
                        NewFinish
                            = __uninitialized_copy( _M_start, Position, NewStart, _Trivial_copy() );
                        NewFinish = __uninitialized_copy( First, Last, NewFinish, _Trivial_copy() );
                        NewFinish
                            = __uninitialized_copy( Position, _M_finish, NewFinish, _Trivial_copy() );
                    } catch ( ... ) {
                        _Destroy( NewStart, NewFinish );
                        _M_end_of_storage.deallocate( NewStart, Length );
                        throw;
                    }
                    _M_clear();
                    _M_set( NewStart, NewFinish, NewStart + Length );
                }
            }
        }

        template <class I>
        void _M_insert_dispatch( T* Position, I First, I Last, const __false_type& )
        {
            _M_range_insert( Position, First, Last, iterator_category( First ) );
        }

        template <class I>
        void insert( iterator Position, I First, I Last )
        {
            typedef typename _Is_integer<I>::_Integral _Integral;

            _M_insert_dispatch( Position, First, Last, _Integral() );
        }

        void _M_fill_insert( iterator Position, size_t Count, const T& Value );

        void insert( iterator Position, size_t Count, const T& Value )
        {
            _M_fill_insert( Position, Count, Value );
        }

        // erase: moves what follows the range over it.
        iterator erase( iterator First, iterator Last )
        {
            typedef typename __type_traits<T>::is_POD_type _Trivial_copy;

            T* NewFinish = __copy_ptrs( Last, _M_finish, First, _Trivial_copy() );

            _Destroy( NewFinish, _M_finish );
            _M_finish = NewFinish;
            return First;
        }

        void clear()
        {
            erase( begin(), end() );
        }

    protected:
        // _M_insert_overflow: moves to larger storage and adds the new elements on the way.
        void _M_insert_overflow( T* Position, const T& Value, const __false_type&, size_t Count,
            bool bAtEnd = false )
        {
            const size_t OldSize = size();
            const size_t Length = OldSize + max( OldSize, Count );
            T* NewStart = _M_end_of_storage.allocate( Length );
            T* NewFinish = NewStart;

            try {
                NewFinish = __uninitialized_copy( _M_start, Position, NewStart, __false_type() );
                if ( Count == 1 ) {
                    _Construct( NewFinish, Value );
                    ++NewFinish;
                } else {
                    NewFinish
                        = __uninitialized_fill_n( NewFinish, Count, Value, __false_type() );
                }
                if ( !bAtEnd ) {
                    NewFinish
                        = __uninitialized_copy( Position, _M_finish, NewFinish, __false_type() );
                }
            } catch ( ... ) {
                _Destroy( NewStart, NewFinish );
                _M_end_of_storage.deallocate( NewStart, Length );
                throw;
            }
            _M_clear();
            _M_set( NewStart, NewFinish, NewStart + Length );
        }

        void _M_insert_overflow( T* Position, const T& Value, const __true_type&, size_t Count,
            bool bAtEnd = false )
        {
            const size_t OldSize = size();
            const size_t Length = OldSize + max( OldSize, Count );
            T* NewStart = _M_end_of_storage.allocate( Length );
            T* NewFinish = (T*)__copy_trivial( _M_start, Position, NewStart );

            NewFinish = fill_n( NewFinish, Count, Value );
            if ( !bAtEnd ) {
                NewFinish = (T*)__copy_trivial( Position, _M_finish, NewFinish );
            }
            _M_clear();
            _M_set( NewStart, NewFinish, NewStart + Length );
        }

        // _M_allocate_and_copy: a new block with the elements of a range.
        template <class I>
        T* _M_allocate_and_copy( size_t Count, I First, I Last )
        {
            T* Result = _M_end_of_storage.allocate( Count );

            try {
                uninitialized_copy( First, Last, Result );
                return Result;
            } catch ( ... ) {
                _M_end_of_storage.deallocate( Result, Count );
                throw;
            }
        }

        void _M_clear()
        {
            _Destroy( _M_start, _M_finish );
            _M_end_of_storage.deallocate( _M_start, _M_end_of_storage._M_data - _M_start );
        }

        void _M_set( T* Start, T* Finish, T* EndOfStorage )
        {
            _M_start = Start;
            _M_finish = Finish;
            _M_end_of_storage._M_data = EndOfStorage;
        }
    };

    // vector::operator=
    template <class T, class A>
    vector<T, A>& vector<T, A>::operator=( const vector<T, A>& Other )
    {
        typedef typename __type_traits<T>::is_POD_type _Trivial_copy;

        if ( &Other != this ) {
            const size_t Count = Other.size();

            if ( Count > capacity() ) {
                T* Copied = _M_allocate_and_copy( Count, (T*)Other._M_start, (T*)Other._M_finish );

                _M_clear();
                _M_start = Copied;
                _M_end_of_storage._M_data = _M_start + Count;
            } else if ( size() >= Count ) {
                T* Copied = __copy_ptrs( (T*)Other._M_start, (T*)Other._M_finish, begin(), _Trivial_copy() );

                _Destroy( Copied, _M_finish );
            } else {
                __copy_ptrs( (T*)Other._M_start, (T*)Other._M_start + size(), _M_start, _Trivial_copy() );
                __uninitialized_copy( (T*)Other._M_start + size(), (T*)Other._M_finish, _M_finish, _Trivial_copy() );
            }
            _M_finish = _M_start + Count;
        }
        return *this;
    }

    // vector::reserve: makes room for Count elements.
    template <class T, class A>
    void vector<T, A>::reserve( size_t Count )
    {
        if ( capacity() < Count ) {
            const size_t OldSize = size();
            T* NewStart;

            if ( _M_start ) {
                NewStart = _M_allocate_and_copy( Count, _M_start, _M_finish );
                _M_clear();
            } else {
                NewStart = _M_end_of_storage.allocate( Count );
            }
            _M_start = NewStart;
            _M_finish = NewStart + OldSize;
            _M_end_of_storage._M_data = NewStart + Count;
        }
    }

    // vector::_M_fill_insert: puts Count copies of a value in front of Position.
    template <class T, class A>
    void vector<T, A>::_M_fill_insert( iterator Position, size_t Count, const T& Value )
    {
        if ( Count != 0 ) {
            typedef typename __type_traits<T>::is_POD_type _Trivial_copy;

            if ( size_t( _M_end_of_storage._M_data - _M_finish ) >= Count ) {
                T Copy = Value;
                const size_t After = _M_finish - Position;
                iterator OldFinish = _M_finish;

                if ( After > Count ) {
                    __uninitialized_copy(
                        _M_finish - Count, _M_finish, _M_finish, _Trivial_copy() );
                    _M_finish += Count;
                    __copy_backward_ptrs(
                        Position, OldFinish - Count, OldFinish, _Trivial_copy() );
                    fill( Position, Position + Count, Copy );
                } else {
                    uninitialized_fill_n( _M_finish, Count - After, Copy );
                    _M_finish += Count - After;
                    __uninitialized_copy( Position, OldFinish, _M_finish, _Trivial_copy() );
                    _M_finish += After;
                    fill( Position, OldFinish, Copy );
                }
            } else {
                _M_insert_overflow( Position, Value, _Trivial_copy(), Count );
            }
        }
    }
}

namespace ExtAlloc {
    // vector: STLport's, with the library's own new and delete.
    template <class T>
    class vector : public _STL::vector<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        vector()
        {
        }
    };
}

#endif
