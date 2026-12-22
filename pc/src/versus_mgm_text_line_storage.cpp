// versus_mgm_text_line_storage.cpp -- how std::vector builds the lines of a Magma list in raw memory

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// Class and member names are invented.

// What one column of a line shows in place of the element's own text and color.
struct MgmTextSpan {
    INT Text, Color;
};

// The columns of a line. A class of its own: copying a line copies this through a constructor the
// compiler expands, which calls the vector's.
struct MgmTextSpanList {
    std::vector<MgmTextSpan, MagmaAllocator<MgmTextSpan> > Spans;
};

// One line of a list.
struct MgmTextLine {
    INT Text;
    INT unk_4;
    MgmTextSpanList Columns;
    FLOAT Time;
    BYTE Playing;
};

template void std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> >
    ::push_back(const MgmTextLine &);
