// union_find.h -- hkUnionFind, which finds the connected groups of numbered things
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_UNION_FIND_H
#define CAMPAIGN_LIB_HAVOK_WORLD_UNION_FIND_H

#include "../hk_array.h"
#include "simulation_island.h"

// The members of one group.
struct hkUnionGroup {
    int* m_elements;
    int m_capacity;
    int m_size;
};

// The groups, whose lists of members have blocks of their own.
class hkUnionGroups : public hkArray<hkUnionGroup> {
public:
    ~hkUnionGroups(); // 0x6ee6b0
};

// A root holds the number of the members below zero, every other element the number of one above it.
class hkUnionFind {
public:
    hkUnionFind(hkArray<int>& parents, hkArray<int>& linkRoots); // 0x6ee200

    int findRoot(int element);                                                  // 0x6ee290
    void join(int a, int b);                                                    // 0x6ee2e0
    int addLink(int a, int b);                                                  // 0x6ee330
    void flatten();                                                             // 0x6ee3f0
    void addLinks(const hkArray<hkIslandLink>& links, int numElements);         // 0x6ee4a0
    hkBool getNextLinks(hkArray<int>& links);                                   // 0x6ee5a0
    void getGroups(hkArray<hkUnionGroup>& groups);                              // 0x6ee710

private:
    __forceinline int findRootInline(int element)
    {
        int root = element;
        while (m_parents[root] >= 0) {
            root = m_parents[root];
        }
        while (m_parents[element] >= 0) {
            int next = m_parents[element];
            m_parents[element] = root;
            element = next;
        }
        return element;
    }
    __forceinline void joinInline(int a, int b)
    {
        int sizeA = m_parents[a];
        int sizeB = m_parents[b];
        if (a < b) {
            m_parents[a] += sizeB;
            m_parents[b] = a;
        } else {
            m_parents[b] += sizeA;
            m_parents[a] = b;
        }
    }

    hkArray<int>& m_parents;
    // The root of each link.
    hkArray<int>& m_linkRoots;
    int m_nextLink;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_UNION_FIND_H
