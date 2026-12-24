// aabb.h -- hkAabb, a box along the axes
#ifndef CAMPAIGN_LIB_HAVOK_AABB_H
#define CAMPAIGN_LIB_HAVOK_AABB_H

#include "hk_math.h"

struct hkAabb {
    hkVector4 m_min;
    hkVector4 m_max;
};

#endif // CAMPAIGN_LIB_HAVOK_AABB_H
