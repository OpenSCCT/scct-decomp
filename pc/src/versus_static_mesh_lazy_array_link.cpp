// versus_static_mesh_lazy_array_link.cpp -- the destructor of a static mesh's lazy triangle arrays
//
// Context for the link, never a unit of its own. The body follows the retail function at 0xcd930.
#include "versus_static_mesh_construction.h"
#include "versus_core_archive.h"

// TLazyArray::~TLazyArray (0xcd930)
template <> TLazyArray<FStaticMeshTriangle>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}
