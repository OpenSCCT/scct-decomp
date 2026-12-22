// versus_stlport_vector.h -- the STLport vector the ubi.com library's containers use

#ifndef VERSUS_STLPORT_VECTOR_H
#define VERSUS_STLPORT_VECTOR_H

#include "versus_stlport_memory.h"

namespace _STL {
    template <class T>
    inline void swap( T& A, T& B )
    {
        T Saved = A;

        A = B;
        B = Saved;
    }

    template <class T>
    inline T* fill_n( T* First, size_t Count, const T& Value )
    {
        for ( ; Count > 0; --Count, ++First ) {
            *First = Value;
        }
        return First;
    }

    // destroy_trivial: elements without a destructor need no work.
    template <class T>
    inline void destroy_trivial( T*, T* )
    {
    }

    template <class T>
    inline void fill( T* First, T* Last, const T& Value )
    {
        for ( ; First != Last; ++First ) {
            *First = Value;
        }
    }

    template <class T>
    inline T* uninitialized_copy( T* First, T* Last, T* Result, const true_type& )
    {
        if ( Last == First ) {
            return Result;
        }
        return (T*)( (char*)memmove( Result, First, (char*)Last - (char*)First )
            + ( (char*)Last - (char*)First ) );
    }

    template <class T>
    inline T* uninitialized_copy( T* First, T* Last, T* Result )
    {
        return uninitialized_copy( First, Last, Result, trivial_answer( First ) );
    }

    template <class T>
    inline T* uninitialized_fill_n( T* First, size_t Count, const T& Value )
    {
        return fill_n( First, Count, Value );
    }

    template <class T, class A>
    class vector_base {
    public:
        vector_base( const A& InAllocator )
            : Start( 0 )
            , Finish( 0 )
            , EndOfStorage( InAllocator, 0 )
        {
        }

        vector_base( size_t Count, const A& InAllocator )
            : Start( 0 )
            , Finish( 0 )
            , EndOfStorage( InAllocator, 0 )
        {
            Start = EndOfStorage.allocate( Count );
            Finish = Start;
            EndOfStorage.Data = Start + Count;
        }

        ~vector_base()
        {
            if ( Start != 0 ) {
                EndOfStorage.deallocate( Start, EndOfStorage.Data - Start );
            }
        }

        T* Start;
        T* Finish;
        alloc_proxy<T*, T, A> EndOfStorage;
    };

    // vector: only for elements memmove can move.
    template <class T, class A = allocator<T> >
    class vector : public vector_base<T, A> {
    public:
        typedef T* iterator;

        explicit vector( const A& InAllocator = A() )
            : vector_base<T, A>( InAllocator )
        {
        }

        vector( size_t Count, const T& Value, const A& InAllocator = A() )
            : vector_base<T, A>( Count, InAllocator )
        {
            Finish = uninitialized_fill_n( Start, Count, Value );
        }

        ~vector()
        {
            destroy_trivial( Start, Finish );
        }

        A get_allocator() const
        {
            return EndOfStorage;
        }

        iterator begin()
        {
            return Start;
        }

        iterator end()
        {
            return Finish;
        }

        size_t size() const
        {
            return size_t( Finish - Start );
        }

        size_t capacity() const
        {
            return size_t( EndOfStorage.Data - Start );
        }

        T& operator[]( size_t Index )
        {
            return *( Start + Index );
        }

        const T& operator[]( size_t Index ) const
        {
            return *( Start + Index );
        }

        void reserve( size_t Count );
        void swap( vector<T, A>& Other );

        void insert( iterator Position, size_t Count, const T& Value )
        {
            fill_insert( Position, Count, Value );
        }

        void fill_insert( iterator Position, size_t Count, const T& Value );

    protected:
        void insert_overflow( T* Position, const T& Value, const true_type&, size_t Count,
            bool AtEnd = false );
        T* allocate_and_copy( size_t Count, T* First, T* Last );

        void clear_storage()
        {
            EndOfStorage.deallocate( Start, EndOfStorage.Data - Start );
        }

        void set_storage( T* NewStart, T* NewFinish, T* NewEnd )
        {
            Start = NewStart;
            Finish = NewFinish;
            EndOfStorage.Data = NewEnd;
        }
    };

    template <class T, class A>
    void vector<T, A>::reserve( size_t Count )
    {
        if ( capacity() < Count ) {
            const size_t OldSize = size();
            T* NewStart;

            if ( Start ) {
                NewStart = allocate_and_copy( Count, Start, Finish );
                clear_storage();
            } else {
                NewStart = EndOfStorage.allocate( Count );
            }
            set_storage( NewStart, NewStart + OldSize, NewStart + Count );
        }
    }

    template <class T, class A>
    void vector<T, A>::swap( vector<T, A>& Other )
    {
        _STL::swap( Start, Other.Start );
        _STL::swap( Finish, Other.Finish );
        _STL::swap( EndOfStorage, Other.EndOfStorage );
    }

    template <class T, class A>
    void vector<T, A>::fill_insert( iterator Position, size_t Count, const T& Value )
    {
        if ( Count != 0 ) {
            if ( size_t( EndOfStorage.Data - Finish ) >= Count ) {
                T Copy = Value;
                const size_t After = Finish - Position;
                T* OldFinish = Finish;

                if ( After > Count ) {
                    uninitialized_copy( Finish - Count, Finish, Finish );
                    Finish += Count;
                    copy_backward( Position, OldFinish - Count, OldFinish );
                    fill( Position, Position + Count, Copy );
                } else {
                    uninitialized_fill_n( Finish, Count - After, Copy );
                    Finish += Count - After;
                    uninitialized_copy( Position, OldFinish, Finish );
                    Finish += After;
                    fill( Position, OldFinish, Copy );
                }
            } else {
                insert_overflow( Position, Value, true_type(), Count );
            }
        }
    }

    template <class T, class A>
    void vector<T, A>::insert_overflow( T* Position, const T& Value, const true_type&,
        size_t Count, bool AtEnd )
    {
        const size_t OldSize = size();
        const size_t NewCapacity = OldSize + max( OldSize, Count );
        T* NewStart = EndOfStorage.allocate( NewCapacity );
        T* NewFinish = copy( Start, Position, NewStart );

        NewFinish = fill_n( NewFinish, Count, Value );
        if ( !AtEnd ) {
            NewFinish = copy( Position, Finish, NewFinish );
        }
        EndOfStorage.deallocate( Start, EndOfStorage.Data - Start );
        Start = NewStart;
        Finish = NewFinish;
        EndOfStorage.Data = NewStart + NewCapacity;
    }

    template <class T, class A>
    T* vector<T, A>::allocate_and_copy( size_t Count, T* First, T* Last )
    {
        T* Result = EndOfStorage.allocate( Count );

        try {
            uninitialized_copy( First, Last, Result, trivial_answer( Result ) );
            return Result;
        } catch ( ... ) {
            EndOfStorage.deallocate( Result, Count );
            throw;
        }
    }
}

#endif
