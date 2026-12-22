// versus_mgm_shape_vectors.cpp -- std::vector members for the 32-byte entries at 0x2a8a30

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// Eight bytes copied as two words. The name is a guess.
struct MgmTextSpan {
    INT First, Second;
};

// The 32-byte entry of the list. The name is a guess.
struct MgmTextLine {
    INT unk_0, unk_4;
    std::vector<MgmTextSpan, MagmaAllocator<MgmTextSpan> > Spans;
    INT unk_18;
    BYTE unk_1c;
};

template void std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> >
    ::push_back(const MgmTextLine &);
