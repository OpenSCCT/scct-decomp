// mopp_assembler.h -- makes the program of a tree of boxes
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_MOPP_ASSEMBLER_H
#define CAMPAIGN_LIB_HAVOK_MOPP_MOPP_ASSEMBLER_H

#include "../mopp_code.h"
#include "mopp_code_writer.h"
#include "mopp_tree.h"

struct hkMoppIntRange {
    int m_low;
    int m_high;
};

// Where the program stands when it comes to a node: the numbers in it are offsets from a corner of
// the box, in steps
// whose size halves on the way down.
struct hkMoppState {
    hkMoppState() {}
    // The state at the root.
    hkMoppState(const hkMoppNode* node, const hkVector4& scale) // 0x53cda0
    {
        setExtents(node, scale);
        m_shift = 16;
        m_offsets[2] = 0;
        m_offsets[1] = 0;
        m_offsets[0] = 0;
        m_depth = -1;
        m_idOffset = 0;
        m_isChunk = false;
        setIds(node);
        findNumBits();
    }
    // The state at a part of a node.
    // 0x53cd50
    hkMoppState(const hkMoppState& parent, const hkMoppNode* node, const hkVector4& scale)
    {
        *this = parent;
        setIds(node);
        setExtents(node, scale);
        m_depth = parent.m_depth + 1;
        m_isChunk = false;
        findNumBits();
    }

    void setIds(const hkMoppNode* node);                            // 0x53c610
    void setExtents(const hkMoppNode* node, const hkVector4& scale); // 0x53cc10
    void findNumBits();                                             // 0x53ccd0
    int getMaxExtent() const;                                       // 0x53cca0

    int m_depth;
    hkBool m_isChunk;
    int m_numBits;
    hkMoppIntRange m_extents[3];
    int m_shift;
    int m_offsets[3];
    int m_idOffset;
    int m_idRange;
    int m_numProperties;
    int m_propertyOffsets[hkMoppNode::MAX_PROPERTIES];
    int m_propertyRanges[hkMoppNode::MAX_PROPERTIES];
};

// The same with the extents widened to whole steps.
struct hkMoppRoundedState : public hkMoppState {
    hkMoppRoundedState() {}
    // 0x53ce40
    hkMoppRoundedState(const hkMoppNode* node, const hkVector4& scale) : hkMoppState(node, scale) {}
    // 0x53cdf0
    hkMoppRoundedState(const hkMoppState& parent, const hkMoppNode* node, const hkVector4& scale)
        : hkMoppState(parent, node, scale)
    {
    }

    void round(); // 0x53c680

    int m_low[3];
    int m_high[3];
};

// A change of the steps.
struct hkMoppRescale {
    hkBool m_isUsed;
    int m_shift;
    int m_offsets[3];
};

// Owns the nodes of a tree.
class hkMoppNodeOwner : public hkBaseObject {
public:
    virtual void release(hkMoppNode* node) = 0;
    virtual int getNumFree() = 0;
};

// What the program may cost. The meaning of the numbers is not known.
struct hkMoppAssemblerSettings {
    hkMoppAssemblerSettings() : unk_00(0.5f), unk_04(0.2f), unk_08(1.0f), unk_20(4)
    {
        m_tolerance.set(0.2f, 0.2f, 0.05f, 0.0f);
    }

    hkReal unk_00;
    hkReal unk_04;
    hkReal unk_08;
    hkVector4 m_tolerance;
    int unk_20;
};

class hkMoppAssembler : public hkBaseObject {
public:
    virtual int getNumDirections() { return 1; }
    virtual const hkMoppDirection* getDirections() { return 0; }
    virtual void assemble(hkMoppNode* root, hkMoppNodeOwner* owner, int maxNumNodes) = 0;
    virtual void findScale(const hkMoppNode* root, hkVector4& scale) const = 0;
};

class hkMoppDefaultAssembler : public hkMoppAssembler {
public:
    hkMoppDefaultAssembler(const hkMoppAssemblerSettings& settings, hkMoppCodeWriter* writer,
                           void* unk_08);

    virtual void assemble(hkMoppNode* root, hkMoppNodeOwner* owner, int maxNumNodes); // 0x53e2a0
    virtual void findScale(const hkMoppNode* root, hkVector4& scale) const;          // 0x53d830
    void setSettings(const hkMoppAssemblerSettings& settings);                       // 0x53d8d0

    int getNumBits(unsigned int value) const;
    void releaseChildren(hkMoppNode* node);
    int getRescaleShift(const hkMoppState& parent, const hkMoppState& state) const;
    hkBool needsRescale(const hkMoppNode* node, const hkMoppState& parent,
                        const hkMoppState& state) const;
    void markNeeded(hkMoppNode* node);
    void clearHigh(hkMoppNode* node, int axis, const hkMoppState& state);
    void clearLow(hkMoppNode* node, int axis, const hkMoppState& state);
    hkBool mayAssemble(const hkMoppNode* node, const hkMoppState& state) const;
    // 0x53c830
    void findIdOffset(const hkMoppNode* node, const hkMoppState& parent, hkMoppState& state) const;
    void addProperty(int index, int value);
    void addRescale(const hkMoppRescale& rescale);
    void addIdOffset(unsigned int offset);
    void addLimits(hkMoppNode* node, const hkMoppState& state);
    void addProperties(const hkMoppNode* node, const hkMoppState& parent, const hkMoppState& state);
    int addTerminal(const hkMoppTerminalNode* node, const hkMoppState& parent,
                    const hkMoppState& state);
    void addJump(int target);
    void addCut(int low, int high, int direction, int leftAddress, int rightAddress);
    void findRescale(const hkMoppState& parent, hkMoppState& state, hkMoppRescale& rescale);
    int findLimitKinds(hkMoppNode* node, const hkMoppState& parent, hkMoppState& state);
    void setTerminalLimits(hkMoppNode* node, hkMoppRoundedState& state);
    int getDirectionCode(const hkMoppDirection* direction) const;
    void findCut(const hkMoppInnerNode* node, const hkMoppState& state, int& high, int& low);
    void findLimits(hkMoppNode* node, const hkMoppState& parent, hkMoppRoundedState& state);
    int assembleNode(hkMoppNode* node, const hkMoppState& parent, hkMoppState& state);

    void* unk_08;
    hkMoppNodeOwner* m_owner;
    hkMoppCodeWriter* m_writer;
    int m_maxDepth;
    int unk_18;
    int unk_1c;
    int m_maxNumNodes;
    int m_numNodes;
    int unk_28[2];
    hkVector4 m_scale;
    int unk_40[4];
    hkMoppAssemblerSettings m_settings;
};

#endif // CAMPAIGN_LIB_HAVOK_MOPP_MOPP_ASSEMBLER_H
