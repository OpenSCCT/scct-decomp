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

// The link derives the registers a function takes its arguments in from its body.

// The link reads the functions below as context. Other sources record them.

// operator<<
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FSphere &Sphere)
{
    if (Ar.Ver() <= 61)
        return Ar << Sphere.X << Sphere.Y << Sphere.Z;
    else
        return Ar << Sphere.X << Sphere.Y << Sphere.Z << Sphere.W;
}

// operator<<
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FBox &Box)
{
    BYTE IsValid = (Box.Min[0] - Box.Max[0] != 1.f);
    Ar << Box.Min[0] << Box.Min[1] << Box.Min[2] << Box.Max[0] << Box.Max[1] << Box.Max[2] << IsValid;
    if (Ar.IsLoading() && !IsValid) {
        Box.Max[0] = 0.f;
        Box.Min[0] = 1.f;
    }
    return Ar;
}
