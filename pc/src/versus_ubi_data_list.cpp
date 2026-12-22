// versus_ubi_data_list.cpp -- clDataList, the list of data every ubi.com message is made of
#include "versus_ubi_data_list.h"
#include <stdio.h>
#include <stdlib.h>

// clDataList::clDataList: copies every piece of data of another list.
clDataList::clDataList( const clDataList& Other )
    : clData( List )
{
    clData* Item = 0;

    for ( const_iterator Position = Other.begin(); Position != Other.end(); Position++ ) {
        switch ( ( *Position )->GetKind() ) {
        case String:
            Item = new clDataStr( *(const clDataStr*)*Position );
            break;
        case Binary:
            Item = new clDataBin( *(const clDataBin*)*Position );
            break;
        case List:
            Item = new clDataList( *(const clDataList*)*Position );
            break;
        case Long:
            Item = new clDataLong( *(const clDataLong*)*Position );
            break;
        case StringReference:
            Item = new clDataStrRef( *(const clDataStrRef*)*Position );
            break;
        case Reference:
            Item = new clDataRef( *(const clDataRef*)*Position );
            break;
        }
        if ( Item ) {
            push_back( Item );
        }
    }
}

// clDataList::Assign: the same, in place of what the list held.
void clDataList::Assign( const clDataList& Other )
{
    clData* Item = 0;
    const_iterator Position = Other.begin();

    if ( &Other != this ) {
        RemoveAll();
        for ( ; Position != Other.end(); Position++, Item = 0 ) {
            switch ( ( *Position )->GetKind() ) {
            case String:
                Item = new clDataStr( *(const clDataStr*)*Position );
                break;
            case Binary:
                Item = new clDataBin( *(const clDataBin*)*Position );
                break;
            case List:
                Item = new clDataList( *(const clDataList*)*Position );
                break;
            case Long:
                Item = new clDataLong( *(const clDataLong*)*Position );
                break;
            case StringReference:
                Item = new clDataStrRef( *(const clDataStrRef*)*Position );
                break;
            case Reference:
                Item = new clDataRef( *(const clDataRef*)*Position );
                break;
            }
            if ( Item ) {
                push_back( Item );
            }
        }
    }
}

// clDataList::FormatAll: writes the list and everything in it, one piece a line.
void clDataList::FormatAll( clDataText& Output, unsigned Indent ) const
{
    const clDataText Blank( Indent, ' ' );
    const_iterator Position = begin();

    Output << Blank << "[\n";
    for ( ; Position != end(); Position++ ) {
        ( *Position )->FormatAll( Output, Indent + 2 );
    }
    Output << Blank << "]\n";
}

// clDataList::Format: the same without the lists in the list.
void clDataList::Format( clDataText& Output, unsigned Indent ) const
{
    const clDataText Blank( Indent, ' ' );
    const_iterator Position = begin();

    Output << Blank << "[\n";
    for ( ; Position != end(); Position++ ) {
        if ( ( *Position )->GetKind() != List ) {
            ( *Position )->Format( Output, Indent + 2 );
        }
    }
    Output << Blank << "]\n";
}

// clDataList::AppendText
void clDataList::AppendText( clDataText& Output ) const
{
    const_iterator Position = begin();

    Output.push_back( '[' );
    for ( ; Position != end(); Position++ ) {
        ( *Position )->AppendText( Output );
    }
    Output.push_back( ']' );
}

// clDataList::Print
void clDataList::Print() const
{
    const_iterator Position = begin();

    printf( "[" );
    for ( ; Position != end(); Position++ ) {
        ( *Position )->Print();
    }
    printf( "]" );
}

// clDataList::ByteSize
unsigned clDataList::ByteSize() const
{
    unsigned Total = 0;

    for ( const_iterator Position = begin(); Position != end(); Position++ ) {
        Total += ( *Position )->ByteSize();
    }
    return Total;
}

// clDataList::Count
unsigned clDataList::Count() const
{
    return size();
}

// clDataList::Add
void clDataList::Add( const char* Text )
{
    clDataStr* Created = new clDataStr( Text );

    push_back( Created );
}

// clDataList::Add
void clDataList::Add( const char* Bytes, unsigned Size )
{
    clDataBin* Created = new clDataBin;

    Created->Set( Bytes, Size );
    push_back( Created );
}

// clDataList::Add
void clDataList::Add( const clDataBin& Value )
{
    clDataBin* Created = new clDataBin;

    *Created = Value;
    push_back( Created );
}

// clDataList::Add
void clDataList::Add( const clDataList& Value )
{
    clDataList* Created = new clDataList;

    Created->Assign( Value );
    push_back( Created );
}

// clDataList::Add
void clDataList::Add( const int& Value )
{
    char Text[32];

    sprintf( Text, "%d", Value );
    Add( Text );
}

// clDataList::GetText
bool clDataList::GetText( clDataStr* Value, unsigned Index ) const
{
    clData* Item = At( Index );

    if ( !Item ) {
        return false;
    }
    if ( Item->GetKind() != String ) {
        return false;
    }
    *Value = *(clDataStr*)Item;
    return true;
}

// clDataList::GetBinary
bool clDataList::GetBinary( clDataBin* Value, unsigned Index ) const
{
    clData* Item = At( Index );

    if ( !Item ) {
        return false;
    }
    if ( Item->GetKind() != Binary ) {
        return false;
    }
    *Value = *(clDataBin*)Item;
    return true;
}

// clDataList::GetBinary: the block itself, also through a reference to it.
bool clDataList::GetBinary( clDataBin** Value, unsigned Index ) const
{
    clData* Item = At( Index );

    if ( Item ) {
        if ( Item->GetKind() == Binary ) {
            *Value = (clDataBin*)Item;
            return true;
        }
        if ( Item->GetKind() == Reference ) {
            Item = ( (clDataRef*)Item )->Target;
            if ( Item->GetKind() == Binary ) {
                *Value = (clDataBin*)Item;
                return true;
            }
        }
    }
    return false;
}

// clDataList::GetList
bool clDataList::GetList( clDataList* Value, unsigned Index ) const
{
    clData* Item = At( Index );

    if ( !Item ) {
        return false;
    }
    if ( Item->GetKind() != List ) {
        return false;
    }
    Value->Assign( *(clDataList*)Item );
    return true;
}

// clDataList::GetList: the list itself, also through a reference to it.
bool clDataList::GetList( clDataList** Value, unsigned Index ) const
{
    clData* Item = At( Index );

    if ( Item ) {
        if ( Item->GetKind() == List ) {
            *Value = (clDataList*)Item;
            return true;
        }
        if ( Item->GetKind() == Reference ) {
            Item = ( (clDataRef*)Item )->Target;
            if ( Item->GetKind() == List ) {
                *Value = (clDataList*)Item;
                return true;
            }
        }
    }
    return false;
}

// clDataList::TakeList: hands the list over to the caller and leaves nothing in its place.
bool clDataList::TakeList( clDataList** Value, unsigned Index )
{
    unsigned Total = Count();
    clDataList* Item = 0;
    iterator Position;

    if ( Index < Total ) {
        Position = SlotAt( Index, Total );
        Item = (clDataList*)*Position;
        if ( Item->GetKind() != List ) {
            Item = 0;
        }
    }
    if ( !Item ) {
        return false;
    }
    if ( *Value ) {
        delete *Value;
    }
    *Value = Item;
    *Position = 0;
    return true;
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
bool clDataList::GetNumber( unsigned char* Value, unsigned Index ) const
{
    clDataStr Text;
    bool bFound = GetText( &Text, Index );

    if ( bFound ) {
        *Value = (unsigned char)atoi( Text.c_str() );
    }
    return bFound;
}

// clDataList::Find
clData* clDataList::Find( unsigned Index ) const
{
    return At( Index );
}

// clDataList::GetTextData
bool clDataList::GetTextData( clDataStr** Value, unsigned Index ) const
{
    bool bFailed = false;
    clData* Item = Find( Index );

    if ( Item && Item->GetKind() == String ) {
        *Value = (clDataStr*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}
