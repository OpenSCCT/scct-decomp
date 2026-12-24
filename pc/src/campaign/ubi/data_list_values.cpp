// data_list_values.cpp -- how clDataList takes and hands out plain numbers, texts and bytes

#include "data_list.h"
#include "data_serialize.h"
#include "elapsed_clock.h"
#include "network_order.h"
#include "../core/windows_sockets.h"
#include "../lib/stlport/vector_members.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// PrintData: prints the list that a block of bytes holds, for debugging.
void __stdcall PrintData( const void* Bytes, unsigned Size )
{
    clDataBin Block;
    clDataSerialize Serializer;
    clDataList Values;

    Block.Set( Bytes, Size );
    Serializer.Load( &Block, &Values );
    Values.Print();
    printf( "\n" );
}

// GetElapsedTime: the time since the last call, in seconds and microseconds.
void __stdcall GetElapsedTime( timeval* Time )
{
    int Milliseconds = GetElapsedMilliseconds();

    Time->tv_sec = Milliseconds / 1000;
    Time->tv_usec = Milliseconds % 1000 * 1000;
}

// clDataList::Add
void clDataList::Add( const unsigned& Value )
{
    char Text[32];

    sprintf( Text, "%d", Value );
    Add( Text );
}

// clDataList::AddFirst
void clDataList::AddFirst( const unsigned& Value )
{
    char Text[32];

    sprintf( Text, "%d", Value );
    AddFirst( Text );
}

// clDataList::Add
void clDataList::Add( const int& Value )
{
    char Text[32];

    sprintf( Text, "%d", Value );
    Add( Text );
}

// clDataList::AddFirst
void clDataList::AddFirst( const int& Value )
{
    char Text[32];

    sprintf( Text, "%d", Value );
    AddFirst( Text );
}

// clDataList::AddNetworkNumber: adds a number as four bytes in the order of the network.
void clDataList::AddNetworkNumber( const unsigned long& Value )
{
    unsigned long NetworkValue = htonl( Value );

    Add( (const char*)&NetworkValue, sizeof( NetworkValue ) );
}

// clDataList::AddLong
void clDataList::AddLong( const unsigned long& Value )
{
    clDataLong* Created = new clDataLong;

    Created->SetNetworkValue( Value );
    push_back( Created );
}

// clDataList::GetText
bool clDataList::GetText( char* Value, unsigned Index ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        strcpy( Value, Text.c_str() );
    }
    return bFound;
}

// CopyText: copies a text into a buffer and closes it; false when the text had to be cut.
inline bool CopyText( char* Target, const char* Source, unsigned Size )
{
    strncpy( Target, Source, Size );
    if ( Target[Size - 1] != '\0' ) {
        Target[Size - 1] = '\0';
        return false;
    }
    return true;
}

// clDataList::GetText: false also when the text had to be cut to fit.
bool clDataList::GetText( char* Value, unsigned Index, unsigned Size ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        return CopyText( Value, Text.c_str(), Size );
    }
    return false;
}

// clDataList::GetNumber
bool clDataList::GetNumber( int* Value, unsigned Index ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        *Value = atoi( Text.c_str() );
    }
    return bFound;
}

// clDataList::GetNumber
bool clDataList::GetNumber( unsigned* Value, unsigned Index ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        *Value = atoi( Text.c_str() );
    }
    return bFound;
}

// clDataList::GetNumber
bool clDataList::GetNumber( short* Value, unsigned Index ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        *Value = (short)atoi( Text.c_str() );
    }
    return bFound;
}

// clDataList::GetNumber
bool clDataList::GetNumber( unsigned short* Value, unsigned Index ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        *Value = (unsigned short)atoi( Text.c_str() );
    }
    return bFound;
}

// clDataList::GetNumber
bool clDataList::GetNumber( char* Value, unsigned Index ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        *Value = (char)atoi( Text.c_str() );
    }
    return bFound;
}

// clDataList::GetNumber
bool clDataList::GetNumber( unsigned char* Value, unsigned Index ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        *Value = (unsigned char)atoi( Text.c_str() );
    }
    return bFound;
}

// clDataList::GetLong
bool clDataList::GetLong( unsigned long* Value, unsigned Index ) const
{
    clDataLong Number;
    bool bFound = GetLong( &Number, Index );

    *Value = Number.HostValue;
    return bFound;
}

// clDataList::GetNetworkNumber: reads what AddNetworkNumber wrote.
// BUG: it hands GetBytes the index as the size and the size as the index. Nothing calls it.
bool clDataList::GetNetworkNumber( unsigned long* Value, unsigned Index ) const
{
    unsigned long NetworkValue;
    bool bFound = GetBytes( &NetworkValue, Index, sizeof( NetworkValue ) );

    if ( bFound ) {
        *Value = ntohl( NetworkValue );
    }
    return bFound;
}

// clDataList::GetBytes: only a block of exactly the size asked for will do.
bool clDataList::GetBytes( void* Value, unsigned Size, unsigned Index ) const
{
    clDataBin Block;
    bool bFound = GetBinary( &Block, Index );

    if ( bFound ) {
        bFound &= Size == Block.size();
        if ( bFound ) {
            _STL::__copy_trivial( Block.begin(), Block.end(), Value );
        }
    }
    return bFound;
}

// clDataList::CopyBytes: copies a block of at most Size bytes and fills the rest with zeros.
bool clDataList::CopyBytes( void* Value, unsigned Index, unsigned Size ) const
{
    clDataBin Block;
    bool bFound = GetBinary( &Block, Index );

    if ( bFound ) {
        bFound &= Block.size() <= Size;
    }

    unsigned Length = Size < Block.size() ? Size : Block.size();

    memset( Value, 0, Size );
    if ( bFound ) {
        _STL::__copy_trivial( Block.begin(), Block.begin() + Length, Value );
    }
    return bFound;
}

// clDataList::Serialize
bool clDataList::Serialize( char* Target, unsigned* Size ) const
{
    if ( Size != 0 ) {
        clDataBin Bytes;
        clDataSerialize Serializer;

        if ( !Serializer.Save( this, &Bytes ) ) {
            *Size = 0;
            return false;
        }

        unsigned Needed = Bytes.size();

        if ( Target == 0 || *Size < Needed ) {
            *Size = Needed;
            return false;
        }
        if ( !Bytes.Get( (unsigned char*)Target, &Needed ) ) {
            *Size = 0;
            return false;
        }
        *Size = Needed;
        return true;
    }
    return false;
}

// clDataList::Deserialize
bool clDataList::Deserialize( const char* Source, unsigned Size )
{
    if ( Source == 0 ) {
        return false;
    }

    clDataBin Bytes;

    Bytes.Set( Source, Size );

    clDataSerialize Serializer;

    return Serializer.Load( &Bytes, this );
}
