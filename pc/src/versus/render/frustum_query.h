#ifndef VERSUS_RENDER_FRUSTUM_QUERY_H
#define VERSUS_RENDER_FRUSTUM_QUERY_H

#include "../build.h"
#include "../../unreal_types.h"

struct FLightFrustum;
class FConvexVolume;

UBOOL IntersectsFrustumFaces(const FLightFrustum &Frustum, const FConvexVolume &Volume);

#endif
