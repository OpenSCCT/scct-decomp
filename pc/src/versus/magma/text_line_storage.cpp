// text_line_storage.cpp -- how std::vector builds the lines of a Magma list in raw memory

#include "heap.h"
#include "../../unreal_types.h"
#include "contents.h"

// Class and member names are invented.

template void std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> >
    ::push_back(const MgmTextLine &);
