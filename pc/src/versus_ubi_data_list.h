// versus_ubi_data_list.h -- the pieces of data the ubi.com library's messages are made of

#ifndef VERSUS_UBI_DATA_LIST_H
#define VERSUS_UBI_DATA_LIST_H

#include "versus_ubi_data_text.h"

#include "versus_ubi_pointer_list.h"

// The class names and their bases come from the type information of the image; the names of the
// members are invented.

// operator<<: adds a text to a text.
inline clDataText& __stdcall operator<<( clDataText& Output, const clDataText& Text )
{
    Output.append( Text );
    return Output;
}

inline clDataText& __stdcall operator<<( clDataText& Output, const char* Text )
{
    Output.append( Text );
    return Output;
}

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

    clData( Kind InKind )
        : DataKind( InKind )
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

    Kind GetKind() const
    {
        return DataKind;
    }

    Kind DataKind;
};

class clDataBin;
class clDataStr;

// clDataList: a list of data, which it owns; what every message is.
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

    void Assign( const clDataList& Other );

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual unsigned Count() const;

    // Add: puts a copy of a value at the end; numbers are written as text.
    void Add( const char* Text );
    void Add( const clDataText& Text );
    void Add( const char* Bytes, unsigned Size );
    void Add( const clDataBin& Value );
    void Add( const clDataList& Value );
    void Add( const int& Value );

    // The value at an index: false when there is none or it is of another kind.
    bool GetText( clDataStr* Value, unsigned Index ) const;
    bool GetBinary( clDataBin* Value, unsigned Index ) const;
    bool GetBinary( clDataBin** Value, unsigned Index ) const;
    bool GetList( clDataList* Value, unsigned Index ) const;
    bool GetList( clDataList** Value, unsigned Index ) const;
    bool TakeList( clDataList** Value, unsigned Index );
    bool GetText( char* Value, unsigned Index ) const;
    bool GetText( char* Value, unsigned Index, unsigned Size ) const;
    bool GetNumber( int* Value, unsigned Index ) const;
    bool GetNumber( unsigned short* Value, unsigned Index ) const;
    bool GetNumber( unsigned char* Value, unsigned Index ) const;
    bool GetBytes( void* Value, unsigned Size, unsigned Index ) const;
    clData* Find( unsigned Index ) const;
    bool GetTextData( clDataStr** Value, unsigned Index ) const;

    bool Serialize( char* Target, unsigned* Size ) const;
    bool Deserialize( const char* Source, unsigned Size );

    // SlotAt: the element at an index, reached from the end that is nearer.
    iterator SlotAt( unsigned Index, unsigned Total )
    {
        iterator Position;

        if ( Index < Total / 2 ) {
            Position = begin();
            for ( unsigned i = 0; i < Index; i++ ) {
                ++Position;
            }
        } else {
            Position = end();
            for ( unsigned i = Total; i > Index; i-- ) {
                --Position;
            }
        }
        return Position;
    }

    // At: the piece of data at an index, reached from the end that is nearer.
    clData* At( unsigned Index ) const
    {
        unsigned Total = Count();

        if ( Index >= Total ) {
            return 0;
        }

        const_iterator Position;

        if ( Index < Total / 2 ) {
            Position = begin();
            for ( unsigned i = 0; i < Index; i++ ) {
                ++Position;
            }
        } else {
            Position = end();
            for ( unsigned i = Total; i > Index; i-- ) {
                --Position;
            }
        }
        return *Position;
    }
};

// clDataLong: a number in the byte order of the network, and the same number in the machine's.
class clDataLong : public clData {
public:
    clDataLong()
        : clData( Long )
    {
    }

    clDataLong( const clDataLong& Other )
        : clData( Long )
    {
        HostValue = Other.HostValue;
        NetworkValue = Other.NetworkValue;
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;

    void SetNetworkValue( unsigned long Value );

    char GetByte( unsigned Index ) const
    {
        return ( (const char*)&NetworkValue )[Index];
    }

    unsigned long NetworkValue;
    int HostValue;
};

// clDataStrRef: a text that somebody else owns.
class clDataStrRef : public clData {
public:
    clDataStrRef( const clDataStrRef& Other )
        : clData( StringReference )
        , Text( Other.Text )
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;

    const char* Text;
};

// clDataRef: a piece of data that somebody else owns.
class clDataRef : public clData {
public:
    clDataRef( const clDataRef& Other )
        : clData( Reference )
    {
        Target = Other.Target;
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;

    clData* GetTarget() const
    {
        return Target;
    }

    clData* Target;
};

// clDataStr: a text.
class clDataStr : public clData, public clDataText {
public:
    clDataStr()
        : clData( String )
    {
    }

    clDataStr( const char* Text )
        : clData( String )
        , clDataText( Text )
    {
    }

    clDataStr( const clDataStr& Other )
        : clData( String )
    {
        append( Other );
    }

    virtual ~clDataStr()
    {
    }

    clDataStr& operator=( const clDataText& Text )
    {
        if ( &Text != this ) {
            *(clDataText*)this = Text;
        }
        return *this;
    }

    clDataStr& operator=( const clDataStr& Other )
    {
        if ( &Other != this ) {
            *this = (const clDataText&)Other;
        }
        return *this;
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
};

// Writes a text with what it needs to be read back. Recorded by address.
clDataText& __stdcall operator<<( clDataText& Output, const clDataStr& Value );

// clDataBin: a block of bytes.
class clDataBin : public clData, public ExtAlloc::vector<char> {
public:
    clDataBin()
        : clData( Binary )
    {
    }

    clDataBin( const clDataBin& Other )
        : clData( Binary )
    {
        insert( begin(), Other.begin(), Other.end() );
    }

    virtual ~clDataBin()
    {
    }

    void Assign( const _STL::vector<char, ExtAlloc::Allocator<char> >& Bytes );

    clDataBin& operator=( const clDataBin& Other )
    {
        if ( &Other != this ) {
            Assign( Other );
        }
        return *this;
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual bool Get( unsigned char* Target, unsigned* Size ) const;
    virtual void Set( const char* Source, unsigned Size );
};

#endif
