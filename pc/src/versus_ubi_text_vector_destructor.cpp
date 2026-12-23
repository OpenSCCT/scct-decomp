// versus_ubi_text_vector_destructor.cpp -- the destructor of the ubi.com library's vector of texts
//
// It stands alone: behind the functions of versus_ubi_ladder_results.cpp, which use it, the
// compiler expands one call less than the program has.

#include "versus_ubi_text_stl.h"

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

template class _STL::vector<clDataText, ExtAlloc::Allocator<clDataText> >;
