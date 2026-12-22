// versus_ubi_config_file.h -- the settings file of the ubi.com library: sections of named values

#ifndef VERSUS_UBI_CONFIG_FILE_H
#define VERSUS_UBI_CONFIG_FILE_H

#include "versus_ubi_config_stl.h"

// The class names and their bases come from the type information of the image. The names of
// their members, and of what the functions do, are invented.
typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

void* __stdcall UbiReallocate( void* Memory, size_t Size ) throw();

// clPointerMap: a map from a key to an object it owns.
template <class K, class T>
class clPointerMap : public ExtAlloc::map<K, T> {
public:
    typedef typename _STL::map<K, T, _STL::less<K>,
        ExtAlloc::Allocator<_STL::pair<const K, T> > >::iterator iterator;

    clPointerMap()
    {
    }

    virtual ~clPointerMap()
    {
        RemoveAll();
    }

    virtual void RemoveAll();
    virtual iterator Erase( iterator Position );
    virtual int Erase( iterator First, iterator Last );
    virtual void Erase( K Key );
};

// clPointerMap::RemoveAll: deletes every object and empties the map.
template <class K, class T>
void clPointerMap<K, T>::RemoveAll()
{
    Erase( begin(), end() );
}

// clPointerMap::Erase: deletes one object, unlinks its element and gives the one behind it.
template <class K, class T>
_STL::_Rb_tree_iterator<_STL::pair<const K, T> > clPointerMap<K, T>::Erase( iterator Position )
{
    if ( Position != end() ) {
        delete ( *Position ).second;
        ( *Position ).second = 0;
        erase( Position++ );
    }
    return Position;
}

// clPointerMap::Erase: the same for the element with a key.
template <class K, class T>
void clPointerMap<K, T>::Erase( K Key )
{
    Erase( find( Key ) );
}

// clElement: a value, and where it stood among the values of its section.
class clElement : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clElement( const char* Text, int InIndex )
        : Value( Text )
    {
        Index = InIndex;
    }

    ~clElement();

    clDataText Value;
    int Index;
};

// clSection: the values under one heading.
class clSection : public clPointerMap<clDataText, clElement*> {
public:
    clSection( const char* InName, int InIndex );

    bool GetText( const char* Key, const char* Default, char* Text, int Size );
    int GetNumber( const char* Key, int Default );
    void Set( const char* Key, const char* Value );

    int Index;
    int Count;
    char Name[128];
};

// clConfigFile: the sections of a file, read from its text.
class clConfigFile : public clPointerMap<clDataText, clSection*> {
public:
    clConfigFile( const char** Text );

    bool GetText( const char* Section, const char* Key, const char* Default, char* Text, int Size );
    int GetNumber( const char* Section, const char* Key, int Default );

private:
    char* ReadLine( char** Line, const char* Text );
    bool ParseSection( const char* Line, char* Name );
    bool ParseEntry( const char* Line, char* Key, char* Value );
    void Set( const char* Section, const char* Key, const char* Value );

    int Count;
    __int64 Position;
};

// The empty text of the library.
extern char EmptyText[];

#endif
