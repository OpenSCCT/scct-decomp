// convex_hull.h -- the convex hull of a point set
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONVEX_HULL_H
#define CAMPAIGN_LIB_HAVOK_CONVEX_HULL_H

#include "hull_check.h"

void hkBuildHull(const hkHullTolerances& tolerances, const hkVector4* points, int numPoints,
                 hkHullTopology& topology, hkArray<hkVector4>& hullPoints);
void hkBuildHull(const hkVector4* points, int numPoints, hkHullTopology& topology,
                 hkArray<hkVector4>& hullPoints);
void hkBuildHull(const hkStridedPoints& points, hkHullTopology& topology,
                 hkArray<hkVector4>& hullPoints);
void hkBuildHull(const hkStridedPoints& points, hkHullGeometry& geometry,
                 hkArray<hkVector4>& planes);

// Joins the hulls of the points first to last, which are sorted by x (0x597a00).
void hkBuildHullRange(const hkHullTolerances& tolerances, hkArray<hkVector4>& points, int first,
                      int last, hkHullTopology& topology);
// Takes needless points out of a hull (0x5949f0).
void hkSimplifyHull(hkHullTopology& topology, int first, int last,
                    const hkHullTolerances& tolerances, hkBool& isChanged);

#endif // CAMPAIGN_LIB_HAVOK_CONVEX_HULL_H
