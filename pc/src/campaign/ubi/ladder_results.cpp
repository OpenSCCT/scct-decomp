// ladder_results.cpp -- the answer to a ladder request of the ubi.com service

#include "ladder_results.h"
#include "message_data.h"
#include "../lib/stlport/stlport_tree.h"
#include "match_players.h"

extern "C" long __cdecl strtol( const char* Text, char** End, int Base );

// CLadderResults::CLadderEntry::AddProperty: gives an entry a named value.
int CLadderResults::CLadderEntry::AddProperty( const clDataText& Name, const clDataText& Value )
{
    if ( !Properties.insert( _STL::make_pair( Name, Value ) ).second ) {
        return NameTaken;
    }
    return Done;
}

// CLadderResults::CLadderEntry::GetNumber: reads a named value as a number.
int CLadderResults::CLadderEntry::GetNumber( const clDataText& Name, int* Value )
{
    ExtAlloc::map<clDataText, clDataText>::iterator Found = Properties.find( Name );

    if ( Properties.end() == Found ) {
        return NoSuchName;
    }

    char* End = 0;
    int Number = strtol( ( *Found ).second.c_str(), &End, 10 );

    if ( ( *Found ).second.empty() || *End != 0 ) {
        return NotANumber;
    }
    *Value = Number;
    return Done;
}

// CLadderResults::CLadderEntry::GetText: reads a named value as text.
int CLadderResults::CLadderEntry::GetText( const clDataText& Name, clDataText& Value )
{
    ExtAlloc::map<clDataText, clDataText>::iterator Found = Properties.find( Name );

    if ( Properties.end() == Found ) {
        return NoSuchName;
    }
    Value = ( *Found ).second;
    return Done;
}

// CLadderResults::CLadderResults
CLadderResults::CLadderResults( int In8, int InId )
    : unk_8( In8 )
    , Id( InId )
{
    Current = Entries.end();
}

// CLadderResults::AddProperty: gives the ladder itself a named value.
int CLadderResults::AddProperty( const clDataText& Name, const clDataText& Value )
{
    if ( !Properties.insert( _STL::make_pair( Name, Value ) ).second ) {
        return NameTaken;
    }
    Names.push_back( Name );
    return Done;
}

// CLadderResults::AddEntry: adds a line of the ladder with a value for every name.
int CLadderResults::AddEntry( const ExtAlloc::vector<clDataText>& Values )
{
    if ( Values.size() != Names.size() ) {
        return WrongCount;
    }

    CLadderEntry Entry;
    unsigned int Count = Values.size();

    for ( unsigned int i = 0; i != Count; i++ ) {
        int Result = Entry.AddProperty( Names[i], Values[i] );

        if ( Result != Done ) {
            return Result;
        }
    }
    Entries.push_back( Entry );
    Current = Entries.end();
    return Done;
}

// CLadderResults::GetId
int CLadderResults::GetId() const
{
    return Id;
}

// CLadderResults::Count: the number of entries.
int CLadderResults::Count() const
{
    return Entries.size();
}

// CLadderResults::Seek: makes one entry the current one.
int CLadderResults::Seek( unsigned int Index )
{
    if ( Index >= Entries.size() ) {
        return NoEntry;
    }
    Current = &Entries[Index];
    return Done;
}

// CLadderResults::Next: moves on to the next entry.
int CLadderResults::Next()
{
    if ( Entries.end() == Current ) {
        return NoEntry;
    }
    ++Current;
    return Done;
}

// CLadderResults::GetNumber: reads a named value of the current entry as a number.
int CLadderResults::GetNumber( const clDataText& Name, int* Value )
{
    if ( Entries.end() == Current ) {
        return NoEntry;
    }
    return Current->GetNumber( Name, Value );
}

// CLadderResults::GetText: reads a named value of the current entry as text.
int CLadderResults::GetText( const clDataText& Name, clDataText& Value )
{
    if ( Entries.end() == Current ) {
        return NoEntry;
    }
    return Current->GetText( Name, Value );
}

// CLadderResults::Create: reads the answer to a ladder request out of a message.
int CLadderResults::Create( clDataList& Message, CLadderResults** Results )
{
    unsigned char Status;
    clDataList Answer;

    if ( !Message.GetNumber( &Status, 0 ) || !Message.GetList( &Answer, 1 ) ) {
        return BadMessage;
    }
    if ( Status != 1 ) {
        return Failed;
    }

    unsigned int First;
    unsigned int Second;
    clDataList Properties;
    clDataList Lines;

    if ( !Answer.GetNumber( &First, 0 ) || !Answer.GetNumber( &Second, 1 )
        || !Answer.GetList( &Properties, 2 ) || !Answer.GetList( &Lines, 3 ) ) {
        return BadMessage;
    }

    CLadderResults* Created = new CLadderResults( First, Second );
    int Result = Done;

    {
        clDataList Line;
        unsigned char Index = 0;
        char Text[129];

        while ( Result == Done && Properties.GetList( &Line, Index++ ) ) {
            char Value[33];

            if ( Line.GetText( Text, 0, sizeof( Text ) ) ) {
                Line.GetText( Value, 1, sizeof( Value ) );
            }
            Result = Created->AddProperty( clDataText( Text ), clDataText( Value ) );
        }
        Index = 0;
        while ( Result == Done && Lines.GetList( &Line, Index++ ) ) {
            ExtAlloc::vector<clDataText> Values;
            unsigned char Column = 0;

            while ( Line.GetText( Text, Column++, sizeof( Text ) ) ) {
                Values.push_back( clDataText( Text ) );
            }
            Result = Created->AddEntry( Values );
        }
    }
    if ( Result != Done ) {
        delete Created;
        return Result;
    }
    *Results = Created;
    return Done;
}

// CLadderResults::IsAtEnd
bool CLadderResults::IsAtEnd()
{
    if ( Entries.end() == Current ) {
        return true;
    }
    return false;
}

// clMatchResults::Store: fills a list with the match and with a list for each player.
clDataList* clMatchResults::Store( clDataList* Output )
{
    if ( Output == 0 ) {
        return 0;
    }
    Output->RemoveAll();
    Output->Add( MatchId );
    Output->Add( unk_1c );

    clDataList Row;
    PlayerMap::iterator Position;

    for ( Position = Players.begin(); Position != Players.end(); ++Position ) {
        ( *Position ).second.Store( &Row );
        Output->Add( Row );
    }
    return Output;
}

// CLadderResults::GetProperty: a property of the whole ladder, by its name.
int CLadderResults::GetProperty( const clDataText& Name, clDataText& Value )
{
    ExtAlloc::map<clDataText, clDataText>::iterator Found = Properties.find( Name );

    if ( Properties.end() == Found ) {
        return NoSuchName;
    }
    Value = ( *Found ).second;
    return Done;
}
