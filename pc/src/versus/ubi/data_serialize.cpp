// data_serialize.cpp -- how the ubi.com library writes a list of data as bytes and
// reads it back

#include "data_list.h"
#include "data_serialize.h"

extern "C" __declspec(dllimport) unsigned long __stdcall ntohl( unsigned long Value );

// clDataSerialize::LoadBinary
bool clDataSerialize::LoadBinary( const clDataBin* Source, const char** Position,
    clDataList* Target )
{
    bool bFailed = false;
    const char* Current = *Position;
    const char* Last = Source->end();
    clDataBin* Value = new clDataBin;

    if ( Current != Last && Current + 1 != Last ) {
        char SizeBytes[4];

        SizeBytes[0] = *Current++;
        SizeBytes[1] = *Current++;
        SizeBytes[2] = *Current++;
        SizeBytes[3] = *Current++;

        unsigned long Size = ntohl( *(unsigned long*)SizeBytes );

        if ( (size_t)( Last - Current ) >= Size && Size <= (size_t)-1 ) {
            *Position = Current;
            Current += Size;
            Value->insert( Value->begin(), *Position, Current );
        } else {
            bFailed = true;
        }
    } else {
        bFailed = true;
    }
    Target->push_back( Value );
    *Position = Current;
    return bFailed ? false : true;
}

extern "C" __declspec(dllimport) unsigned long __stdcall htonl( unsigned long Value );

// clDataSerialize::Load
bool clDataSerialize::Load( const clDataBin* Source, clDataList* Target )
{
    bool bFailed = false;

    Target->RemoveAll();

    const char* Position = Source->begin();
    const char* Last = Source->end();

    while ( !bFailed && Position != Last ) {
        char Mark = *Position++;

        switch ( Mark ) {
        case ListBegin:
            bFailed = !LoadList( Source, &Position, Target );
            break;
        case TextMark:
            bFailed = !LoadText( Source, &Position, Target );
            break;
        case LongMark:
            bFailed = !LoadLong( Source, &Position, Target );
            break;
        case BinaryMark:
            bFailed = !LoadBinary( Source, &Position, Target );
            break;
        default:
            bFailed = true;
            break;
        }
    }
    return bFailed ? false : true;
}

// clDataSerialize::LoadList
bool clDataSerialize::LoadList( const clDataBin* Source, const char** Position,
    clDataList* Target )
{
    bool bFailed = false;
    const char* Last = Source->end();
    clDataList* List = new clDataList;

    while ( !bFailed && *Position != Last ) {
        char Mark = *( *Position )++;

        switch ( Mark ) {
        case ListBegin:
            bFailed = !LoadList( Source, Position, List );
            continue;
        case TextMark:
            bFailed = !LoadText( Source, Position, List );
            continue;
        case LongMark:
            bFailed = !LoadLong( Source, Position, List );
            continue;
        case BinaryMark:
            bFailed = !LoadBinary( Source, Position, List );
            continue;
        case ListEnd:
            break;
        default:
            bFailed = true;
            continue;
        }
        break;
    }
    Target->push_back( List );
    return bFailed ? false : true;
}

// clDataSerialize::LoadLong
bool clDataSerialize::LoadLong( const clDataBin* Source, const char** Position,
    clDataList* Target )
{
    const char* Current = *Position;
    const char* Last = Source->end();
    bool bFailed = false;
    clDataLong* Value = new clDataLong;

    if ( Current != Last && Current + 1 != Last && (size_t)( Last - Current ) >= 4 ) {
        unsigned long Number = *(const unsigned long*)Current;

        Current += 4;
        Value->SetNetworkValue( Number );
    } else {
        bFailed = true;
    }
    Target->push_back( Value );
    *Position = Current;
    return bFailed ? false : true;
}

// clDataSerialize::Save
bool clDataSerialize::Save( const clDataList* List, clDataBin* Target )
{
    Target->clear();
    return SaveList( List, Target );
}

// clDataSerialize::SaveText
bool clDataSerialize::SaveText( const clDataStr* Value, clDataBin* Target )
{
    Target->push_back( TextMark );
    Target->insert( Target->end(), Value->begin(), Value->end() );
    Target->push_back( '\0' );
    return true;
}

// clDataSerialize::SaveTextReference
bool clDataSerialize::SaveTextReference( const clDataStrRef* Value, clDataBin* Target )
{
    Target->push_back( TextMark );

    const char* Last = Value->Text + Value->ByteSize() + 1;

    for ( const char* Letter = Value->Text; Letter != Last; Letter++ ) {
        Target->push_back( *Letter );
    }
    return true;
}

// clDataSerialize::SaveLong
bool clDataSerialize::SaveLong( const clDataLong* Value, clDataBin* Target )
{
    Target->push_back( LongMark );
    for ( unsigned i = 0; i < 4; i++ ) {
        Target->push_back( Value->GetByte( i ) );
    }
    return true;
}

// clDataSerialize::SaveBinary
bool clDataSerialize::SaveBinary( const clDataBin* Value, clDataBin* Target )
{
    bool bFailed = false;

    if ( Value->size() <= (size_t)-1 ) {
        unsigned long Size = htonl( Value->ByteSize() );

        Target->push_back( BinaryMark );
        Target->push_back( ( (const unsigned char*)&Size )[0] );
        Target->push_back( ( (const unsigned char*)&Size )[1] );
        Target->push_back( ( (const unsigned char*)&Size )[2] );
        Target->push_back( ( (const unsigned char*)&Size )[3] );
        Target->insert( Target->end(), Value->begin(), Value->end() );
    } else {
        bFailed = true;
    }
    return bFailed ? false : true;
}

// clDataSerialize::SaveData
bool clDataSerialize::SaveData( const clData* Value, clDataBin* Target )
{
    bool bSaved;

    switch ( Value->GetKind() ) {
    case clData::List:
        Target->push_back( ListBegin );
        bSaved = SaveList( (const clDataList*)Value, Target );
        Target->push_back( ListEnd );
        break;
    case clData::String:
        bSaved = SaveText( (const clDataStr*)Value, Target );
        break;
    case clData::StringReference:
        bSaved = SaveTextReference( (const clDataStrRef*)Value, Target );
        break;
    case clData::Long:
        bSaved = SaveLong( (const clDataLong*)Value, Target );
        break;
    case clData::Binary:
        bSaved = SaveBinary( (const clDataBin*)Value, Target );
        break;
    case clData::Reference:
        bSaved = SaveData( ( (const clDataRef*)Value )->GetTarget(), Target );
        break;
    default:
        bSaved = false;
        break;
    }
    return bSaved;
}

// clDataSerialize::SaveList: writes one piece of data after another, a nested list between its
// two marks, and stops at the first one that cannot be written.
bool clDataSerialize::SaveList( const clDataList* List, clDataBin* Target )
{
    bool bFailed = false;
    clDataList::const_iterator Last = List->end();
    clDataList::const_iterator Position = List->begin();

    while ( !bFailed && Position != Last ) {
        const clData* Value = *Position;

        switch ( Value->GetKind() ) {
        case clData::List:
            Target->push_back( ListBegin );
            bFailed = !SaveList( (const clDataList*)Value, Target );
            Target->push_back( ListEnd );
            Position++;
            break;
        case clData::String:
            bFailed = !SaveText( (const clDataStr*)Value, Target );
            Position++;
            break;
        case clData::StringReference:
            bFailed = !SaveTextReference( (const clDataStrRef*)Value, Target );
            Position++;
            break;
        case clData::Long:
            bFailed = !SaveLong( (const clDataLong*)Value, Target );
            Position++;
            break;
        case clData::Binary:
            bFailed = !SaveBinary( (const clDataBin*)Value, Target );
            Position++;
            break;
        case clData::Reference:
            Value = ( (const clDataRef*)Value )->GetTarget();
            bFailed = !SaveData( Value, Target );
            Position++;
            break;
        default:
            bFailed = true;
            break;
        }
    }
    return bFailed ? false : true;
}
