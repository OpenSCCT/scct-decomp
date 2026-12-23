// strings.cpp -- standard library code instantiated over the Magma allocator
#include "../../build.h"
#include "interface_text.h"

template class std::basic_string<char, std::char_traits<char>, MagmaAllocator<char> >;
template class std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >;
template class MagmaAllocator<char>;
template class std::basic_stringbuf<char, std::char_traits<char>, MagmaAllocator<char> >;

// Scaffolding for the link, not part of the units: a caller of the code above.
void Driver_WriteText(std::ostream &Stream, const MagmaString &Text)
{
    MagmaStringStream Copy;
    Copy << Text;
    Stream << Copy.str();
}
