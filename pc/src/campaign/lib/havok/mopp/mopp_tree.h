// mopp_tree.h -- the tree of boxes from which the program for a collection of shapes is made
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_MOPP_TREE_H
#define CAMPAIGN_LIB_HAVOK_MOPP_MOPP_TREE_H

#include "../hk_math.h"

// VIEW: part of hkMath, to be joined with hk_math.h. Both work on the bits of the number.
struct hkMathBits {
    static hkReal floor(hkReal x);      // 0x56fec0
    static int truncateToInt(hkReal x); // 0x570030
};

struct hkMoppRange {
    hkReal m_min;
    hkReal m_max;
};

// A shape of the collection and its extent along the direction that is looked at.
struct hkMoppPrimitive {
    // 0x53f2a0
    hkBool operator<(const hkMoppPrimitive& other) const { return m_min < other.m_min; }

    unsigned int m_id;
    unsigned int m_property;
    hkReal m_min;
    hkReal m_max;
};

// A direction along which a box can be cut.
struct hkMoppDirection {
    hkVector4 m_normal;
    // What it costs more than a cut along an axis.
    hkReal m_cost;
    int m_index;
};

// The directions, unit vectors. Retail fills them in the constructor of the assembler.
extern hkMoppDirection hkMoppDirections[13];

// What the assembler notes down in a node.
struct hkMoppAssemblerData {
    // How the limits of an axis get into the program.
    enum { LIMITS_NONE = 0, LIMITS_SHORT = 1, LIMITS_LONG = 2 };

    hkBool m_isAssembled;
    hkBool m_isNeeded;
    char unk_02[2];
    hkBool m_rescales;
    char unk_05[3];
    char m_limits[3];
    int m_low[3];
    int m_high[3];
    // Where the program of the node starts, counted from the end.
    int m_address;
};

struct hkMoppNode {
    enum { MAX_PROPERTIES = 1 };

    hkMoppNode* m_parent;
    hkBool m_isTerminal;
    int m_numPrimitives;
    hkMoppRange m_extents[3];
    unsigned int m_minId;
    unsigned int m_maxId;
    int m_numProperties;
    unsigned int m_minProperties[MAX_PROPERTIES];
    unsigned int m_maxProperties[MAX_PROPERTIES];
    union {
        int m_cleared[32];
        char m_assembler[sizeof(hkMoppAssemblerData)];
    };

    // 0x53e9c0
    void clear()
    {
        for (int i = 0; i < 32; ++i) {
            m_cleared[i] = 0;
        }
    }
    hkMoppAssemblerData& getAssemblerData()
    {
        return *reinterpret_cast<hkMoppAssemblerData*>(m_assembler);
    }
    const hkMoppAssemblerData& getAssemblerData() const
    {
        return *reinterpret_cast<const hkMoppAssemblerData*>(m_assembler);
    }
};

// A node with a single shape.
struct hkMoppTerminalNode : public hkMoppNode {
    hkMoppPrimitive* m_primitive;
};

// What a cut costs, by reasons. The names say what each number is made of.
struct hkMoppCosts {
    hkReal m_overlap;
    hkReal m_rightBalance;
    hkReal unk_08;
    hkReal m_leftBalance;
    hkReal m_numbers;
    hkReal m_width;
    hkReal m_min;
    hkReal m_max;
    hkReal unk_20;
};

// A node that is cut in two parts.
struct hkMoppInnerNode : public hkMoppNode {
    const hkMoppDirection* m_direction;
    // The right part lies above the first number, the left part below the second one.
    hkReal m_rightMin;
    hkReal m_leftMax;
    hkReal m_cost;
    hkMoppCosts m_costs;
    hkMoppNode* m_left;
    hkMoppNode* m_right;
    int unk_f4;
};

#endif // CAMPAIGN_LIB_HAVOK_MOPP_MOPP_TREE_H
