// zone_visibility.h -- FZoneVisibility, the planes that shut off what a zone can show
//
// VIEW: the class of level_render_state.h with its functions, to be joined with it. The names of the classes are
// those of Versus. The names of the functions are invented.
#ifndef CAMPAIGN_RENDER_ZONE_VISIBILITY_H
#define CAMPAIGN_RENDER_ZONE_VISIBILITY_H

#include "../math/core_math.h"

class FViewFrustum;

// The bits of an answer of a convex volume.
enum { SHAPE_Outside = 1, SHAPE_Inside = 2 };

// The space between a number of planes.
class FConvexVolume {
public:
    BYTE SphereCheck(FSphere Sphere) const;                     // 0x1a5390
    BYTE BoxCheck(FVector Origin, FVector Extent) const;        // 0x1a5d60
};

// Whether a frustum lies outside a volume altogether. The name is invented. 0x1a54e0
UBOOL IsFrustumOutside(const FViewFrustum &Frustum, const FConvexVolume *Volume);

// A list on a memory stack.
template<class T> struct TList {
    T Element;
    TList *Next;

    TList(T InElement, TList *InNext) : Element(InElement), Next(InNext) {}
};

// Table at 0x110dc328: nothing but the destructor is its own.
class FVisibilityTest {
public:
    virtual ~FVisibilityTest() {}
    virtual UBOOL FilterFrustum(const FViewFrustum &Frustum) = 0;       // 1
    virtual UBOOL FilterSphere(FSphere Sphere) = 0;                     // 2
    virtual UBOOL FilterBox(FBox Box) = 0;                              // 3
};

// 0x10 bytes (table at 0x110dc33c)
struct FZoneVisibility : public FVisibilityTest {
    TList<FConvexVolume *> *Portals;        // 0x4, one of them has to let something through
    TList<FConvexVolume *> *AntiPortals;    // 0x8, none of them may hide it
    FLOAT unk_c;                            // 1000000 at first

    FZoneVisibility();
    virtual UBOOL FilterFrustum(const FViewFrustum &Frustum);
    virtual UBOOL FilterSphere(FSphere Sphere);
    virtual UBOOL FilterBox(FBox Box);
};

#endif // CAMPAIGN_RENDER_ZONE_VISIBILITY_H
