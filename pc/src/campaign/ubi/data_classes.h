// data_classes.h -- the pieces of data the ubi.com library's messages are made of
//
// The classes stand on STLport's string, vector and list, which ubi/message_data.h and
// ubi/data_list.h include first.

#ifndef CAMPAIGN_UBI_DATA_CLASSES_H
#define CAMPAIGN_UBI_DATA_CLASSES_H

// The class names and their bases come from the type information of the image; the names of the
// members are invented.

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

    Kind GetKind() const
    {
        return DataKind;
    }

    Kind DataKind;
};

class clDataBin;
class clDataLong;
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

    // Add: puts a copy of a value at the end; numbers are written as text. AddFirst puts it in front.
    void Add( const char* Text );
    void AddFirst( const char* Text );
    void AddReference( const char* Text );
    void AddReference( clDataStr* Value );
    void AddReference( clDataBin* Value );
    void AddReference( clDataList* Value );
    void Add( char Character );
    void Add( const clDataText& Text );
    void Add( const char* Bytes, unsigned Size );
    void Add( const clDataBin& Value );
    void Add( const clDataList& Value );
    void Add( clDataBin* Value );
    void Add( clDataList* Value );
    void Add( const unsigned& Value );
    void AddFirst( const unsigned& Value );
    void Add( const int& Value );
    void AddFirst( const int& Value );
    void AddNetworkNumber( const unsigned long& Value );
    void AddLong( const unsigned long& Value );

    // The first or the last value: false when the list is empty or the value is of another kind.
    bool GetFirst( clDataStr* Value ) const;
    bool GetFirst( clDataLong* Value ) const;
    bool GetFirst( clDataBin* Value ) const;
    bool GetFirst( clDataList* Value ) const;
    bool GetLast( clDataStr* Value ) const;
    bool GetLast( clDataLong* Value ) const;
    bool GetLast( clDataBin* Value ) const;
    bool GetLast( clDataList* Value ) const;

    // The value at an index: false when there is none or it is of another kind.
    bool GetText( clDataStr* Value, unsigned Index ) const;
    bool TakeText( clDataStr** Value, unsigned Index );
    bool GetLong( clDataLong* Value, unsigned Index ) const;
    bool GetBinary( clDataBin* Value, unsigned Index ) const;
    bool GetBinary( clDataBin** Value, unsigned Index ) const;
    bool TakeBinary( clDataBin** Value, unsigned Index );
    bool GetList( clDataList* Value, unsigned Index ) const;
    bool GetList( clDataList** Value, unsigned Index ) const;
    bool TakeList( clDataList** Value, unsigned Index );
    bool GetText( char* Value, unsigned Index ) const;
    bool GetText( char* Value, unsigned Index, unsigned Size ) const;
    bool GetNumber( int* Value, unsigned Index ) const;
    bool GetNumber( unsigned* Value, unsigned Index ) const;
    bool GetNumber( short* Value, unsigned Index ) const;
    bool GetNumber( unsigned short* Value, unsigned Index ) const;
    bool GetNumber( char* Value, unsigned Index ) const;
    bool GetNumber( unsigned char* Value, unsigned Index ) const;
    bool GetLong( unsigned long* Value, unsigned Index ) const;
    bool GetNetworkNumber( unsigned long* Value, unsigned Index ) const;
    bool GetBytes( void* Value, unsigned Size, unsigned Index ) const;
    bool CopyBytes( void* Value, unsigned Index, unsigned Size ) const;

    // The value itself, not a copy.
    clData* First() const;
    clData* Last() const;
    clData* Find( unsigned Index ) const;
    bool GetFirstData( clDataStr** Value ) const;
    bool GetFirstData( clDataLong** Value ) const;
    bool GetFirstData( clDataBin** Value ) const;
    bool GetFirstData( clDataList** Value ) const;
    bool GetLastData( clDataStr** Value ) const;
    bool GetLastData( clDataBin** Value ) const;
    bool GetLastData( clDataList** Value ) const;
    bool GetTextData( clDataStr** Value, unsigned Index ) const;
    bool GetBinaryData( clDataBin** Value, unsigned Index ) const;
    bool GetListData( clDataList** Value, unsigned Index ) const;
    void Remove( unsigned Index );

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

    clDataLong& operator=( const clDataLong& Other )
    {
        if ( &Other != this ) {
            HostValue = Other.HostValue;
            NetworkValue = Other.NetworkValue;
        }
        return *this;
    }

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
    clDataStrRef( const char* InText )
        : clData( StringReference )
        , Text( InText )
    {
    }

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
    clDataRef( clData* InTarget )
        : clData( Reference )
        , Target( InTarget )
    {
    }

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

    clDataStr& operator=( char Character )
    {
        *(clDataText*)this = Character;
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
    void Assign( const clDataText& Text );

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
    virtual void Set( const void* Source, unsigned Size );
};

#endif
