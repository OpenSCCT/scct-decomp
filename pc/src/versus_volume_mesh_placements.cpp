// versus_volume_mesh_placements.cpp -- functions that place an object in storage already allocated
//
// A class registration keeps the address of each. The constructors are recorded in units of their
// own at the RVA given with them.
#include "versus_build.h"

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }

class AERainVolume {
public:
    AERainVolume();             // RVA 0x104c20
    static void InternalConstructor(void *Storage);
};

class UESoftBody {
public:
    UESoftBody();               // RVA 0x999d0
    static void InternalConstructor(void *Storage);
};

class ULodMesh {
public:
    ULodMesh();                 // RVA 0xa3d40
    static void InternalConstructor(void *Storage);
};

// AERainVolume::InternalConstructor
void AERainVolume::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) AERainVolume;
}

// UESoftBody::InternalConstructor
void UESoftBody::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UESoftBody;
}

// ULodMesh::InternalConstructor
void ULodMesh::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ULodMesh;
}
