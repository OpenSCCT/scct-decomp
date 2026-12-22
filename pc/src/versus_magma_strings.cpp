// versus_magma_strings.cpp -- standard library code instantiated over the Magma allocator
#include "versus_build.h"
#include "versus_magma_text.h"

template class std::basic_string<char, std::char_traits<char>, MagmaAllocator<char> >;
template class std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >;
template class MagmaAllocator<char>;

// Scaffolding for the link, not part of the units: a caller of the code above.
void Driver_WriteText(std::ostream &Stream, const MagmaString &Text)
{
    MagmaStringStream Copy;
    Copy << Text;
    Stream << Copy.str();
}
