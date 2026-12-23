// shape_vectors.cpp -- std::vector members for the 32-byte entries at 0x2a8a30

#include "heap.h"
#include "../../unreal_types.h"
#include "contents.h"

template void std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> >
    ::push_back(const MgmTextLine &);
