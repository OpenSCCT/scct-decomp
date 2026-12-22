// versus_stlport_string.cpp -- the narrow string of the ubi.com library, STLport's basic_string

#include "versus_stlport_string.h"

template class _STL::_String_base<char, _STL::allocator<char> >;
template class _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> >;
