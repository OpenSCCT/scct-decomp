// data_list.cpp -- clDataList, the list of data every ubi.com message is made of

#include "data_list.h"
#include "data_serialize.h"
#include "../lib/stlport/vector_members.h"
#include <stdio.h>
#include <string.h>

// clDataList::clDataList: a copy of another list, piece by piece.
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

// clDataList::Assign: copies every piece of data of another list, in place of what the list held.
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

// clDataList::AddFirst
void clDataList::AddFirst( const char* Text )
{
    clDataStr* Created = new clDataStr( Text );

    push_front( Created );
}

// clDataList::AddReference: adds a text that somebody else owns.
void clDataList::AddReference( const char* Value )
{
    clDataStrRef* Created = new clDataStrRef( Value );

    push_back( Created );
}

// clDataList::AddReference: adds a text that somebody else owns.
void clDataList::AddReference( clDataStr* Value )
{
    clDataRef* Created = new clDataRef( Value );

    push_back( Created );
}

// clDataList::AddReference: adds a block that somebody else owns.
void clDataList::AddReference( clDataBin* Value )
{
    clDataRef* Created = new clDataRef( Value );

    push_back( Created );
}

// clDataList::AddReference: adds a list that somebody else owns.
void clDataList::AddReference( clDataList* Value )
{
    clDataRef* Created = new clDataRef( Value );

    push_back( Created );
}

// clDataList::Add
void clDataList::Add( const clDataText& Text )
{
    clDataStr* Created = new clDataStr;

    *Created = Text;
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

// clDataList::Add: takes over a block.
void clDataList::Add( clDataBin* Value )
{
    push_back( Value );
}

// clDataList::Add: takes over a list.
void clDataList::Add( clDataList* Value )
{
    push_back( Value );
}

// clDataList::GetFirst
bool clDataList::GetFirst( clDataStr* Value ) const
{
    bool bFailed = false;
    const_iterator Position = begin();

    if ( Position != end() && (*Position)->GetKind() == String ) {
        *Value = *(clDataStr*)*Position;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetFirst
bool clDataList::GetFirst( clDataLong* Value ) const
{
    bool bFailed = false;
    const_iterator Position = begin();

    if ( Position != end() && (*Position)->GetKind() == Long ) {
        *Value = *(clDataLong*)*Position;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetFirst
bool clDataList::GetFirst( clDataBin* Value ) const
{
    bool bFailed = false;
    const_iterator Position = begin();

    if ( Position != end() && (*Position)->GetKind() == Binary ) {
        *Value = *(clDataBin*)*Position;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetFirst
bool clDataList::GetFirst( clDataList* Value ) const
{
    bool bFailed = false;
    const_iterator Position = begin();

    if ( Position != end() && (*Position)->GetKind() == List && Value != this ) {
        Value->Assign( *(clDataList*)*Position );
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetLast
bool clDataList::GetLast( clDataStr* Value ) const
{
    bool bFailed = false;
    const_iterator Position = end();

    if ( Position != begin() && (*--Position)->GetKind() == String ) {
        *Value = *(clDataStr*)*Position;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetLast
bool clDataList::GetLast( clDataLong* Value ) const
{
    bool bFailed = false;
    const_iterator Position = end();

    if ( Position != begin() && (*--Position)->GetKind() == Long ) {
        *Value = *(clDataLong*)*Position;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetLast
bool clDataList::GetLast( clDataBin* Value ) const
{
    bool bFailed = false;
    const_iterator Position = end();

    if ( Position != begin() && (*--Position)->GetKind() == Binary ) {
        *Value = *(clDataBin*)*Position;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetLast
bool clDataList::GetLast( clDataList* Value ) const
{
    bool bFailed = false;
    const_iterator Position = end();

    if ( Position != begin() && (*--Position)->GetKind() == List && Value != this ) {
        Value->Assign( *(clDataList*)*Position );
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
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

// clDataList::TakeText: hands the text over to the caller and leaves nothing in its place.
bool clDataList::TakeText( clDataStr** Value, unsigned Index )
{
    unsigned Total = Count();
    clDataStr* Item = 0;
    iterator Position;

    if ( Index < Total ) {
        Position = SlotAt( Index, Total );
        Item = (clDataStr*)*Position;
        if ( Item->GetKind() != String ) {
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

// clDataList::GetLong
bool clDataList::GetLong( clDataLong* Value, unsigned Index ) const
{
    clData* Item = At( Index );

    if ( !Item ) {
        return false;
    }
    if ( Item->GetKind() != Long ) {
        return false;
    }
    *Value = *(clDataLong*)Item;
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

// clDataList::TakeBinary: hands the block over to the caller and leaves nothing in its place.
bool clDataList::TakeBinary( clDataBin** Value, unsigned Index )
{
    unsigned Total = Count();
    clDataBin* Item = 0;
    iterator Position;

    if ( Index < Total ) {
        Position = SlotAt( Index, Total );
        Item = (clDataBin*)*Position;
        if ( Item->GetKind() != Binary ) {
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

// clDataList::First
clData* clDataList::First() const
{
    const_iterator Position = begin();

    if ( Position != end() ) {
        return *Position;
    }
    return 0;
}

// clDataList::Last
clData* clDataList::Last() const
{
    const_iterator Position = end();

    if ( Position != begin() ) {
        return *--Position;
    }
    return 0;
}

// clDataList::Find
clData* clDataList::Find( unsigned Index ) const
{
    return At( Index );
}

// clDataList::GetFirstData
bool clDataList::GetFirstData( clDataStr** Value ) const
{
    bool bFailed = false;
    clData* Item = First();

    if ( Item && Item->GetKind() == String ) {
        *Value = (clDataStr*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetFirstData
bool clDataList::GetFirstData( clDataLong** Value ) const
{
    bool bFailed = false;
    clData* Item = First();

    if ( Item && Item->GetKind() == Long ) {
        *Value = (clDataLong*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetFirstData
bool clDataList::GetFirstData( clDataBin** Value ) const
{
    bool bFailed = false;
    clData* Item = First();

    if ( Item && Item->GetKind() == Binary ) {
        *Value = (clDataBin*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetFirstData
bool clDataList::GetFirstData( clDataList** Value ) const
{
    bool bFailed = false;
    clData* Item = First();

    if ( Item && Item->GetKind() == List ) {
        *Value = (clDataList*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetLastData
bool clDataList::GetLastData( clDataStr** Value ) const
{
    bool bFailed = false;
    clData* Item = Last();

    if ( Item && Item->GetKind() == String ) {
        *Value = (clDataStr*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetLastData
bool clDataList::GetLastData( clDataBin** Value ) const
{
    bool bFailed = false;
    clData* Item = Last();

    if ( Item && Item->GetKind() == Binary ) {
        *Value = (clDataBin*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetLastData
bool clDataList::GetLastData( clDataList** Value ) const
{
    bool bFailed = false;
    clData* Item = Last();

    if ( Item && Item->GetKind() == List ) {
        *Value = (clDataList*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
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

// clDataList::GetBinaryData
bool clDataList::GetBinaryData( clDataBin** Value, unsigned Index ) const
{
    bool bFailed = false;
    clData* Item = Find( Index );

    if ( Item && Item->GetKind() == Binary ) {
        *Value = (clDataBin*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::GetListData
bool clDataList::GetListData( clDataList** Value, unsigned Index ) const
{
    bool bFailed = false;
    clData* Item = Find( Index );

    if ( Item && Item->GetKind() == List ) {
        *Value = (clDataList*)Item;
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataList::Remove: deletes the value at an index.
void clDataList::Remove( unsigned Index )
{
    if ( Index < size() ) {
        iterator Position = begin();

        for ( unsigned i = 0; i < Index; i++ ) {
            ++Position;
        }
        Erase( Position );
    }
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

// clDataBin::ByteSize
unsigned clDataBin::ByteSize() const
{
    return size();
}

// Included here, not above: the compiler counts what stands before the constructor of clDataList.
#include "text_numbers.h"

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

// The class names come from the type information; the other names are invented.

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
