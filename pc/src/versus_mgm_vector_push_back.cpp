// versus_mgm_vector_push_back.cpp -- std::vector<T>::push_back for a four-byte class element

#include "versus_build.h"
#include <vector>

#include "versus_mgm_contents.h"

// A counted reference to a MgmReferenceCounted, as the uninitialized fill at 0x2a1ad0 copies one:
// the pointer is stored and the reference count of the object is incremented.
// The class name is invented; no evidence names it.
class MgmSharedReference {
public:
    MgmSharedReference(const MgmSharedReference &Other);
    ~MgmSharedReference();

private:
    MgmReferenceCounted *Object;
};

// std::vector<MgmSharedReference>::push_back
template void std::vector<MgmSharedReference>::push_back(const MgmSharedReference &);
