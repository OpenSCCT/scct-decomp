// markup_positions.cpp -- the map of saved positions in a markup document
//
// CMarkup::SavePos and RestorePos use it. Every function is the standard library's, instantiated
// with the library's string class and allocator.
#include "unchecked_compare.h"
#include "markup.h"

template class std::_Tree<std::_Tmap_traits<magma::String, magma::CMarkup::SavedPos,
    std::less<magma::String>,
    magma::Allocator<std::pair<const magma::String, magma::CMarkup::SavedPos> >, false> >;
