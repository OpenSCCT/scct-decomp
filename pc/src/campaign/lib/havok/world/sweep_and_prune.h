// sweep_and_prune.h -- the broad phase that keeps the ends of all boxes sorted along the three axes
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_SWEEP_AND_PRUNE_H
#define CAMPAIGN_LIB_HAVOK_WORLD_SWEEP_AND_PRUNE_H

#include "../hk_stack_array.h"
#include "../sort.h"
#include "broad_phase.h"

// The world is cut into 65536 parts along each axis. The lower end of a box has an even number, the upper one an odd
// number. Every box is a node, and node 0 stands for the ends of the world.
class hkSweepAndPrune : public hkBroadPhase {
public:
    HK_COUNTED_ALLOCATION(HK_USE_LISTENER)

    // The numbers of a box: x, y and z of the lower and of the upper end.
    struct Interval {
        int m_min[4];
        int m_max[4];
    };

    struct Marker;

    // The end of a box on an axis.
    struct EndPoint {
        int isMax() const { return m_value & 1; }                                            // 0x6f2960
        static int isMax(int value) { return value & 1; }                                    // 0x6f2970
        hkBool operator<(const EndPoint& other) const { return m_value < other.m_value; }    // 0x6f2980

        unsigned short m_value;
        unsigned short m_node;
    };

    // A box: where its ends stand on the three axes, and what it belongs to.
    struct Node {
        unsigned short& getMin(int axis) // 0x6f2910
        {
            if (axis == 0) {
                return m_minX;
            }
            if (axis == 1) {
                return m_minY;
            }
            return m_minZ;
        }
        unsigned short& getMax(int axis) // 0x6f2930
        {
            if (axis == 0) {
                return m_maxX;
            }
            if (axis == 1) {
                return m_maxY;
            }
            return m_maxZ;
        }
        // The nodes of the markers have an odd number in place of the pointer.
        unsigned int isMarker() const { return reinterpret_cast<unsigned int>(m_object) & 1; } // 0x6f2950
        Marker& getMarker(Marker* markers) const                // 0x6f3a70
        {
            return *reinterpret_cast<Marker*>(reinterpret_cast<char*>(markers) + (reinterpret_cast<unsigned int>(m_object) & ~1));
        }
        // 0x6f3a50: notes where an end of the box stands.
        void setPosition(int axis, int isMax, unsigned short position)
        {
            *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + endOffsets[axis][isMax]) = position;
        }
        // 0x6f2a20: whether two boxes lie apart along y or z, for both axes at once.
        unsigned int isApartYz(const Node& other) const
        {
            unsigned int yz = reinterpret_cast<const int&>(m_maxY) - reinterpret_cast<const int&>(other.m_minY);
            unsigned int zy = reinterpret_cast<const int&>(other.m_maxY) - reinterpret_cast<const int&>(m_minY);
            return (yz | zy) & 0x80008000;
        }
        unsigned int isApartXy(const Node& other) const // 0x6f2a40
        {
            unsigned int x = (unsigned short)(m_maxX - other.m_minX) | (unsigned short)(other.m_maxX - m_minX);
            unsigned int y = (unsigned short)(m_maxY - other.m_minY) | (unsigned short)(other.m_maxY - m_minY);
            return (x | y) & 0x8000;
        }
        unsigned int isApartXz(const Node& other) const // 0x6f2a80
        {
            unsigned int x = (unsigned short)(m_maxX - other.m_minX) | (unsigned short)(other.m_maxX - m_minX);
            unsigned int z = (unsigned short)(m_maxZ - other.m_minZ) | (unsigned short)(other.m_maxZ - m_minZ);
            return (x | z) & 0x8000;
        }

        // 0x111dfe90: where the positions of the two ends of an axis stand in a node.
        static int endOffsets[3][2];

        unsigned short m_minY;
        unsigned short m_minZ;
        unsigned short m_maxY;
        unsigned short m_maxZ;
        unsigned short m_minX;
        unsigned short m_maxX;
        hkBroadPhaseHandle* m_object;
    };

    // A place on the first axis with a list of the boxes that lie across it.
    struct Marker {
        unsigned short m_node;
        unsigned short m_value;
        hkArray<unsigned short> m_overlappingObjects;
    };

    // The ends of all boxes on one axis.
    class Axis : public hkArray<EndPoint> {
    public:
        // 0x6f2eb0: the first end between two others that is not less than a value.
        EndPoint* findPosition(EndPoint* first, EndPoint* last, unsigned short value);
        // 0x6f6a90: puts in the two ends of a box and tells where they went.
        void insert(Node* nodes, int node, unsigned short minValue, unsigned short maxValue,
                    unsigned short& minPosition, unsigned short& maxPosition);
        // 0x6f3fa0: takes out the two ends of a box.
        void remove(int minPosition, int maxPosition);
    };

    hkSweepAndPrune(const hkVector4& worldMin, const hkVector4& worldMax, int log2NumMarkers); // 0x6f8ad0
    virtual ~hkSweepAndPrune();                                                                // 0x6fc8b0

    virtual void shift(const hkVector4& offset, hkVector4& actualOffset, hkArray<unsigned int>& objects); // 0x6f8090
    virtual void moveWorld(const hkVector4& offset, hkVector4& actualOffset, hkArray<unsigned int>& objects); // 0x6f2f30

    // 0x6f38f0: turns a place in the world into numbers.
    static void convertVector(unsigned short* out, const hkVector4& offset, const hkVector4& v, const hkVector4& scale,
                              const hkVector4& low, const hkVector4& high);
    void convertAabb(const hkAabb& aabb, Interval& out) const;     // 0x6f3a80
    void convertPoint(const hkVector4& point, int* out) const;     // 0x6f3dd0
    void getNodeAabb(const Node& node, hkAabb& aabb) const;        // 0x6f41b0
    // 0x6f2af0: moves the positions of all nodes past the ends of a new one.
    void updateAfterInsert(Node* nodes, int numNodes, const Node& node) const;
    // 0x6f2cc0: the same after the ends of a node are gone.
    void updateAfterRemove(Node* nodes, int numNodes, const Node& node) const;
    // 0x6f4000: sets the bit of every box that lies across a range of the first axis.
    void findOverlapsX(int numNodes, int minValue, int minPosition, int maxPosition, unsigned int* bits) const;
    // The same for a range that is no box of the broad phase.
    void queryOverlapsX(int numNodes, const Interval& interval, unsigned int* bits) const;
    // 0x6f6b30: tells of the boxes whose bits are set and which meet a new box.
    void addOverlaps(hkBroadPhaseHandle* object, int node, const unsigned int* bits, const Node& box,
                     hkArray<hkBroadPhasePair>& newPairs) const;
    // 0x6f6c70: the same for a box that goes.
    void removeOverlaps(hkBroadPhaseHandle* object, int node, const unsigned int* bits, const Node& box,
                        hkArray<hkBroadPhasePair>& oldPairs) const;
    // 0x6f6e50: collects the boxes whose bits are set and which meet a box, as pairs or as nodes.
    void collectOverlaps(hkBroadPhaseHandle* object, const unsigned int* bits, const Node& box, int asNodes,
                         hkArray<hkBroadPhasePair>& pairs, hkArray<const Node*>& nodes) const;
    void collectPairs(hkBroadPhaseHandle* object, const unsigned int* bits, const Node& box,
                      hkArray<hkBroadPhasePair>& pairs) const;
    void findBox(const Interval& interval, Node& box); // finds where a box would stand on y and z
    // 0x6f70b0: finds everything that meets a box, as pairs or as nodes.
    void query(const hkAabb& aabb, int asNodes, hkArray<hkBroadPhasePair>& pairs, hkArray<const Node*>& nodes);
    // 0x6f4910: moves the two ends of a box along an axis.
    void updateAxis(int axis, Node* nodes, Node& node, int nodeIndex, int minValue, int maxValue, int withMarkers,
                    hkArray<hkBroadPhasePair>& newPairs, hkArray<hkBroadPhasePair>& oldPairs);
    // 0x6f50f0: moves a box.
    void updateNode(hkBroadPhaseHandle* object, const Interval& interval, hkArray<hkBroadPhasePair>& newPairs,
                    hkArray<hkBroadPhasePair>& oldPairs);

    virtual void addObject(hkBroadPhaseHandle* object, const hkAabb& aabb,
                           hkArray<hkBroadPhasePair>& newPairs); // 0x6f9460
    virtual void queryAabb(const hkAabb& aabb, hkArray<hkBroadPhasePair>& pairs); // 0x6f78e0

    int getNumMarkers() const { return m_numMarkers; } // 0x6f29d0

    static __forceinline void __fastcall flipBit(int bit, unsigned int* bits) // 0x6f29e0
    {
        bits[bit >> 5] ^= 1 << (bit & 31);
    }
    static __forceinline void __fastcall clearBit(int bit, unsigned int* bits) // 0x6f2a00
    {
        bits[bit >> 5] &= ~(1 << (bit & 31));
    }

    hkVector4 m_offsetLow;
    hkVector4 m_offsetHigh;
    hkVector4 m_scale;
    hkArray<Node> m_nodes;
    Axis m_axis[3];
    int m_numMarkers;
    int m_log2NumMarkers;
    Marker* m_markers;
    hkReal m_upperEndCorrection;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_SWEEP_AND_PRUNE_H
