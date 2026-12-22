// versus_ubi_string_destructor.cpp -- the destructor of the ubi.com library's own strings
//
// The type information of the image names the string template and its allocator.

#include "versus_stlport_string.h"

template class _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> >;
