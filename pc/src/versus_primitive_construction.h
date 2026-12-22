// versus_primitive_construction.h -- the UPrimitive constructor, which every primitive inlines
#ifndef VERSUS_PRIMITIVE_CONSTRUCTION_H
#define VERSUS_PRIMITIVE_CONSTRUCTION_H

#include "versus_object_construction.h"

extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;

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

struct FElement_2 { BYTE unk_0[0x2]; };
struct FElement_4 { BYTE unk_0[0x4]; };
struct FElement_8 { BYTE unk_0[0x8]; };
struct FElement_a { BYTE unk_0[0xa]; };
struct FElement_c { BYTE unk_0[0xc]; };
struct FElement_10 { BYTE unk_0[0x10]; };
struct FElement_14 { BYTE unk_0[0x14]; };
struct FElement_18 { BYTE unk_0[0x18]; };
struct FElement_20 { BYTE unk_0[0x20]; };
struct FElement_30 { BYTE unk_0[0x30]; };
struct FElement_40 { BYTE unk_0[0x40]; };

#endif
