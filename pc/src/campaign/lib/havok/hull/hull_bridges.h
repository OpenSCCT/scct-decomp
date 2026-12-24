// hull_bridges.h -- the lines that join two hulls beside each other
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HULL_BRIDGES_H
#define CAMPAIGN_LIB_HAVOK_HULL_BRIDGES_H

#include "hull_merge.h"

void hkGetHullSeamNormal(const hkVector4& a, const hkVector4& b, hkVector4& normal);
void hkFindFirstHullBridge(const hkHullTopology& first, const hkHullTopology& second,
                           hkHullBridge& bridge, hkVector4& normal);
void hkAddHullBridges(const hkReal& tolerance, hkHullBridge& from,
                      const hkArray<hkHullEdgeAngle>& firstAngles,
                      const hkArray<hkHullEdgeAngle>& secondAngles,
                      hkArray<hkHullBridge>& bridges);

#endif // CAMPAIGN_LIB_HAVOK_HULL_BRIDGES_H
