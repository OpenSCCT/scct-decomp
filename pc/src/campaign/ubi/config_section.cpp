// config_section.cpp -- changes to a section of the ubi.com library's settings file

#include "config_file.h"

#include <string.h>

// The class names come from the type information of the image; the other names are invented.

// clSection::Set: changes a number, or adds it at the end.
void clSection::Set( const char* Key, int Value )
{
    char Text[32];

    sprintf( Text, "%d", Value );

    iterator Found = find( Key );

    if ( Found == end() ) {
        clElement* Created = new clElement( Text, Count );

        Count++;
        ( *this )[Key] = Created;
    } else {
        ( *Found ).second->Value = Text;
    }
}

// clSection::Remove
void clSection::Remove( const char* Key )
{
    iterator Found = find( Key );

    if ( Found != end() ) {
        Erase( Found );
    }
}

// clSection::Contains
bool clSection::Contains( const char* Key )
{
    return find( Key ) != end();
}

// clSection::Write: writes the heading and the values in the order they were added in.
void clSection::Write( FILE* File )
{
    fprintf( File, "[%s]\n", Name );

    ExtAlloc::map<int, clDataText> Lines;

    for ( iterator Position = begin(); Position != end(); ++Position ) {
        Lines.insert( ExtAlloc::map<int, clDataText>::value_type( ( *Position ).second->Index,
            ( *Position ).first + '=' + ( *Position ).second->Value + '\n' ) );
    }
    ExtAlloc::map<int, clDataText>::iterator Line;

    for ( Line = Lines.begin(); Line != Lines.end(); ++Line ) {
        fprintf( File, "%s", ( *Line ).second.c_str() );
    }
    fprintf( File, "\n" );
}
