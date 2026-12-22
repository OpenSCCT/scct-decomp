// versus_stlport_hashtable.h -- the STLport hash map the ubi.com library's tables use

#ifndef VERSUS_STLPORT_HASHTABLE_H
#define VERSUS_STLPORT_HASHTABLE_H

#include "versus_stlport_vector.h"

namespace _STL {
    template <class T1, class T2>
    struct pair {
        pair()
            : first( T1() )
            , second( T2() )
        {
        }

        pair( const T1& InFirst, const T2& InSecond )
            : first( InFirst )
            , second( InSecond )
        {
        }

        pair( const pair<T1, T2>& Other )
            : first( Other.first )
            , second( Other.second )
        {
        }

        T1 first;
        T2 second;
    };

    template <class T>
    struct less {
        bool operator()( const T& A, const T& B ) const
        {
            return A < B;
        }
    };

    template <class T>
    struct equal_to {
        bool operator()( const T& A, const T& B ) const
        {
            return A == B;
        }
    };

    template <class P, class K>
    struct select_first {
        const K& operator()( const P& Value ) const
        {
            return Value.first;
        }
    };

    template <class K>
    struct hash {};

    template <>
    struct hash<unsigned short> {
        size_t operator()( unsigned short Value ) const
        {
            return Value;
        }
    };

    template <class I, class T, class C, class D>
    inline I lower_bound( I First, I Last, const T& Value, C Compare, D* )
    {
        D Length = Last - First;
        D Half;
        I Middle;

        while ( Length > 0 ) {
            Half = Length >> 1;
            Middle = First + Half;
            if ( Compare( *Middle, Value ) ) {
                First = Middle;
                ++First;
                Length = Length - Half - 1;
            } else {
                Length = Half;
            }
        }
        return First;
    }

    // prime_list: the bucket counts a hash table grows through.
    template <class Dummy>
    class prime_list {
    public:
        enum { Count = 28 };

        static size_t next_size( size_t Wanted )
        {
            const size_t* First = List;
            const size_t* Last = List + (int)Count;
            const size_t* Position
                = lower_bound( First, Last, Wanted, less<size_t>(), (ptrdiff_t*)0 );

            return Position == Last ? *( Last - 1 ) : *Position;
        }

        static const size_t List[Count];
    };

    template <class Dummy>
    const size_t prime_list<Dummy>::List[Count] = {
        53, 97, 193, 389, 769, 1543, 3079, 6151, 12289, 24593, 49157, 98317, 196613, 393241,
        786433, 1572869, 3145739, 6291469, 12582917, 25165843, 50331653, 100663319, 201326611,
        402653189, 805306457, 1610612741, 3221225473, 4294967291
    };

    template <class V>
    struct hashtable_node {
        hashtable_node<V>* Next;
        V Value;
    };

    template <class V, class K, class HF, class EX, class EQ, class A>
    class hashtable;

    template <class V, class K, class HF, class EX, class EQ, class A>
    struct hashtable_iterator {
        typedef hashtable<V, K, HF, EX, EQ, A> table;
        typedef hashtable_node<V> node;
        typedef hashtable_iterator<V, K, HF, EX, EQ, A> self;

        hashtable_iterator()
        {
        }

        hashtable_iterator( node* InNode, table* InTable )
            : Current( InNode )
            , Table( InTable )
        {
        }

        V& operator*() const
        {
            return Current->Value;
        }

        V* operator->() const
        {
            return &( operator*() );
        }

        bool operator==( const self& Other ) const
        {
            return Current == Other.Current;
        }

        bool operator!=( const self& Other ) const
        {
            return Current != Other.Current;
        }

        node* skip_to_next();

        self& operator++()
        {
            node* Next = Current->Next;

            Current = Next != 0 ? Next : skip_to_next();
            return *this;
        }

        node* Current;
        table* Table;
    };

    template <class V, class K, class HF, class EX, class EQ, class A>
    class hashtable {
    public:
        typedef hashtable_node<V> node;
        typedef hashtable_iterator<V, K, HF, EX, EQ, A> iterator;
        // The buckets keep the table's own allocator type, as STLport has it for a compiler
        // that cannot rebind an allocator class.
        typedef vector<void*, A> bucket_vector;
        typedef allocator<node> node_allocator;

        hashtable( size_t Count, const HF& InHash, const EQ& InEquals, const A& InAllocator )
            : Hash( InHash )
            , Equals( InEquals )
            , GetKey( EX() )
            , Buckets( InAllocator )
            , ElementCount( (const node_allocator&)InAllocator, 0 )
        {
            initialize_buckets( Count );
        }

        ~hashtable()
        {
            clear();
        }

        size_t size() const
        {
            return ElementCount.Data;
        }

        size_t bucket_count() const
        {
            return Buckets.size();
        }

        iterator begin()
        {
            for ( size_t Bucket = 0; Bucket < Buckets.size(); ++Bucket ) {
                if ( Buckets[Bucket] ) {
                    return iterator( (node*)Buckets[Bucket], this );
                }
            }
            return end();
        }

        iterator end()
        {
            return iterator( 0, this );
        }

        pair<iterator, bool> insert_unique( const V& Value )
        {
            resize( ElementCount.Data + 1 );
            return insert_unique_noresize( Value );
        }

        pair<iterator, bool> insert_unique_noresize( const V& Value );

        template <class KT>
        node* find_node( const KT& Key ) const
        {
            size_t Bucket = Hash( Key ) % Buckets.size();
            node* First;

            for ( First = (node*)Buckets[Bucket];
                  First && !Equals( GetKey( First->Value ), Key ); First = First->Next ) {
            }
            return First;
        }

        template <class KT>
        iterator find( const KT& Key )
        {
            return iterator( find_node( Key ), this );
        }

        size_t erase( const K& Key );
        void resize( size_t Hint );
        void clear();

        size_t bucket_of_key( const K& Key ) const
        {
            return bucket_of_key( Key, Buckets.size() );
        }

        size_t bucket_of_key( const K& Key, size_t Count ) const
        {
            return Hash( Key ) % Count;
        }

        size_t bucket_of_value( const V& Value ) const
        {
            return bucket_of_key( GetKey( Value ) );
        }

        size_t bucket_of_value( const V& Value, size_t Count ) const
        {
            return bucket_of_key( GetKey( Value ), Count );
        }

        HF Hash;
        EQ Equals;
        EX GetKey;
        bucket_vector Buckets;
        alloc_proxy<size_t, node, node_allocator> ElementCount;

    private:
        void initialize_buckets( size_t Count )
        {
            const size_t BucketCount = prime_list<bool>::next_size( Count );

            Buckets.reserve( BucketCount );
            Buckets.insert( Buckets.end(), BucketCount, (void*)0 );
            ElementCount.Data = 0;
        }

        node* new_node( const V& Value )
        {
            node* Created = ElementCount.allocate( 1 );

            Created->Next = 0;
            try {
                construct( &Created->Value, Value );
                return Created;
            } catch ( ... ) {
                ElementCount.deallocate( Created, 1 );
                throw;
            }
        }

        void delete_node( node* Node )
        {
            destroy( &Node->Value );
            ElementCount.deallocate( Node, 1 );
        }
    };

    template <class V, class K, class HF, class EX, class EQ, class A>
    hashtable_node<V>* hashtable_iterator<V, K, HF, EX, EQ, A>::skip_to_next()
    {
        size_t Bucket = Table->bucket_of_value( Current->Value );
        size_t Count = Table->bucket_count();
        node* Found = 0;

        while ( Found == 0 && ++Bucket < Count ) {
            Found = (node*)Table->Buckets[Bucket];
        }
        return Found;
    }

    template <class V, class K, class HF, class EX, class EQ, class A>
    pair<hashtable_iterator<V, K, HF, EX, EQ, A>, bool>
    hashtable<V, K, HF, EX, EQ, A>::insert_unique_noresize( const V& Value )
    {
        const size_t Bucket = bucket_of_value( Value );
        node* First = (node*)Buckets[Bucket];

        for ( node* Current = First; Current; Current = Current->Next ) {
            if ( Equals( GetKey( Current->Value ), GetKey( Value ) ) ) {
                return pair<iterator, bool>( iterator( Current, this ), false );
            }
        }

        node* Created = new_node( Value );

        Created->Next = First;
        Buckets[Bucket] = Created;
        ++ElementCount.Data;
        return pair<iterator, bool>( iterator( Created, this ), true );
    }

    template <class V, class K, class HF, class EX, class EQ, class A>
    size_t hashtable<V, K, HF, EX, EQ, A>::erase( const K& Key )
    {
        const size_t Bucket = bucket_of_key( Key );
        node* First = (node*)Buckets[Bucket];
        size_t Erased = 0;

        if ( First ) {
            node* Current = First;
            node* Next = Current->Next;

            while ( Next ) {
                if ( Equals( GetKey( Next->Value ), Key ) ) {
                    Current->Next = Next->Next;
                    delete_node( Next );
                    Next = Current->Next;
                    ++Erased;
                    --ElementCount.Data;
                } else {
                    Current = Next;
                    Next = Current->Next;
                }
            }
            if ( Equals( GetKey( First->Value ), Key ) ) {
                Buckets[Bucket] = First->Next;
                delete_node( First );
                ++Erased;
                --ElementCount.Data;
            }
        }
        return Erased;
    }

    template <class V, class K, class HF, class EX, class EQ, class A>
    void hashtable<V, K, HF, EX, EQ, A>::resize( size_t Hint )
    {
        const size_t OldCount = Buckets.size();

        if ( Hint > OldCount ) {
            const size_t NewCount = prime_list<bool>::next_size( Hint );

            if ( NewCount > OldCount ) {
                bucket_vector NewBuckets( NewCount, (void*)0, Buckets.get_allocator() );

                try {
                    for ( size_t Bucket = 0; Bucket < OldCount; ++Bucket ) {
                        node* First = (node*)Buckets[Bucket];

                        while ( First ) {
                            size_t NewBucket = bucket_of_value( First->Value, NewCount );

                            Buckets[Bucket] = First->Next;
                            First->Next = (node*)NewBuckets[NewBucket];
                            NewBuckets[NewBucket] = First;
                            First = (node*)Buckets[Bucket];
                        }
                    }
                    Buckets.swap( NewBuckets );
                } catch ( ... ) {
                    for ( size_t Bucket = 0; Bucket < NewBuckets.size(); ++Bucket ) {
                        while ( NewBuckets[Bucket] ) {
                            node* Next = ( (node*)NewBuckets[Bucket] )->Next;

                            destroy( &( (node*)NewBuckets[Bucket] )->Value );
                            ElementCount.deallocate( (node*)NewBuckets[Bucket], 1 );
                            NewBuckets[Bucket] = Next;
                        }
                    }
                    throw;
                }
            }
        }
    }

    template <class V, class K, class HF, class EX, class EQ, class A>
    void hashtable<V, K, HF, EX, EQ, A>::clear()
    {
        for ( size_t Bucket = 0; Bucket < Buckets.size(); ++Bucket ) {
            node* Current = (node*)Buckets[Bucket];

            while ( Current != 0 ) {
                node* Next = Current->Next;

                delete_node( Current );
                Current = Next;
            }
            Buckets[Bucket] = 0;
        }
        ElementCount.Data = 0;
    }

    template <class K, class T, class HF = hash<K>, class EQ = equal_to<K>,
        class A = allocator<pair<const K, T> > >
    class hash_map {
    public:
        typedef pair<const K, T> value_type;
        typedef hashtable<value_type, K, HF, select_first<value_type, K>, EQ, A> table;
        typedef typename table::iterator iterator;

        hash_map()
            : Table( 100, HF(), EQ(), A() )
        {
        }

        size_t size() const
        {
            return Table.size();
        }

        iterator begin()
        {
            return Table.begin();
        }

        iterator end()
        {
            return Table.end();
        }

        pair<iterator, bool> insert( const value_type& Value )
        {
            return Table.insert_unique( Value );
        }

        iterator find( const K& Key )
        {
            return Table.find( Key );
        }

        size_t erase( const K& Key )
        {
            return Table.erase( Key );
        }

    private:
        table Table;
    };
}

#endif
