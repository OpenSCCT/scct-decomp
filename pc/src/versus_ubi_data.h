// versus_ubi_data.h -- the data classes of the ubi.com online library, under their real names
//
// The classes, their template arguments and their base classes come from the type information
// of the program (clDataList, clDataBin, clPointerList<clData *>, ExtAlloc::list and so on).
// The containers are STLport's: only the members this program uses are declared, written
// after what the image shows of them. Names of other members are invented.

#ifndef VERSUS_UBI_DATA_H
#define VERSUS_UBI_DATA_H

void* __stdcall UbiAllocate( unsigned int Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

namespace ExtAlloc {
    // OverrideAllocOperators: sends new and delete to the library's allocator.
    class OverrideAllocOperators {
    public:
        static void* __stdcall operator new( unsigned int Size )
        {
            return UbiAllocate( Size );
        }

        static void __stdcall operator delete( void* Memory )
        {
            UbiRelease( Memory );
        }

        OverrideAllocOperators()
        {
        }

    protected:
        ~OverrideAllocOperators()
        {
        }
    };

    // Allocator: the stateless allocator every container uses.
    template <class T>
    class Allocator {
    public:
        Allocator() throw()
        {
        }

        Allocator( const Allocator<T>& ) throw()
        {
        }

        ~Allocator() throw()
        {
        }

        T* allocate( unsigned int Count, const void* = 0 ) const
        {
            return Count != 0 ? (T*)UbiAllocate( Count * sizeof( T ) ) : 0;
        }

        void deallocate( T* Memory, unsigned int ) const;
    };
}

namespace _STL {
    template <class T1, class T2>
    inline const ExtAlloc::Allocator<T2>&
    __stl_alloc_rebind( const ExtAlloc::Allocator<T1>& Allocator, const T2* )
    {
        return (const ExtAlloc::Allocator<T2>&)Allocator;
    }

    // _STLP_alloc_proxy: a value stored together with the allocator that owns it.
    template <class V, class T, class A>
    class _STLP_alloc_proxy : public A {
    public:
        _STLP_alloc_proxy( const A& InAllocator, V InData );

        V Data;
    };

    template <class T>
    struct _List_node {
        _List_node<T>* Next;
        _List_node<T>* Prev;
        T Value;
    };

    template <class T>
    struct _List_iterator {
        _List_iterator()
        {
        }

        _List_iterator( _List_node<T>* InNode )
            : Node( InNode )
        {
        }

        _List_iterator( const _List_iterator<T>& Other )
            : Node( Other.Node )
        {
        }

        _List_node<T>* Node;
    };

    template <class T, class A>
    class _List_base {
    public:
        typedef _List_node<T> node;
        typedef ExtAlloc::Allocator<node> node_allocator;

        _List_base( const A& InAllocator )
            : Header( __stl_alloc_rebind( InAllocator, (node*)0 ), (node*)0 )
        {
            node* Created = Header.allocate( 1 );

            Created->Next = Created;
            Created->Prev = Created;
            Header.Data = Created;
        }

        ~_List_base()
        {
            clear();
            Header.deallocate( Header.Data, 1 );
        }

        void clear();

        unsigned int size() const
        {
            unsigned int Count = 0;

            for ( const node* Node = Header.Data->Next; Node != Header.Data; Node = Node->Next ) {
                ++Count;
            }
            return Count;
        }

        _STLP_alloc_proxy<node*, node, node_allocator> Header;
    };

    template <class T, class A>
    class list : public _List_base<T, A> {
    public:
        explicit list( const A& InAllocator = A() )
            : _List_base<T, A>( InAllocator )
        {
        }

        ~list()
        {
        }
    };

    struct __true_type {
    };

    // IsPlainData: the tag that says whether a type may be copied as memory.
    inline __true_type IsPlainData( const char* )
    {
        return __true_type();
    }

    char* __stdcall __copy_aux( const char* First, const char* Last, char* Result,
        const __true_type& );

    // copy: copies a range of bytes and gives the end of the copy.
    inline char* copy( const char* First, const char* Last, char* Result )
    {
        return __copy_aux( First, Last, Result, IsPlainData( Result ) );
    }

    template <class T, class A>
    class vector {
    public:
        explicit vector( const A& = A() );

        // Defined where a file emits it: with the body in sight the compiler drops exception
        // states around a clDataBin that the image keeps in the lobby requests.
        ~vector();

        T* Start;
        T* Finish;
        T* EndOfStorage;
    };

    template <class T>
    struct char_traits;

    template <class T, class Traits, class A>
    class basic_string;
}

namespace ExtAlloc {
    template <class T>
    class list : public _STL::list<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        list()
        {
        }

        ~list()
        {
        }
    };

    template <class T>
    class vector : public _STL::vector<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        vector()
        {
        }

        ~vector()
        {
        }
    };
}

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

// clPointerList: a list that owns the objects its elements point at.
template <class T>
class clPointerList : public ExtAlloc::list<T> {
public:
    typedef _STL::_List_iterator<T> iterator;

    clPointerList()
    {
    }

    virtual ~clPointerList()
    {
        RemoveAll();
    }

    virtual void RemoveAll();
    virtual void RemoveFirst();
    virtual void RemoveLast();
    virtual iterator Erase( iterator Position );
    virtual iterator Erase( iterator First, iterator Last );
};

// clData: the base of every piece of data a message is made of.
class clData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Type {
        String = 1,
        Binary = 2,
        List = 3
    };

    clData( Type InType )
        : DataType( InType )
    {
    }

    virtual ~clData()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const = 0;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const = 0;
    virtual void AppendText( clDataText& Output ) const = 0;
    virtual void Print() const = 0;
    virtual unsigned ByteSize() const = 0;

private:
    Type DataType;
};

// clDataBin: a block of bytes.
class clDataBin : public clData, public ExtAlloc::vector<char> {
public:
    clDataBin()
        : clData( Binary )
    {
    }

    virtual ~clDataBin()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual void Set( const char* Bytes );
    virtual void Set( const void* Bytes, unsigned Size );
};

// clDataList: a list of data; what every message is.
class clDataList : public clData, public clPointerList<clData*> {
public:
    clDataList()
        : clData( List )
    {
    }

    clDataList( const clDataList& Other );

    virtual ~clDataList()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual unsigned Count() const;

    // Add: puts a number (written as text), a text or a copy of a block or a list at the end.
    void Add( const int& Value );
    void Add( const char* Text );
    void Add( const clDataBin& Value );
    void Add( const clDataList& Value );

    // The value at an index: false when there is none or it is of another type.
    bool GetList( clDataList* Value, unsigned Index ) const;
    bool GetNumber( int* Value, unsigned Index ) const;
    bool GetText( char* Value, unsigned Index ) const;
    bool GetText( char* Value, unsigned Index, unsigned Size ) const;
    bool GetBinary( clDataBin* Value, unsigned Index ) const;
    bool GetShort( unsigned short* Value, unsigned Index ) const;
};

#endif
