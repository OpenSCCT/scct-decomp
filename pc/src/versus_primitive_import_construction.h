// versus_primitive_import_construction.h -- the UPrimitive constructor with imported constants
//
// The engine takes the two vectors its bounds start from out of the core module, so each is read
// through an import pointer. That decides the order of the first two instructions, which
// versus_primitive_construction.h, written with references, cannot reproduce in a short
// constructor.
#ifndef VERSUS_PRIMITIVE_IMPORT_CONSTRUCTION_H
#define VERSUS_PRIMITIVE_IMPORT_CONSTRUCTION_H

#include "versus_object_construction.h"

__declspec(dllimport) extern const FVector GMath_UnitX;
__declspec(dllimport) extern const FVector GMath_Zero;

// One corner of a primitive's bounds, copied component by component.
struct FBoundsCorner {
    FLOAT X, Y, Z;
    FBoundsCorner(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

// A primitive's bounding sphere: center and radius.
struct FBoundsSphere {
    FLOAT X, Y, Z, W;
    FBoundsSphere() : X(0.f), Y(0.f), Z(0.f), W(0.f) {}
};

class UPrimitive : public UObject {
public:
    UPrimitive() : BoundsMin(GMath_UnitX), BoundsMax(GMath_Zero) {}
    virtual ~UPrimitive();

    FBoundsCorner BoundsMin;
    FBoundsCorner BoundsMax;
    FBoundsSphere BoundsSphere;
};

struct FElement_4 { BYTE unk_0[0x4]; };

#endif
