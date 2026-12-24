// hull_merge.h -- how two hulls that lie side by side become one
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HULL_MERGE_H
#define CAMPAIGN_LIB_HAVOK_HULL_MERGE_H

#include "../hk_inline_array.h"
#include "../hk_stack_array.h"
#include "hull_points.h"
#include "hull_topology.h"

// What a face or an edge is to the seam along which two hulls are joined.
enum hkHullMark {
    HK_HULL_UNSEEN = 0,
    HK_HULL_KEPT = 1,
    HK_HULL_SEAM = 2,
    HK_HULL_DROPPED = 3
};

// A line that goes from an edge of the first hull to an edge of the second one.
struct hkHullBridge {
    // Do both lines end at the same edges?
    hkBool operator==(const hkHullBridge& other) const
    {
        return m_first == other.m_first && m_second == other.m_second && m_turn == other.m_turn;
    }

    hkBool hasSameEnds(const hkHullBridge& other) const; // 0x591c20

    hkHullEdge* m_first;
    hkHullEdge* m_second;
    hkHullBridge* m_next;
    int m_turn;
    hkReal m_angle;
};

// A step of the way round the seam.
struct hkHullStep {
    // The edge of the first or of the second hull.
    hkHullEdge* getEdge(hkBool isFirst) const { return isFirst ? m_first : m_second; }

    hkHullEdge* m_first;
    hkHullEdge* m_second;
    hkUint16 m_firstVertex;
    hkUint16 unk_0a;
    hkUint16 m_firstEnd;
    hkUint16 m_secondVertex;
};

// An edge and how far a plane turns until it meets it.
struct hkHullEdgeAngle {
    hkHullEdge* m_edge;
    hkReal m_angle;
};

// How exact the numbers of a hull have to be.
struct hkHullTolerances {
    hkHullTolerances()
        : isCareful(true), m_nearPoint(2e-05f), unk_08(4e-06f), unk_0c(1e-06f), unk_10(1e-05f),
            unk_14(0.05f),
          unk_18(1e-06f), unk_1c(1e-06f), unk_20(1e-08f), unk_24(1e-06f), unk_28(0.0001f),
              unk_2c(1e-05f),
          unk_30(2e-05f)
    {
    }

    hkBool isCareful;
    hkReal m_nearPoint; // two points nearer than this are one
    hkReal unk_08;
    hkReal unk_0c;
    hkReal unk_10;
    hkReal unk_14;
    hkReal unk_18;
    hkReal unk_1c;
    hkReal unk_20;
    hkReal unk_24;
    hkReal unk_28;
    hkReal unk_2c;
    hkReal unk_30;
};

hkBool hkIsHullAngleBefore(const hkHullEdgeAngle& a, const hkHullEdgeAngle& b);
hkBool hkIsHullBridgeBefore(const hkHullBridge& a, const hkHullBridge& b);
hkBool hkFillHullFaces(hkHullTopology& topology, hkHullEdge* start, int mark);
hkBool hkMarkHullFaces(hkHullTopology& topology, const hkHullEdge* otherEdges, hkBool isFirst,
                       hkArray<hkHullStep>& steps);
void hkAppendKeptHullEdges(const hkHullTopology& from, hkBool isFirst, hkHullTopology& to,
                           hkArray<hkUint16>& newIndices);
void hkJoinHulls(hkHullTopology& first, hkHullTopology& second, hkArray<hkHullStep>& steps,
                 hkHullTopology& joined);
void hkFindHullSteps(hkHullTopology& first, hkHullTopology& second, hkArray<hkHullBridge>& bridges,
                     hkArray<hkHullStep>& steps);
// Joins the hulls of two point sets that lie beside each other (0x596f60).
void hkMergeHulls(const hkHullTolerances& tolerances, hkHullTopology& first,
                  hkHullTopology& second, hkHullTopology& merged);
void hkDropUnusedHullPoints(hkHullTopology& topology, hkArray<hkVector4>& points);

#endif // CAMPAIGN_LIB_HAVOK_HULL_MERGE_H
