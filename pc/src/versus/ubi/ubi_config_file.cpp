// ubi_config_file.cpp -- the settings file of the ubi.com library: its sections and the
// reader of its text

#include "config_file.h"

#include <stdlib.h>
#include "../service/ubi_empty_text.h"
#include <stdio.h>

// The class name comes from the type information of the image; the other names are invented.

// OpenConfiguration: reads a configuration text in place of the one in use.
bool __stdcall OpenConfiguration( const char** Text )
{
    delete ConfigFile;
    ConfigFile = new clConfigFile( Text );
    return ConfigFile != 0;
}

// ReadServerAddress: formats the address and port key names of one server kind and index, then reads both
// values. Returns false when no configuration is loaded or the address is missing.
bool __stdcall ReadServerAddress(int Kind, int Index, char *Address, unsigned short *Port)
{
    char AddressKey[129];
    char PortKey[129];

    if (ConfigFile == 0) {
        return false;
    }
    memset(AddressKey, 0, sizeof(AddressKey));
    memset(PortKey, 0, sizeof(PortKey));
    *Port = 0;
    switch (Kind) {
    case 0:
        _snprintf(AddressKey, 128, "RouterIP%d", Index);
        _snprintf(PortKey, 128, "RouterPort%d", Index);
        break;
    case 1:
        _snprintf(AddressKey, 128, "CDKeyServerIP%d", Index);
        _snprintf(PortKey, 128, "CDKeyServerPort%d", Index);
        break;
    case 2:
        _snprintf(AddressKey, 128, "ProxyIP%d", Index);
        _snprintf(PortKey, 128, "ProxyPort%d", Index);
        break;
    case 3:
        _snprintf(AddressKey, 128, "NATServerIP%d", Index);
        _snprintf(PortKey, 128, "NATServerPort%d", Index);
        break;
    case 4:
        _snprintf(AddressKey, 128, "IRCIP%d", Index);
        _snprintf(PortKey, 128, "IRCPort%d", Index);
        break;
    default:
        return false;
    }
    if (!ConfigFile->GetText("Servers", AddressKey, GUbiEmptyText, Address, 129)) {
        return false;
    }
    *Port = ConfigFile->GetNumber("Servers", PortKey, 0);
    return true;
}

// CloseConfiguration
void CloseConfiguration()
{
    if ( ConfigFile != 0 ) {
        delete ConfigFile;
        ConfigFile = 0;
    }
}

enum {
    FirstLineSize = 64
};

// clSection::clSection
clSection::clSection( const char* InName, int InIndex )
{
    strcpy( Name, InName );
    Count = 0;
    Index = InIndex;
}

// CopyText: copies a text and ends it when it fills the whole buffer.
inline void CopyText( char* Text, const char* Source, int Size )
{
    strncpy( Text, Source, Size );
    if ( Text[Size - 1] ) {
        Text[Size - 1] = 0;
    }
}

// clSection::GetText: the text of a value, or the default when it is not there.
bool clSection::GetText( const char* Key, const char* Default, char* Text, int Size )
{
    iterator Found = find( Key );

    if ( Found != end() ) {
        CopyText( Text, ( *Found ).second->Value.c_str(), Size );
        return true;
    }
    CopyText( Text, Default, Size );
    return false;
}

// clSection::GetNumber: the same for a number; an empty text counts as not there.
int clSection::GetNumber( const char* Key, int Default )
{
    iterator Found = find( Key );

    if ( Found != end() && ( *Found ).second->Value.size() != 0 ) {
        return atoi( ( *Found ).second->Value.c_str() );
    }
    return Default;
}

// clSection::Set: changes a value, or adds it at the end.
void clSection::Set( const char* Key, const char* Value )
{
    iterator Found = find( Key );

    if ( Found == end() ) {
        clElement* Created = new clElement( Value, Count );

        Count++;
        ( *this )[Key] = Created;
    } else {
        ( *Found ).second->Value = Value;
    }
}

// clConfigFile::clConfigFile: reads every section and every value of a text.
clConfigFile::clConfigFile( const char** Text )
{
    char Section[128];
    char Key[128];
    char Value[1024];
    char* Line;

    Count = 0;
    strcpy( Section, GUbiEmptyText );
    Position = 0;
    while ( ReadLine( &Line, *Text ) ) {
        if ( *Line != '#' ) {
            if ( ParseSection( Line, Value ) ) {
                clSection* Created = new clSection( Value, Count );

                Count++;
                ( *this )[Value] = Created;
                strcpy( Section, Value );
            } else if ( ParseEntry( Line, Key, Value ) ) {
                if ( strcmp( Section, GUbiEmptyText ) != 0 ) {
                    Set( Section, Key, Value );
                }
            }
        }
        UbiRelease( Line );
    }
}

// clConfigFile::ReadLine: copies the next line into new storage; none at the end of the text.
char* clConfigFile::ReadLine( char** Line, const char* Text )
{
    int Size = FirstLineSize;
    int Length = 0;

    *Line = (char*)UbiAllocate( Size );
    do {
        if ( Text[Position] == 0 ) {
            break;
        }
        if ( Text[Position] == '\n' ) {
            Position++;
            ( *Line )[Length] = 0;
            return *Line;
        }
        ( *Line )[Length] = Text[Position];
        Position++;
        Length++;
        if ( Length == Size ) {
            Size *= 2;
            *Line = (char*)UbiReallocate( *Line, Size );
        }
    } while ( true );
    ( *Line )[Length] = 0;
    if ( Length == 0 ) {
        return 0;
    }
    return *Line;
}

// clConfigFile::GetText: the text of a value, or the default when the section is not there.
bool clConfigFile::GetText(
    const char* Section, const char* Key, const char* Default, char* Text, int Size )
{
    iterator Found = find( Section );

    if ( Found != end() ) {
        return ( *Found ).second->GetText( Key, Default, Text, Size );
    }
    strncpy( Text, Default, Size );
    if ( Text[Size - 1] ) {
        Text[Size - 1] = 0;
    }
    return false;
}

// clConfigFile::GetNumber: the same for a number.
int clConfigFile::GetNumber( const char* Section, const char* Key, int Default )
{
    iterator Found = find( Section );

    if ( Found != end() ) {
        return ( *Found ).second->GetNumber( Key, Default );
    }
    return Default;
}

// clConfigFile::Set: puts a value in a section, which is made when it is not there.
void clConfigFile::Set( const char* Section, const char* Key, const char* Value )
{
    iterator Found = find( Section );

    if ( Found != end() ) {
        ( *Found ).second->Set( Key, Value );
    } else {
        clSection* Created = new clSection( Section, Count );

        Count++;
        Created->Set( Key, Value );
        ( *this )[Section] = Created;
    }
}

// clConfigFile::ParseSection: takes the name out of a line such as "[Name]".
bool clConfigFile::ParseSection( const char* Line, char* Name )
{
    int i = 0;
    int Length = 0;
    char Next;

    while ( ( Next = Line[i] ) == '\t' || Next == ' ' ) {
        i++;
    }
    if ( Next == '[' ) {
        i++;
        do {
            if ( Line[i] == 0 ) {
                break;
            }
            if ( Line[i] == ']' ) {
                Name[Length] = 0;
                return true;
            }
            Name[Length++] = Line[i++];
        } while ( true );
        strcpy( Name, GUbiEmptyText );
    }
    return false;
}

// clConfigFile::ParseEntry: takes a line such as "Key=Value" apart, without blanks at its end.
bool clConfigFile::ParseEntry( const char* Line, char* Key, char* Value )
{
    int i = 0;
    int Length = 0;
    int BlankStart = -1;

    do {
        if ( Line[i] == '=' ) {
            Key[i] = 0;
            i++;
            break;
        }
        if ( Line[i] == 0 ) {
            strcpy( Key, GUbiEmptyText );
            strcpy( Value, GUbiEmptyText );
            return false;
        }
        Key[i] = Line[i];
        i++;
    } while ( true );
    do {
        switch ( Line[i] ) {
        case '\t':
        case ' ':
            Value[Length] = Line[i];
            Length++;
            if ( BlankStart == -1 ) {
                BlankStart = i;
            }
            break;
        default:
            Value[Length] = Line[i];
            Length++;
            BlankStart = -1;
            break;
        case 0:
        case '\n':
        case '\r':
            if ( BlankStart == -1 ) {
                Value[Length] = 0;
            } else {
                Value[BlankStart] = 0;
            }
            return true;
        }
        i++;
    } while ( true );
}

// clElement::~clElement
clElement::~clElement()
{
}
