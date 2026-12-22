// versus_magma_string_construct.cpp -- a Magma string made from a range of characters
#include "versus_build.h"
#include "versus_magma_text.h"

// FAKEMATCH: the original is the member of <string> itself, the unit at 0x152500, whose body this
// is. Retail calls it; this link, which has no other caller for it, would expand it.
template <>
__declspec(noinline)
void std::basic_string<char, std::char_traits<char>, MagmaAllocator<char> >::reserve(
    size_type Capacity)
{
    if (_Myres < Capacity)
        _Grow(Capacity);
}

// Scaffolding for the link, not part of the unit: takes ranges as the image loader does.
void Driver_UseParts(MagmaString &Text, int Middle, void (*Use)(const char *))
{
    MagmaString Left(Text.begin(), Text.begin() + Middle);
    MagmaString Right(Text.begin() + Middle, Text.end());
    Use(Left.c_str());
    Use(Right.c_str());
}
