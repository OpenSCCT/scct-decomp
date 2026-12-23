// versus_mgm_reference_vectors.cpp -- std::vector members for lists of counted References

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// Two object classes held by reference, one per copy of the list code. Names are guesses.
struct MgmFontPage : MgmReferenceCounted {
};

struct MgmImagePage : MgmReferenceCounted {
};

template void std::vector<MgmReference<MgmFontPage>, MagmaAllocator<MgmReference<MgmFontPage> > >
    ::push_back(const MgmReference<MgmFontPage> &);
template void std::vector<MgmReference<MgmImagePage>, MagmaAllocator<MgmReference<MgmImagePage> > >
    ::push_back(const MgmReference<MgmImagePage> &);
template std::vector<MgmReference<MgmFontPage>, MagmaAllocator<MgmReference<MgmFontPage> > >
    ::~vector();
