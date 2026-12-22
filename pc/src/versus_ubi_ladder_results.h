// versus_ubi_ladder_results.h -- the answer to a ladder request of the ubi.com service

#ifndef VERSUS_UBI_LADDER_RESULTS_H
#define VERSUS_UBI_LADDER_RESULTS_H

#include "versus_ubi_text_stl.h"

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clText;

// The base that gives a library class the library's new and delete, and the forms the
// containers build their elements with. The class names here are in the program's type
// information; the names of the members are invented.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    static void* __stdcall operator new( size_t Size )
    {
        return UbiAllocate( Size );
    }

    static void* __stdcall operator new( size_t, void* Where )
    {
        return Where;
    }

    static void __stdcall operator delete( void* Memory )
    {
        UbiRelease( Memory );
    }

    static void __stdcall operator delete( void*, void* )
    {
    }

    virtual ~clExtalloc_Override_Baseclass()
    {
    }
};

// clData, clPointerList and clDataList: what every message of the service is made of. Their
// members are defined in versus_ubi_data.h; here only their shapes are needed.
class clData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Type {
        String = 1,
        Binary = 2,
        List = 3
    };

    clData( Type InType );
    virtual ~clData();

private:
    Type DataType;
};

template <class T>
class clPointerListStorage {
public:
    void* Header;
};

template <class T>
class clPointerListBase
    : public clPointerListStorage<T>, public virtual ExtAlloc::OverrideAllocOperators {
};

template <class T>
class clPointerList : public clPointerListBase<T> {
public:
    clPointerList();
    virtual ~clPointerList();
};

class clDataList : public clData, public clPointerList<clData*> {
public:
    clDataList()
        : clData( List )
    {
    }

    virtual ~clDataList();

    // The value at an index: false when there is none or it is of another type.
    bool GetByte( unsigned char* Value, unsigned int Index ) const;
    bool GetNumber( int* Value, unsigned int Index ) const;
    bool GetText( char* Value, unsigned int Index, unsigned int Size ) const;
    bool GetList( clDataList* Value, unsigned int Index ) const;
};


class CLadderResults : public clExtalloc_Override_Baseclass {
public:
    // The values the members give back.
    enum Result {
        Done = 0,
        BadMessage = 1,
        NameTaken = 2,
        WrongCount = 3,
        NotANumber = 4,
        NoEntry = 5,
        NoSuchName = 6,
        Failed = 7
    };

    // One line of the ladder: values by name.
    class CLadderEntry : public clExtalloc_Override_Baseclass {
    public:
        CLadderEntry()
        {
        }

        int AddProperty( const clText& Name, const clText& Value );
        int GetNumber( const clText& Name, int* Value );
        int GetText( const clText& Name, clText& Value );

        ExtAlloc::map<clText, clText> Properties;
    };

    CLadderResults( int In8, int InC );

    static int Create( clDataList& Message, CLadderResults** Results );

    int AddProperty( const clText& Name, const clText& Value );
    int AddEntry( const ExtAlloc::vector<clText>& Values );
    int Count() const;
    int Seek( unsigned int Index );
    int Next();
    int GetNumber( const clText& Name, int* Value );
    int GetText( const clText& Name, clText& Value );

    int unk_8;
    int unk_c;
    ExtAlloc::map<clText, clText> Properties;
    ExtAlloc::vector<CLadderEntry> Entries;
    ExtAlloc::vector<clText> Names;
    CLadderEntry* Current;
};

#endif
