// lazy_array_link.cpp -- the destructor of a static mesh's lazy triangle arrays
#include "construction.h"
#include "../core/archive.h"

// TLazyArray::~TLazyArray
template <> TLazyArray<FStaticMeshTriangle>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}
