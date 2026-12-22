// versus_octree_node_destructor.cpp -- the destructor of a node of the collision octree
//
// A node lists the actors that no single child holds and owns its eight children. The class is
// named after the destructor's address, as in versus_vd5_item_0373.cpp.
#include "versus_member_array_types.h"

inline void operator delete[](void *Ptr) { GMalloc->Free(Ptr); }

class FOctreeNode_1183c0 {
public:
    TArray<AActor *> Actors;
    FOctreeNode_1183c0 *Children;

    ~FOctreeNode_1183c0();
};

// FOctreeNode_1183c0::~FOctreeNode_1183c0
FOctreeNode_1183c0::~FOctreeNode_1183c0()
{
    if (Children) {
        delete[] Children;
        Children = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_OctreeNode(FOctreeNode_1183c0 *Node)
{
    Escape(&GMalloc);
    Node->~FOctreeNode_1183c0();
    delete[] Node;
}
