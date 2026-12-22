// versus_ubi_text_map.cpp -- the map of texts by name the ubi.com library keeps properties in

#include "versus_ubi_ladder_results.h"

template class ExtAlloc::map<clText, clText>;

// CopyWithProperty: a use of the map's copy constructor and of its insertion, which makes the
// compiler emit both.
int CopyWithProperty( const ExtAlloc::map<clText, clText>& Properties, const clText& Name )
{
    ExtAlloc::map<clText, clText> Copy( Properties );

    Copy.insert( _STL::make_pair( Name, Name ) );
    return Copy.empty();
}
