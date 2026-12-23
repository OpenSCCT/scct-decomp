// versus_ubi_data_values.cpp -- how the single values of the ubi.com library read as text, and
// the block of bytes
#include "versus_ubi_data_list.h"
#include <stdio.h>

// operator<<: adds a number, written as text.
inline clDataText& __stdcall operator<<( clDataText& Output, int Value )
{
    char Digits[32];

    sprintf( Digits, "%d", Value );
    Output.append( Digits );
    return Output;
}

inline clDataText& __stdcall operator<<( clDataText& Output, unsigned Value )
{
    char Digits[32];

    sprintf( Digits, "%u", Value );
    Output.append( Digits );
    return Output;
}

// operator<<: adds the text a piece of data refers to.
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

// clDataStr::AppendText
void clDataStr::AppendText( clDataText& Output ) const
{
    Output.push_back( '"' );
    Output << *this << "\" ";
}

// clDataStrRef::AppendText
void clDataStrRef::AppendText( clDataText& Output ) const
{
    Output.push_back( '"' );
    Output << *this << "\" ";
}

// clDataLong::AppendText
void clDataLong::AppendText( clDataText& Output ) const
{
    Output << " L" << *this << " ";
}

// clDataBin::Assign
void clDataBin::Assign( const _STL::vector<char, ExtAlloc::Allocator<char> >& Bytes )
{
    if ( &Bytes != this ) {
        typedef _STL::vector<char, ExtAlloc::Allocator<char> > Storage;

        Storage::operator=( Bytes );
    }
}

// clDataBin::AppendText: a block of one, two or four bytes as a number, a larger one by its size.
void clDataBin::AppendText( clDataText& Output ) const
{
    char OneByte;
    short TwoBytes;
    int FourBytes;

    switch ( size() ) {
    case 1:
        _STL::copy( begin(), begin() + 1, (char*)&OneByte );
        Output << " b" << (int)OneByte << " ";
        break;
    case 2:
        _STL::copy( begin(), begin() + 2, (char*)&TwoBytes );
        Output << " b" << (int)TwoBytes << " ";
        break;
    case 4:
        _STL::copy( begin(), begin() + 4, (char*)&FourBytes );
        Output << " b" << FourBytes << " ";
        break;
    default:
        Output << "... " << ByteSize() << " ...";
        break;
    }
}

// clDataBin::Print
void clDataBin::Print() const
{
    char OneByte;
    short TwoBytes;
    int FourBytes;

    switch ( size() ) {
    case 1:
        _STL::copy( begin(), begin() + 1, (char*)&OneByte );
        printf( " b%d ", OneByte );
        break;
    case 2:
        _STL::copy( begin(), begin() + 2, (char*)&TwoBytes );
        printf( " b%d ", TwoBytes );
        break;
    case 4:
        _STL::copy( begin(), begin() + 4, (char*)&FourBytes );
        printf( " b%d ", FourBytes );
        break;
    default:
        printf( "... %d ...", size() );
        break;
    }
}

// clDataBin::Set
void clDataBin::Set( const void* Source, unsigned Size )
{
    clear();

    const char* First = (const char*)Source;
    const char* Last = First + Size;

    for ( const char* Byte = First; Byte != Last; Byte++ ) {
        push_back( *Byte );
    }
}

// clDataBin::Get: false, with the size needed, when the target is too small.
bool clDataBin::Get( unsigned char* Target, unsigned* Size ) const
{
    if ( ByteSize() > *Size ) {
        *Size = ByteSize();
        return false;
    }
    _STL::copy( begin(), end(), Target );
    *Size = ByteSize();
    return true;
}
