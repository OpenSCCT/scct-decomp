// string_streams.cpp -- the standard string streams over the Magma allocator
//
// The library's own class templates, instantiated for the allocator that works through the
// engine's memory interface.
#include "../../build.h"
#include "interface_text.h"

template class std::basic_stringbuf<char, std::char_traits<char>, MagmaAllocator<char> >;
template class std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >;
