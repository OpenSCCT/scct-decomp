// versus_mgm_shape_vectors.cpp -- std::vector members for the 32-byte entries at 0x2a8a30

#include "versus_mgm_heap.h"
#include "unreal_types.h"
#include "versus_mgm_contents.h"

template void std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> >
    ::push_back(const MgmTextLine &);
