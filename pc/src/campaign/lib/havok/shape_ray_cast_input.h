// shape_ray_cast_input.h -- a ray in the space of a shape
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPE_RAY_CAST_INPUT_H
#define CAMPAIGN_LIB_HAVOK_SHAPE_RAY_CAST_INPUT_H

#include "hk_math.h"

struct hkShapeRayCastInput {
    hkVector4 m_from;
    hkVector4 m_to;
    unsigned int m_collisionFilterInfo;
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPE_RAY_CAST_INPUT_H
