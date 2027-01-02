// union_find.cpp -- hkUnionFind, which finds the connected groups of numbered things
//
// The names in this file are invented.
#include "../block_allocation.h"
#include "union_find.h"

// Keeps the two arrays that the caller owns. An invented name.
hkUnionFind::hkUnionFind(hkArray<int>& parents, hkArray<int>& linkRoots)
    : m_parents(parents), m_linkRoots(linkRoots)
{
}

// Returns the root of an element and hangs everything on the way directly below it. An invented name.
int hkUnionFind::findRoot(int element)
{
    return findRootInline(element);
}

// Joins two groups, which are named by their roots. The smaller number becomes the root. An invented name.
void hkUnionFind::join(int a, int b)
{
    joinInline(a, b);
}

// Joins the groups of two elements. Returns the root of the group. An invented name.
int hkUnionFind::addLink(int a, int b)
{
    int rootA = findRootInline(a);
    int rootB = findRootInline(b);
    if (rootA != rootB) {
        joinInline(rootA, rootB);
        if (rootA < rootB) {
            return rootA;
        }
    }
    return rootB;
}

// Lets every element and every link name its root. An invented name.
void hkUnionFind::flatten()
{
    for (int* i = m_parents.begin(), *end = m_parents.end(); i != end; ++i) {
        if (*i >= 0) {
            while (m_parents[*i] >= 0) {
                *i = m_parents[*i];
            }
        }
    }
    for (int* j = m_linkRoots.begin(), *linksEnd = m_linkRoots.end(); j != linksEnd; ++j) {
        while (m_parents[*j] >= 0) {
            *j = m_parents[*j];
        }
    }
}

// Joins the elements at the two ends of every link. An invented name.
void hkUnionFind::addLinks(const hkArray<hkIslandLink>& links, int numElements)
{
    m_parents.setSize(numElements);
    for (int i = 0; i < numElements; ++i) {
        m_parents[i] = -1;
    }
    m_linkRoots.clear();
    int numLinks = links.getSize();
    m_linkRoots.reserveDoubling(numLinks);
    m_linkRoots.setSize(links.getSize());
    for (int j = 0; j < links.getSize(); ++j) {
        const hkIslandLink& link = links[j];
        if (link.m_indexA < link.m_indexB) {
            m_linkRoots[j] = addLink(link.m_indexA, link.m_indexB);
        } else {
            m_linkRoots[j] = addLink(link.m_indexB, link.m_indexA);
        }
    }
    flatten();
    m_nextLink = 0;
}

// Collects the links of the next group and marks them. Returns false when there is none. An invented name.
hkBool hkUnionFind::getNextLinks(hkArray<int>& links)
{
    int numLinks = m_linkRoots.getSize();
    for (int i = m_nextLink; i < numLinks; ++i) {
        int root = m_linkRoots[i];
        if (root >= 0) {
            links.clear();
            links.pushBack(i);
            m_nextLink = i + 1;
            m_linkRoots[i] = -1;
            for (++i; i < numLinks; ++i) {
                if (m_linkRoots[i] == root) {
                    links.pushBack(i);
                    m_linkRoots[i] = -1;
                }
            }
            return true;
        }
    }
    return false;
}

// Makes the lists of the members of all groups and empties the arrays. An invented name.
void hkUnionFind::getGroups(hkArray<hkUnionGroup>& groups)
{
    for (int i = 0; i < m_parents.getSize(); ++i) {
        if (m_parents[i] < 0) {
            hkUnionGroup& group = groups.expandOneDoubling();
            group.m_elements = hkAllocate<int>(-m_parents[i], 1);
            group.m_capacity = -m_parents[i];
            group.m_elements[0] = i;
            group.m_size = 1;
            m_parents[i] = groups.getSize() - 1;
        } else {
            hkUnionGroup& group = groups[m_parents[m_parents[i]]];
            group.m_elements[group.m_size] = i;
            ++group.m_size;
        }
    }
    m_parents.setSize(0);
    m_linkRoots.setSize(0);
}

// Instances that retail keeps: the array of groups and the blocks of their members.
template int* hkAllocate<int>(int, int);
template void hkArray<hkUnionGroup>::setSize(int);
