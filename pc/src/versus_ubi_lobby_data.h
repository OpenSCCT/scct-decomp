// versus_ubi_lobby_data.h -- the messages the ubi.com library's lobby client reads
//
// The class names and their bases come from the type information of the image; the names of the
// members are invented. The constructor of clData takes the kind as a number, a guess: the
// destructor calls that stay out of line are the ones the compiler picks for this constructor
// and not for one that takes a Kind.

#ifndef VERSUS_UBI_LOBBY_DATA_H
#define VERSUS_UBI_LOBBY_DATA_H

#include "versus_ubi_string.h"

namespace _STL {
    // The vector under clDataBin. Its destructor stays a call in the lobby client: the image
    // has it on its own, at 0x2bff70. With the body in sight the compiler drops exception
    // states around a clDataBin.
    template <>
    class vector<char, ExtAlloc::Allocator<char> >
        : public _Vector_base<char, ExtAlloc::Allocator<char> > {
    public:
        explicit vector( const ExtAlloc::Allocator<char>& Allocator = ExtAlloc::Allocator<char>() )
            : _Vector_base<char, ExtAlloc::Allocator<char> >( Allocator )
        {
        }

        ~vector();

        char* begin()
        {
            return _M_start;
        }

        const char* begin() const
        {
            return _M_start;
        }

        char* end()
        {
            return _M_finish;
        }

        const char* end() const
        {
            return _M_finish;
        }

        size_t size() const
        {
            return end() - begin();
        }

        void insert( char* Position, const char* First, const char* Last );
    };
}

// clPointerList: a list that owns the objects its elements point at. The class is named by the
// type information. It has no constructor of its own: the compiler then knows that making one
// throws nothing, and the image keeps no exception state between the parts of a clDataList.
template <class T>
class clPointerList : public ExtAlloc::list<T> {
public:
    typedef typename ExtAlloc::list<T>::iterator iterator;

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

// The results a message carries.
enum {
    MESSAGE_SUCCESS = 0x26,
    MESSAGE_FAILURE = 0x27
};

// clData: the base of every piece of data.
class clData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Kind {
        String = 1,
        Binary = 2,
        List = 3,
        Long = 4,
        StringReference = 5,
        Reference = 6
    };

    clData( int InKind )
        : DataKind( (Kind)InKind )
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

    Kind DataKind;
};

class clDataBin;

// clDataList: a list of data, which it owns; what every message is.
class clDataList : public clData, public clPointerList<clData*> {
public:
    clDataList()
        : clData( List )
    {
    }

    virtual ~clDataList()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual unsigned Count() const;

    // The value at an index: false when there is none or it is of another kind.
    bool GetBinary( clDataBin* Value, unsigned Index ) const;
    bool GetBinary( clDataBin** Value, unsigned Index ) const;
    bool GetList( clDataList* Value, unsigned Index ) const;
    bool GetList( clDataList** Value, unsigned Index ) const;
    bool GetText( char* Value, unsigned Index ) const;
    bool GetText( char* Value, unsigned Index, unsigned Size ) const;
    bool GetNumber( int* Value, unsigned Index ) const;
    bool GetNumber( unsigned short* Value, unsigned Index ) const;
    bool GetNumber( unsigned char* Value, unsigned Index ) const;
    bool GetBytes( void* Value, unsigned Size, unsigned Index ) const;
};

// clDataBin: a block of bytes.
class clDataBin : public clData, public ExtAlloc::vector<char> {
public:
    clDataBin()
        : clData( Binary )
    {
    }

    // Declared to throw nothing: the exception states of the lobby client's messages ask for it.
    virtual ~clDataBin() throw()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual bool Get( char* Target, unsigned* Size ) const;
    virtual void Set( const char* Source, unsigned Size );
};

// CCurMessage: a received message, its type and its data.
class CCurMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    unsigned char Type;
    clDataList* Data;
    int unk_0c;
    int unk_10;
    int unk_14;
    int ServerId;
};

#endif
