// versus_mgm_timeline_vectors.cpp -- std::vector members for the page and key lists of Magma

#include "versus_mgm_heap.h"

class MgmPage;
class MgmTimedKey;
class MgmFileNode;

// std::vector<T, MagmaAllocator<T> >: every member, among them _Insert_n and _Xlen. The key list
// of a timeline child is known from its owner; the names of the other two element types are
// invented: the lists behind 0x2b0090 and 0x2b8200 are known only to hold four-byte pointers.
template class std::vector<MgmPage *, MagmaAllocator<MgmPage *> >;
template class std::vector<MgmTimedKey *, MagmaAllocator<MgmTimedKey *> >;
template class std::vector<MgmFileNode *, MagmaAllocator<MgmFileNode *> >;
