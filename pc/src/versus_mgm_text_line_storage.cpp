// versus_mgm_text_line_storage.cpp -- how std::vector builds the lines of a Magma list in raw memory

#include "versus_mgm_heap.h"
#include "unreal_types.h"
#include "versus_mgm_contents.h"

// Class and member names are invented.

template void std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> >
    ::push_back(const MgmTextLine &);
