// mopp_splitter.h -- hkMoppSplitter, which builds the tree of boxes over the shapes of a collection
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_MOPP_SPLITTER_H
#define CAMPAIGN_LIB_HAVOK_MOPP_MOPP_SPLITTER_H

#include "../block_allocation.h"
#include "mopp_assembler.h"

// A part of the array of shapes, and how many free places follow it.
struct hkMoppPrimitives {
    hkMoppPrimitive* m_primitives;
    int m_numPrimitives;
    int m_numFree;
};

// A cut that is looked at.
struct hkMoppCut {
    int m_depth;
    int m_numLevels;
    hkReal m_min;
    hkReal m_max;
    hkReal m_invSize;
    int m_index;
    int m_numPrimitives;
    hkReal m_invNumPrimitives;
    hkReal m_rightMin;
    const hkMoppDirection* m_direction;
    unsigned int m_minId;
    unsigned int m_maxId;
    int m_numOverlapping;
    int m_numRight;
    hkReal m_leftMax;
};

// Knows the shapes of the collection.
class hkMoppPrimitiveSource : public hkBaseObject {
public:
    virtual int getNumPrimitives() = 0;
    virtual void unk_08() = 0;
    // The extents of the shapes along a direction, and that of all of them.
    virtual void project(const hkMoppDirection* direction, hkMoppPrimitive* primitives,
                         int numPrimitives, hkReal* min, hkReal* max) = 0;
    virtual void findExtent(const hkMoppDirection* direction, const hkMoppPrimitive* primitives,
                            int numPrimitives, hkReal* min, hkReal* max) = 0;
    // The part of a shape on one side of a plane.
    virtual void clip(const hkMoppPrimitive* from, const hkVector4* normal, hkReal distance,
                      int depth, hkMoppPrimitive* to) = 0;
    // Returns how many properties a shape has.
    virtual int getProperties(const hkMoppPrimitive* primitive, unsigned int* properties) = 0;
};

// Tells how good a cut is.
class hkMoppCostFunction : public hkBaseObject {
public:
    // What does not depend on the left part.
    virtual hkReal getRightCost(const hkMoppCut& cut) = 0;
    virtual hkReal getLeftCost(const hkMoppCut& cut) = 0;
    virtual hkReal getDirectionCost(const hkMoppCut& cut) = 0;
    virtual void getCosts(const hkMoppCut& cut, hkMoppCosts& costs) = 0;
};

// The smaller one and the larger one of two numbers.
inline int hkMin(int a, int b)
{
    return a > b ? b : a;
}
inline unsigned int hkMin(unsigned int a, unsigned int b) // 0x53f280
{
    return a < b ? a : b;
}
inline unsigned int hkMax(unsigned int a, unsigned int b) // 0x53f290
{
    return a > b ? a : b;
}

// Gives an array back. 0x53f260
template<class T> inline void hkDeallocate(T* p)
{
    hkMemory* memory = hkMemoryInstance;
    memory->deallocate(p);
}

// The shapes that begin before a cut, the one that ends first as the last one.
class hkMoppOpenList {
public:
    // 0x53f320
    explicit hkMoppOpenList(int capacity)
    {
        m_primitives = hkAllocate<hkMoppPrimitive*>(capacity, HK_USE_MOPP);
        m_capacity = capacity;
        m_size = 0;
        m_last = 0;
    }
    ~hkMoppOpenList() { hkDeallocate(m_primitives); } // 0x53f360

    void insert(hkMoppPrimitive* primitive); // 0x53ea30
    // 0x53eb60
    hkMoppPrimitive* get(int index)
    {
        if (index <= m_size) {
            return m_primitives[index];
        }
        return 0;
    }
    hkMoppPrimitive* getLast() { return m_last; } // 0x53eb80
    int getSize() { return m_size; }              // 0x53eb90
    void removeBelow(hkReal max);                 // 0x53eba0
    // 0x53ecb0
    void shrink(int size)
    {
        for (int i = m_size - 1; i > size; --i) {
            m_last = m_primitives[i];
            m_primitives[i] = 0;
            m_size--;
        }
    }
    // 0x53ecf0
    void clear()
    {
        for (int i = m_size - 1; i > 0; --i) {
            m_primitives[i] = 0;
        }
        m_last = 0;
        m_size = 0;
    }

    int m_size;
    int m_capacity;
    hkMoppPrimitive** m_primitives;
    // The one that was removed last.
    hkMoppPrimitive* m_last;
};

// Free nodes.
template<class NODE> class hkMoppFreeList {
public:
    hkMoppFreeList() : m_first(0), m_numNodes(0) {} // 0x53f1a0, 0x53f1f0

    // 0x53f1b0, 0x53f200
    void add(NODE* node)
    {
        *reinterpret_cast<NODE**>(node) = m_first;
        m_first = node;
        m_numNodes++;
    }
    // 0x53f1c0, 0x53f210
    NODE* remove()
    {
        NODE* node = m_first;
        m_first = *reinterpret_cast<NODE**>(node);
        m_numNodes--;
        return node;
    }
    // 0x53f1d0, 0x53f220
    void clear()
    {
        m_first = 0;
        m_numNodes = 0;
    }
    int getNumNodes() const { return m_numNodes; } // 0x53f1e0, 0x53f230

    NODE* m_first;
    int m_numNodes;
};

// The size of the tree and how long the search for a cut takes.
struct hkMoppSplitterSettings {
    hkReal unk_00;
    int m_numFree;
    int m_maxNumOpen;
    int m_searchRange;
    int m_isSearchLimited;
};

// The memory of the tree.
struct hkMoppBuffers {
    hkMoppPrimitive* m_primitives;
    hkMoppInnerNode* m_innerNodes;
    hkMoppTerminalNode* m_terminalNodes;
};

class hkMoppSplitter : public hkMoppNodeOwner {
public:
    enum { SIDE_LEFT = 1, SIDE_RIGHT = 2 };
    // How many nodes of each kind there are, and how many the assembler gives back at once.
    enum { MAX_NODES = 0x1000, NUM_RELEASED = 0x800 };

    // 0x53f870
    hkMoppSplitter()
    {
        m_settings = 0;
        m_open = 0;
    }

    virtual void release(hkMoppNode* node); // 0x53f7b0
    virtual int getNumFree();               // 0x53f7e0
    // 0x5400f0
    virtual hkMoppNode* build(hkMoppPrimitiveSource* source, hkMoppCostFunction* costFunction,
                              hkMoppAssembler* assembler, const hkMoppSplitterSettings& settings,
                              hkMoppBuffers& buffers);

    void tryCuts(int index, hkMoppInnerNode* node, int& best, hkMoppCut& cut,
                 const hkMoppPrimitives& primitives); // 0x53ed20
    // On which sides of a cut a shape lies. Returns 0 when it can go to either one. 0x53eec0
    int getSides(const hkMoppInnerNode* node, const hkMoppPrimitive* primitive) const
    {
        int sides = 0;
        if (primitive->m_min < node->m_rightMin) {
            if (primitive->m_max <= node->m_leftMax) {
                sides = SIDE_LEFT;
            } else {
                sides = SIDE_LEFT | SIDE_RIGHT;
            }
        } else if (primitive->m_max > node->m_leftMax) {
            sides = SIDE_RIGHT;
        }
        return sides;
    }
    void setIds(const hkMoppPrimitives& primitives, hkMoppNode* node);                 // 0x53ef10
    void orderAxes(const hkMoppInnerNode* parent, int* order, hkReal* costs) const;    // 0x53eff0
    void findCut(hkMoppInnerNode* node, const hkMoppDirection* direction,
                 const hkMoppPrimitives& primitives, const hkMoppRange& range, int depth); // 0x53f380
    void sortPrimitive(int sides, const hkMoppInnerNode* node, int depth, int& numFree,
                       int& numClipped, hkMoppPrimitive*& next, hkMoppPrimitive*& leftEnd,
                       hkMoppPrimitive*& rightStart, hkMoppPrimitive*& bothStart); // 0x53f4f0
    hkMoppNode* createTerminal(hkMoppNode* parent, const hkMoppPrimitives& primitives); // 0x53f6f0
    // 0x53f770
    hkMoppInnerNode* createInner()
    {
        hkMoppInnerNode* node = m_freeInner.remove();
        node->clear();
        node->m_isTerminal = false;
        node->m_cost = 1.0e6f;
        node->m_rightMin = 1.0e10f;
        node->m_left = 0;
        node->m_right = 0;
        return node;
    }
    void shareBoth(hkMoppPrimitive*& leftStart, hkMoppPrimitive*& leftEnd,
                   hkMoppPrimitive*& rightStart, hkMoppPrimitive*& rightEnd,
                   hkMoppPrimitive*& bothStart, hkMoppPrimitive*& bothEnd,
                   const hkMoppInnerNode* node); // 0x53fa50
    void split(const hkMoppPrimitives& primitives, const hkMoppInnerNode* node, int depth,
               hkMoppPrimitives& left, hkMoppPrimitives& right); // 0x53fc50
    hkMoppNode* createNode(hkMoppInnerNode* parent, const hkMoppPrimitives& primitives, int isRight,
                           int depth); // 0x53fde0

    const hkMoppSplitterSettings* m_settings;
    hkMoppOpenList* m_open;
    hkMoppFreeList<hkMoppInnerNode> m_freeInner;
    hkMoppFreeList<hkMoppTerminalNode> m_freeTerminals;
    hkMoppCostFunction* m_costFunction;
    hkMoppAssembler* m_assembler;
    hkMoppPrimitiveSource* m_source;
    hkMoppNode* m_root;
    int m_numDirections;
    const hkMoppDirection* m_directions;
    int m_numLevels;
};

#endif // CAMPAIGN_LIB_HAVOK_MOPP_MOPP_SPLITTER_H
