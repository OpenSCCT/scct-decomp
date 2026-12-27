// config_file.h -- the settings file of the ubi.com library: sections of named values

#ifndef CAMPAIGN_UBI_CONFIG_FILE_H
#define CAMPAIGN_UBI_CONFIG_FILE_H

#include <stdio.h>

#include "config_stl.h"
#include "empty_text.h"
#include "pointer_map.h"

// The class names and their bases come from the type information of the image. The names of
// their members, and of what the functions do, are invented.
void* __stdcall UbiReallocate( void* Memory, size_t Size ) throw();

// clElement: a value, and where it stood among the values of its section.
class clElement : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clElement( const char* Text, int InIndex )
        : Value( Text )
    {
        Index = InIndex;
    }

    ~clElement()
    {
    }

    clDataText Value;
    int Index;
};

// clSection: the values under one heading.
class clSection : public clPointerMap<clDataText, clElement*> {
public:
    clSection( const char* InName, int InIndex );

    virtual ~clSection()
    {
    }

    bool GetText( const char* Key, const char* Default, char* Text, int Size );
    const char* GetText( const char* Key, const char* Default );
    int GetNumber( const char* Key, int Default );
    void Set( const char* Key, const char* Value );
    void Set( const char* Key, int Value );
    void Remove( const char* Key );
    bool Contains( const char* Key );
    void Write( FILE* File );

    int Index;
    int Count;
    char Name[128];
};

// clConfigFile: the sections of a file, read from its text.
class clConfigFile : public clPointerMap<clDataText, clSection*> {
public:
    clConfigFile();
    clConfigFile( const char** Text );
    clConfigFile( const char* FileName );

    virtual ~clConfigFile()
    {
    }

    bool GetText( const char* Section, const char* Key, const char* Default, char* Text, int Size );
    const char* GetText( const char* Section, const char* Key, const char* Default );
    int GetNumber( const char* Section, const char* Key, int Default );
    void Set( const char* Section, const char* Key, int Value );
    void Remove( const char* Section );
    void Remove( const char* Section, const char* Key );
    bool Contains( const char* Section );
    bool Contains( const char* Section, const char* Key );
    void Write( const char* FileName );

private:
    char* ReadLine( char** Line, const char* Text );
    char* ReadLine( char** Line, FILE* File );
    bool ParseSection( const char* Line, char* Name );
    bool ParseEntry( const char* Line, char* Key, char* Value );
    void Set( const char* Section, const char* Key, const char* Value );

    int Count;
    __int64 Position;
};

// The configuration in use. The name is invented.
extern clConfigFile* ConfigFile;

#endif
