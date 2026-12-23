// versus_ubi_text_map.cpp -- the map of texts by name the ubi.com library keeps properties in

#include "versus_ubi_ladder_results.h"

template class ExtAlloc::map<clDataText, clDataText>;

// CopyWithProperty: a use of the map's copy constructor and of its insertion, which makes the
// compiler emit both.
int CopyWithProperty( const ExtAlloc::map<clDataText, clDataText>& Properties, const clDataText& Name )
{
    ExtAlloc::map<clDataText, clDataText> Copy( Properties );

    Copy.insert( _STL::make_pair( Name, Name ) );
    return Copy.empty();
}
