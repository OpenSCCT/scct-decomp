// versus_collision_octree_constructor.cpp -- FCollisionOctree::FCollisionOctree
#include "versus_level_collision_layout.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
};
extern FMalloc *GMalloc;

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FCollisionOctree::FCollisionOctree
__declspec(noinline) FCollisionOctree::FCollisionOctree()
{
    // an empty box: no real one is a unit wider at its lower corner
    ChkBox.Min.X = 1.f;
    ChkBox.Max.X = 0.f;
    CollisionTag = 0x1fffffff;
    RootNode = new(L"FCollisionOctree RootNode") FOctreeNode;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Where) { return Where; }
void Escape(void *);
void Driver_119860(void **Where)
{
    Escape(&GMalloc);
    Escape(new(Where[0]) FCollisionOctree);
    Escape(new(Where[1]) FCollisionOctree);
}
