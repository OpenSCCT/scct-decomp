// text_destruction.cpp -- the destructors of a text content
#include "text.h"

namespace magma {

// FAKEMATCH: the program holds the destructor of Text on its own although it is an inline one. This
// function is not the program's: it only makes the compiler write the destructor out.
void EmitTextDestructor(Text *text)
{
#pragma inline_depth(0)
    text->Text::~Text();
#pragma inline_depth()
}

} // namespace magma
