// skeletal_mesh_lazy_array_ends.cpp -- the destructors of the lazy arrays, for the link only
// Never a unit of its own. The unwind code of the USkeletalMesh constructor calls them.

#include "../level/primitive_construction.h"
#include "../core/archive.h"
#include "../core/lazy_array.h"

// TLazyArray::~TLazyArray: the package file forgets the array.
template<class T> TLazyArray<T>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}

template TLazyArray<FVector>::~TLazyArray();
template TLazyArray<FElement_4>::~TLazyArray();
template TLazyArray<FElement_c>::~TLazyArray();
template TLazyArray<FElement_a>::~TLazyArray();
template TLazyArray<FElement_8>::~TLazyArray();
template TLazyArray<_WORD>::~TLazyArray();
