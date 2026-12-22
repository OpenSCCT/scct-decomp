// versus_mgm_vectors.cpp -- std::vector members for the object lists of the Magma library

#include "versus_mgm_heap.h"

class MgmChild;
class MgmArea;
class MgmMaterial;
class MgmFont;

// std::vector<T, MagmaAllocator<T> >: every member, among them _Insert_n and _Xlen. Each list
// of the library has a copy of its own; which list belongs to which copy is a guess for all but
// the child list of an area.
template class std::vector<MgmChild *, MagmaAllocator<MgmChild *> >;
template class std::vector<MgmArea *, MagmaAllocator<MgmArea *> >;
template class std::vector<MgmMaterial *, MagmaAllocator<MgmMaterial *> >;
template class std::vector<MgmFont *, MagmaAllocator<MgmFont *> >;
