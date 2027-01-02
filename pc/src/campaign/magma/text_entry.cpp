// text_entry.cpp -- the destructor of the text an area instance shows in place of a child's own
#include "text.h"

namespace magma {

// VIEW: part of TextEntry, to be joined with instances.h. It has no allocation functions of its own.
struct TextEntry {
    ~TextEntry() {}

    Id id;
    WideString text;
};

// FAKEMATCH: the program holds the deleting destructor of TextEntry on its own. This function is not
// the program's: it only makes the compiler write the destructor out.
void EmitTextEntryDestructor(TextEntry *entry)
{
    entry->~TextEntry();
}

} // namespace magma
