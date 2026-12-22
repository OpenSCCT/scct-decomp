// versus_ubi_text_map_node.cpp -- a new node for the ubi.com library's map of texts by name

#include "versus_ubi_text_elements.h"
#include "versus_ubi_ladder_results.h"

// ExtAlloc::map: its copy constructor makes the compiler emit _STL::_Rb_tree::_M_create_node.
template class ExtAlloc::map<clText, clText>;

// AddProperty: a use of the map's insertion, whose copies of the texts come before the node's.
bool AddProperty( ExtAlloc::map<clText, clText>& Properties, const clText& Name )
{
    return Properties.insert( _STL::make_pair( Name, Name ) ).second;
}
