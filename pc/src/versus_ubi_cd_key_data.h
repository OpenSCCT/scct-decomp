// versus_ubi_cd_key_data.h -- the data the CD key messages of the ubi.com library are made of
//
// The names of the classes come from the type information of the image; the names of their
// members are invented.

#ifndef VERSUS_UBI_CD_KEY_DATA_H
#define VERSUS_UBI_CD_KEY_DATA_H

#include "versus_stlport_containers.h"

// clData: the base of every piece of data.
class clData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Type {
        String = 1,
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

// clDataList: a list of data, which is itself a piece of data. Numbers travel as text.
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

    void AddText( const char* Text );
    void AddBytes( const void* Value, unsigned Size );
    void AddList( const clDataList& Value );
    void AddNumber( const unsigned long& Value );

    clData* GetData( unsigned Index ) const;
    bool GetList( clDataList& Value, unsigned Index ) const;
    bool GetLong( unsigned long& Value, unsigned Index ) const;
    bool GetShort( unsigned short& Value, unsigned Index ) const;
    bool GetByte( unsigned char& Value, unsigned Index ) const;
    bool GetBytes( void* Value, unsigned Size, unsigned Index ) const;
};

// clExtalloc_Override_Baseclass: a base that only sends new and delete to the allocator.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clExtalloc_Override_Baseclass()
    {
    }

    virtual ~clExtalloc_Override_Baseclass()
    {
    }
};

#endif
