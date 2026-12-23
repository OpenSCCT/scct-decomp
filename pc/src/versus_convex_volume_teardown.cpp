// versus_convex_volume_teardown.cpp -- the destructor of UConvexVolume
//
// The destructor runs UObject::ConditionalDestroy before the arrays and the parent class are
// destroyed. The constructor at RVA 0x10bee0 installs the same vtable. Member names are those of
// versus_convex_volume_archive.cpp, which serializes the class; they are invented.
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_core_math.h"
#include "versus_static_mesh_arrays.h"
#include "versus_core_convex_volume_face.h"
#include "versus_memory_operators.h"

// Lists its size, not its members.
class UPrimitive : public UObject {
public:
    virtual ~UPrimitive();
    BYTE unk_28[0x50 - 0x28];
};

class UConvexVolume : public UPrimitive {
public:
    virtual ~UConvexVolume();

    TArray<FConvexVolumeFace> Faces;
    TArray<FQuat> Planes;
};

// UConvexVolume::~UConvexVolume
UConvexVolume::~UConvexVolume()
{
    ConditionalDestroy();
}
