#ifndef VERSUS_RENDER_ZONE_VISIBILITY_H
#define VERSUS_RENDER_ZONE_VISIBILITY_H

#include "frustum_query.h"
#include "scene_list.h"

struct FBox;
struct FSphere;

struct FZoneVisibility {
    TList<FConvexVolume *> *Portals;
    TList<FConvexVolume *> *AntiPortals;

    UBOOL FilterBox(const FBox &Box) const;
    UBOOL FilterSphere(const FSphere &Sphere) const;
    UBOOL FilterBounds(const FLightFrustum &Frustum) const;
};

#endif
