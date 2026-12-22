// versus_ubi_match_players_node.cpp -- a new node for the ubi.com library's map of players by name

#include "versus_ubi_text_elements.h"

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

#include "versus_ubi_match_players.h"

// ExtAlloc::map: its copy constructor makes the compiler emit _STL::_Rb_tree::_M_create_node.
template class ExtAlloc::map<clDataText, clPlayerResults, _STL::less<clDataText> >;

// AddPlayer: a use of the map's insertion, whose copies of the name come before the node's.
bool AddPlayer( clMatchResults::PlayerMap& Players, const clDataText& Name,
    const clPlayerResults& Player )
{
    return Players.insert( _STL::make_pair( Name, Player ) ).second;
}
