// string_members.cpp -- the members of the library's two string classes that the program keeps
//
// The library has its own copy of the standard string class (see allocator.h). Every member is a
// template instance, and the program keeps one copy of each.
#include "allocator.h"

template class std::basic_string<char, std::char_traits<char>, magma::Allocator<char> >;
template class std::basic_string<wchar_t, std::char_traits<wchar_t>, magma::Allocator<wchar_t> >;
