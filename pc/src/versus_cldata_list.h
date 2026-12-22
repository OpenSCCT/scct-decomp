// versus_cldata_list.h -- the ubi.com library's text and list data, which its messages are made of

#ifndef VERSUS_CLDATA_LIST_H
#define VERSUS_CLDATA_LIST_H

#include "versus_diagnostic_text.h"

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

    protected:
        ~OverrideAllocOperators()
        {
        }
    };
}

// The base of every piece of data a message is made of. The class names, but not those of the
// members, are in the program's type information.
class clData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Type {
        String = 1,
        List = 3
    };

    clData( Type InType );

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

// A text of the library's own.
class clDataString : public clData {
public:
    clDataString()
        : clData( String )
    {
    }

    virtual ~clDataString()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;

    clDataText Text;
};

clDataText& __stdcall operator<<( clDataText& Output, const clDataString& Value );

// guess: the library's list and its owning list, written after STLport's. All names invented.
struct UbiDataNode;

struct UbiDataIterator {
    UbiDataIterator()
    {
    }

    UbiDataIterator( UbiDataNode* InNode )
        : Node( InNode )
    {
    }

    UbiDataIterator( const UbiDataIterator& Other )
        : Node( Other.Node )
    {
    }

    UbiDataNode* Node;
};

class UbiDataListBase {
public:
    UbiDataIterator end();
    UbiDataIterator insert( UbiDataIterator Position, clData* const& Value );

    void push_back( clData* const& Value )
    {
        insert( end(), Value );
    }

    UbiDataNode* Header;
};

// The list with the library's own new and delete.
class UbiDataList : public UbiDataListBase, public virtual ExtAlloc::OverrideAllocOperators {
};

class UbiOwnedDataList : public UbiDataList {
public:
    UbiOwnedDataList();
    virtual ~UbiOwnedDataList();
};

// A list of data: what every message is.
class clDataList : public clData, public UbiOwnedDataList {
public:
    clDataList()
        : clData( List )
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual unsigned Count() const;

    bool GetText( clDataString* Value, unsigned Index ) const;
    bool GetList( clDataList** Value, unsigned Index ) const;
    bool GetShort( unsigned short* Value, unsigned Index ) const;
    bool GetBytes( void* Value, unsigned Size, unsigned Index ) const;
};

#endif
