// versus_cldata.cpp -- ubi.com data printing, sizing and reference dispatch
#include "versus_ubi_data_serialize.h"
#include <stdio.h>
#include <string.h>

// clDataLong::ByteSize
unsigned clDataLong::ByteSize() const
{
    return sizeof( HostValue );
}

// clDataLong::FormatAll
void clDataLong::FormatAll( clDataText& Output, unsigned Indent ) const
{
    Format( Output, Indent );
}

// clDataStrRef::Print
void clDataStrRef::Print() const
{
    printf( "\"%s\" ", Text );
}

// clDataStrRef::ByteSize
unsigned clDataStrRef::ByteSize() const
{
    return strlen( Text );
}

// clDataLong::Print
void clDataLong::Print() const
{
    printf( " L%d ", HostValue );
}

// clDataRef::Format
void clDataRef::Format( clDataText& Output, unsigned Indent ) const
{
    Target->Format( Output, Indent );
}

// clDataRef::FormatAll
void clDataRef::FormatAll( clDataText& Output, unsigned Indent ) const
{
    Target->FormatAll( Output, Indent );
}

// clDataRef::Print
void clDataRef::Print() const
{
    Target->Print();
}

// clDataRef::AppendText
void clDataRef::AppendText( clDataText& Output ) const
{
    Target->AppendText( Output );
}

// clDataRef::ByteSize
unsigned clDataRef::ByteSize() const
{
    return Target->ByteSize();
}

// clDataSerialize::clDataSerialize
clDataSerialize::clDataSerialize()
{
}
