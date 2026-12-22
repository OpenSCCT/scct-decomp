// versus_ubi_text_elements.cpp -- texts as elements of the ubi.com library's containers

#include "versus_ubi_text_elements.h"
#include "versus_ubi_ladder_results.h"

// CLadderResults::CLadderEntry::AddProperty: gives an entry a named value.
int CLadderResults::CLadderEntry::AddProperty( const clText& Name, const clText& Value )
{
    if ( !Properties.insert( _STL::make_pair( Name, Value ) ).second ) {
        return NameTaken;
    }
    return Done;
}

// CLadderResults::AddProperty: gives the ladder itself a named value.
int CLadderResults::AddProperty( const clText& Name, const clText& Value )
{
    if ( !Properties.insert( _STL::make_pair( Name, Value ) ).second ) {
        return NameTaken;
    }
    Names.push_back( Name );
    return Done;
}

void AddText( ExtAlloc::vector<clText>& Names, const char* Text )
{
    Names.push_back( clText( Text ) );
}
