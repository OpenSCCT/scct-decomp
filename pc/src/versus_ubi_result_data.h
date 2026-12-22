// versus_ubi_result_data.h -- the list of data the results of a match of the ubi.com library go into
//
// clData, clDataList and clPointerList, with their base classes, are in the type information of
// the program. Member names are invented. versus_ubi_message_data.h declares the same classes on
// other containers; this header stands on the ones that can copy a map.

#ifndef VERSUS_UBI_RESULT_DATA_H
#define VERSUS_UBI_RESULT_DATA_H

#include "versus_ubi_result_stl.h"

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

// clPointerList: a list that owns the objects its elements point at.
template <class T>
class clPointerList : public ExtAlloc::list<T> {
public:
    clPointerList()
    {
    }

    virtual ~clPointerList()
    {
        RemoveAll();
    }

    virtual void RemoveAll()
    {
        Erase( begin(), end() );
    }

    virtual void RemoveFirst();
    virtual void RemoveLast();
    virtual iterator Erase( iterator Position );
    virtual iterator Erase( iterator First, iterator Last );
};

// clData: the base of every piece of data a message is made of.
class clData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Kind {
        String = 1,
        Binary = 2,
        List = 3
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

    Kind DataKind;
};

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

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
    virtual unsigned Count() const;

    // Add: puts a copy of a value at the end; numbers are written as text.
    void Add( const char* Text );
    void Add( const clDataList& Value );
    void Add( const int& Value );
};

#endif
