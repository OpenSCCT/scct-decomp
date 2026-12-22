// versus_ubi_group_data.h -- the data classes a group message of the ubi.com library is made of
//
// clData, clDataList and clPointerList, with their base classes, are in the type information of
// the program. Member names are invented, after what the members do.
//
// The classes of versus_ubi_service_data.h, on the containers of versus_ubi_group_stl.h.

#ifndef VERSUS_UBI_GROUP_DATA_H
#define VERSUS_UBI_GROUP_DATA_H

#include "versus_ubi_group_stl.h"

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

    virtual void RemoveAll();
    virtual void RemoveFirst();
    virtual void RemoveLast();
    virtual iterator Erase( iterator Position );
    virtual iterator Erase( iterator First, iterator Last );
};

// clDataText: a character string of the library's containers.
class clDataText;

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

    // Add: puts a text or a copy of a list at the end; AddNumber a number.
    void Add( const char* Text );
    void AddNumber( const int& Value );
    void Add( const clDataList& Value );

    // The number at an index: false when there is none or it is of another type.
    bool GetNumber( int* Value, unsigned Index ) const;
};

#endif
