// linked_tree.h -- the tree of linked nodes that the document tree of the XML reader uses
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_XML_LINKED_TREE_H
#define CAMPAIGN_LIB_HAVOK_XML_LINKED_TREE_H

#include "../hk_array.h"

// A tree whose nodes carry a value of a size that only the user of the tree knows.
class hkLinkedTree {
public:
    // A node. Its value lies directly behind it.
    struct Node {
        Node() : m_firstChild(0), m_lastChild(0), m_next(0), m_previous(0), m_parent(0) {}

        void* operator new(unsigned int numBytes, int valueSize)
        {
            return hkMemoryInstance->allocateChunk(valueSize + numBytes, HK_USE_ARRAY);
        }

        void* getValue() { return this + 1; }

        Node* m_firstChild;
        Node* m_lastChild;
        Node* m_next;
        Node* m_previous;
        Node* m_parent;
    };

    // Ends the life of a value.
    typedef void(__cdecl* DestroyValue)(void* value);

    explicit hkLinkedTree(int valueSize);
    ~hkLinkedTree();

    int getDepth(const Node* node) const;
    int getNumChildren(const Node* node) const;
    void* getValue(Node* node) const;
    Node* getFirst() const;
    Node* getNext(const Node* node) const;
    Node* getNextInDepth(const Node* node) const;
    Node* getParent(const Node* node) const;
    Node* getFirstChild(const Node* node) const;

    // Adds a node as the last child of parent, or as the last root when there is no parent.
    Node* append(Node* parent, const void* value, int valueSize);
    // Removes a node with everything below it. Returns the node behind it, or the one in front of it.
    Node* remove(Node* node, DestroyValue destroy);

    static void __cdecl deleteNode(Node* node, int valueSize);
    static Node* __cdecl createNode(int valueSize);

    Node* m_first;
    Node* m_last;
    int m_valueSize;
};

#endif // CAMPAIGN_LIB_HAVOK_XML_LINKED_TREE_H
