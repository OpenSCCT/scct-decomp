// convex_volume_lifetime.cpp -- constructor and destructors of a convex volume and its sides

#include "../build.h"
#include "../materials/texture_layout.h"
#include "core_math.h"
#include "core_convex_volume_face.h"
#include "../object/object_unmerged.h"
#include "../static_mesh/static_mesh_arrays.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../level/primitive.h"

// FConvexVolumeFace::~FConvexVolumeFace
FConvexVolumeFace::~FConvexVolumeFace()
{
}

// FConvexVolumeFace::FConvexVolumeFace
__declspec(noinline) FConvexVolumeFace::FConvexVolumeFace()
{
}

// The destructor runs UObject::ConditionalDestroy before the arrays and the parent class are
// destroyed. The constructor installs the same vtable. Member names are those of
// math/convex_volume_archive.cpp, which serializes the class; they are invented.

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

// Scaffolding for the link, not part of the units.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_Face(void *A, void *B)
{
    Escape(new (A) FConvexVolumeFace);
    Escape(new (B) FConvexVolumeFace);
}
