// primitive_serialize.cpp -- UMesh::Serialize
//
// UMesh is named by its class registration (vtable 0x10c0a7d4). UPrimitive::Serialize is expanded.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "primitive.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

FArchive &operator<<(FArchive &Ar, FBox &Box);          // 0x860d0
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);    // 0x86060

class UMesh : public UPrimitive {
public:
    virtual void Serialize(FArchive &Ar);

    UObject *DefaultInstance;           // 0x50, a UMeshInstance
};

// UMesh::Serialize
void UMesh::Serialize(FArchive &Ar)
{
    UPrimitive::Serialize(Ar);
    if (!Ar.ArIsPersistent)
        Ar << DefaultInstance;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_PrimitiveSerialize(void *Mem)
{
    Escape(new (Mem) UMesh);
}
