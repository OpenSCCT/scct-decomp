// projector_attach_level_link.cpp -- small functions that a projector calls when it attaches
//
// Context for the link, never a unit of its own. The bodies follow the recorded units.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "projector_attach_level.h"

// The array's own function, which render/projector_level_types.h does not declare.
class FArrayAdd {
public:
    INT Add(INT Count, INT ElementSize);                    // 0x44e0
};

// TArray<T>::AddItem (0x1efa0)
template <class T> INT TArray<T>::AddItem(const T &Item)
{
    INT Index = ((FArrayAdd *)this)->Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}
template INT TArray<FProjectorRenderInfo *>::AddItem(FProjectorRenderInfo *const &Item);

// FStaticMeshProjectorClipper::~FStaticMeshProjectorClipper (0xc97b0)
__declspec(noinline) FStaticMeshProjectorClipper::~FStaticMeshProjectorClipper() {}
