// versus_convex_volume_face.cpp -- constructor and destructor of one side of a convex volume
//
// The class name is that of versus_convex_volume_archive.cpp, invented.
#include "versus_texture_layout.h"

struct FQuat { FLOAT X, Y, Z, W; };
struct FVector { FLOAT X, Y, Z; };

struct FConvexVolumeFace {
    FConvexVolumeFace();
    ~FConvexVolumeFace();

    FQuat Plane;
    TArray<FVector> Points;             // +0x10
};

// FConvexVolumeFace::~FConvexVolumeFace
FConvexVolumeFace::~FConvexVolumeFace()
{
}

// FConvexVolumeFace::FConvexVolumeFace
__declspec(noinline) FConvexVolumeFace::FConvexVolumeFace()
{
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_Face(void *A, void *B)
{
    Escape(new (A) FConvexVolumeFace);
    Escape(new (B) FConvexVolumeFace);
}
