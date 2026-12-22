// versus_static_mesh_lazy_array_link.cpp -- the destructor of a static mesh's lazy triangle arrays
//
// Context for the link, never a unit of its own. The body follows the retail function at 0xcd930.
#include "versus_static_mesh_construction.h"

// An archive as a lazy array sees it. Name of the slot invented.
class FArchive {
public:
    virtual ~FArchive();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void DetachLazyLoader(FLazyLoader *Loader);     // +0x44
};

// TLazyArray::~TLazyArray (0xcd930)
template <> TLazyArray<FStaticMeshTriangle>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}
