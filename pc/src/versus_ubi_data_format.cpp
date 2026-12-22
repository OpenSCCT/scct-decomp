// versus_ubi_data_format.cpp -- how the ubi.com library writes a text and a number for a log
//
// The class names come from the type information; the other names are invented.

#include "versus_ubi_format_text.h"
#include <stdio.h>

inline clDataText& __stdcall operator<<( clDataText& Output, const clDataText& Text )
{
    Output.append( Text );
    return Output;
}

inline clDataText& __stdcall operator<<( clDataText& Output, const char* Text )
{
    Output.append( Text );
    return Output;
}

inline clDataText& __stdcall operator<<( clDataText& Output, const clDataStrRef& Value )
{
    Output.append( Value.Text );
    return Output;
}

inline clDataText& __stdcall operator<<( clDataText& Output, const clDataLong& Value )
{
    char Digits[32];

    sprintf( Digits, "%d", Value.HostValue );
    Output.append( Digits );
    return Output;
}

// clDataStr::Format: writes the text with its mark, after Indent spaces.
void clDataStr::Format( clDataText& Output, unsigned Indent ) const
{
    const clDataText Blank( Indent, ' ' );

    Output << Blank << "String->{" << *this << "}\n";
}

// operator<<: adds the text itself.
clDataText& __stdcall operator<<( clDataText& Output, const clDataStr& Value )
{
    Output.append( Value.c_str() );
    return Output;
}

// clDataStrRef::Format
void clDataStrRef::Format( clDataText& Output, unsigned Indent ) const
{
    const clDataText Blank( Indent, ' ' );

    Output << Blank << "StringRef->{" << *this << "}\n";
}

// clDataLong::Format
void clDataLong::Format( clDataText& Output, unsigned Indent ) const
{
    const clDataText Blank( Indent, ' ' );

    Output << Blank << "Long->{" << *this << "}\n";
}
