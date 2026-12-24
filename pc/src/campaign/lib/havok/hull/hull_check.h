// hull_check.h -- the planes of a finished hull and the test of points against them
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HULL_CHECK_H
#define CAMPAIGN_LIB_HAVOK_HULL_CHECK_H

#include "hull_merge.h"

// The plane of a triangle and its three corners.
struct hkHullPlane {
    void sortCorners(); // 0x593a30

    hkVector4 m_plane;
    const hkUint16* m_a;
    const hkUint16* m_b;
    const hkUint16* m_c;
    hkUint16 m_mark;
};

hkBool hkFindSharedHullEdges(const hkHullPlane& a, const hkHullPlane& b, hkBool& isAbShared,
                             hkBool& isBcShared, hkBool& isCaShared);
hkBool hkArePointsInHull(const hkArray<hkVector4>& points, const hkArray<hkVector4>& hullPoints,
                         const hkArray<hkVector4>& planes, hkReal tolerance);
hkBool hkIsFlatHullOk(const hkArray<hkVector4>& points, const hkHullTopology& topology,
                      const hkArray<hkVector4>& hullPoints, const hkArray<hkVector4>& planes,
                      const hkArray<hkHullPlane>& triangles, hkReal tolerance);
hkBool hkIsHullOk(const hkArray<hkVector4>& points, const hkHullTopology& topology,
                  const hkArray<hkVector4>& hullPoints, const hkArray<hkVector4>& planes,
                  const hkArray<hkHullPlane>& triangles, hkReal tolerance);
hkBool hkFindHullPlanes(const hkHullTolerances& tolerances, const hkHullTopology& topology,
                        const hkArray<hkVector4>& hullPoints, hkArray<hkVector4>& planes,
                        hkArray<hkHullPlane>& triangles, hkBool& isFlat);
hkBool hkGetHullPlanes(const hkHullTolerances& tolerances, const hkHullTopology& topology,
                       const hkArray<hkVector4>& hullPoints, hkArray<hkVector4>& planes);
hkBool hkCheckHull(const hkHullTolerances& tolerances, const hkVector4* points, int numPoints,
                   const hkHullTopology& topology, hkArray<hkVector4>& hullPoints);

#endif // CAMPAIGN_LIB_HAVOK_HULL_CHECK_H
