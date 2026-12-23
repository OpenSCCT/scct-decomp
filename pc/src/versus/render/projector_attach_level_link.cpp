// projector_attach_level_link.cpp -- small functions that a projector calls when it attaches
//
// The bodies follow the recorded units.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "projector_attach_level.h"

// The array's own function, which render/projector_level_types.h does not declare.
class FArrayAdd {
public:
    INT Add(INT Count, INT ElementSize);
};

// TArray<T>::AddItem
template <class T> INT TArray<T>::AddItem(const T &Item)
{
    INT Index = ((FArrayAdd *)this)->Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}
template INT TArray<FProjectorRenderInfo *>::AddItem(FProjectorRenderInfo *const &Item);

// FStaticMeshProjectorClipper::~FStaticMeshProjectorClipper
__declspec(noinline) FStaticMeshProjectorClipper::~FStaticMeshProjectorClipper() {}
