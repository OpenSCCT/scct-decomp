// versus_skeletal_mesh_lazy_array_ends.cpp -- the lazy arrays' destructor, for the link only
//
// Not a recorded source. The units are versus-vd-a5920, -a59d0, -a5b80, -a5d40, -a5ed0 and -a5f80,
// whose files name the element types otherwise. The unwind code of the USkeletalMesh constructor
// calls them.
#include "versus_primitive_construction.h"

class FLazyLoader;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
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
    virtual void AttachLazyLoader(FLazyLoader *LazyLoader);
    virtual void DetachLazyLoader(FLazyLoader *LazyLoader);
};

class FLazyLoader {
public:
    FLazyLoader() : SavedAr(0), SavedPos(0) {}
    virtual void Load() = 0;
    virtual void Unload() = 0;
    FArchive *SavedAr;
    INT SavedPos;
};

template<class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    TLazyArray(INT InNum = 0) : TArray<T>(InNum) {}
    ~TLazyArray();
    virtual void Load();
    virtual void Unload();
};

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
