// versus_magma_string_streams.cpp -- the standard string streams over the Magma allocator
//
// The library's own class templates, instantiated for the allocator that works through the
// engine's memory interface.
#include "versus_build.h"
#include "versus_magma_text.h"

template class std::basic_stringbuf<char, std::char_traits<char>, MagmaAllocator<char> >;
template class std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >;
