#ifndef VERSUS_RENDER_LIGHT_FRUSTUM_H
#define VERSUS_RENDER_LIGHT_FRUSTUM_H

#include "../math/plane.h"

struct FLightFrustum
{
    FVector Vertices[8];
    FPlane Planes[6];
};

#endif
