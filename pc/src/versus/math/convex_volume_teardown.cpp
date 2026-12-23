// convex_volume_teardown.cpp -- the destructor of UConvexVolume
//
// The destructor runs UObject::ConditionalDestroy before the arrays and the parent class are
// destroyed. The constructor at RVA 0x10bee0 installs the same vtable. Member names are those of
// math/convex_volume_archive.cpp, which serializes the class; they are invented.
#include "../build.h"
#include "../object/object_unmerged.h"
#include "core_math.h"
#include "../static_mesh/static_mesh_arrays.h"
#include "core_convex_volume_face.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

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
