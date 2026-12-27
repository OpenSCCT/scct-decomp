// linked_tree.cpp -- hkLinkedTree, the tree of linked nodes

#include "linked_tree.h"
#include "../text_string.h"

// hkLinkedTree::hkLinkedTree
hkLinkedTree::hkLinkedTree(int valueSize) : m_first(0), m_last(0), m_valueSize(valueSize)
{
}

// hkLinkedTree::~hkLinkedTree
hkLinkedTree::~hkLinkedTree()
{
}

// hkLinkedTree::getDepth: a root has the depth 0.
int hkLinkedTree::getDepth(const Node* node) const
{
    int depth = -1;
    while (node) {
        node = node->m_parent;
        ++depth;
    }
    return depth;
}

// hkLinkedTree::getNumChildren
int hkLinkedTree::getNumChildren(const Node* node) const
{
    int numChildren = 0;
    for (const Node* child = node->m_firstChild; child; child = child->m_next) {
        ++numChildren;
    }
    return numChildren;
}

// hkLinkedTree::getValue
void* hkLinkedTree::getValue(Node* node) const
{
    return node->getValue();
}

// hkLinkedTree::getFirst
hkLinkedTree::Node* hkLinkedTree::getFirst() const
{
    return m_first;
}

// hkLinkedTree::getNext
hkLinkedTree::Node* hkLinkedTree::getNext(const Node* node) const
{
    return node->m_next;
}

// hkLinkedTree::getNextInDepth: goes to the children first.
hkLinkedTree::Node* hkLinkedTree::getNextInDepth(const Node* node) const
{
    if (node->m_firstChild) {
        return node->m_firstChild;
    }
    while (!node->m_next) {
        node = node->m_parent;
        if (!node) {
            return 0;
        }
    }
    return node->m_next;
}

// hkLinkedTree::getParent
hkLinkedTree::Node* hkLinkedTree::getParent(const Node* node) const
{
    return node->m_parent;
}

// hkLinkedTree::getFirstChild
hkLinkedTree::Node* hkLinkedTree::getFirstChild(const Node* node) const
{
    return node->m_firstChild;
}

// hkLinkedTree::deleteNode
void hkLinkedTree::deleteNode(Node* node, int valueSize)
{
    hkMemoryInstance->deallocateChunk(node, valueSize + sizeof(Node), HK_USE_ARRAY);
}

// hkLinkedTree::createNode
hkLinkedTree::Node* hkLinkedTree::createNode(int valueSize)
{
    return new (valueSize) Node;
}

// hkLinkedTree::append
hkLinkedTree::Node* hkLinkedTree::append(Node* parent, const void* value, int valueSize)
{
    Node* node = new (valueSize) Node;
    hkString::copyMemory(node->getValue(), value, valueSize);
    if (parent) {
        if (parent->m_lastChild) {
            parent->m_lastChild->m_next = node;
            node->m_previous = parent->m_lastChild;
            node->m_parent = parent;
            parent->m_lastChild = node;
        } else {
            parent->m_lastChild = node;
            parent->m_firstChild = node;
            node->m_parent = parent;
        }
    } else if (m_last) {
        node->m_previous = m_last;
        m_last->m_next = node;
        m_last = node;
    } else {
        m_first = node;
        m_last = node;
    }
    return node;
}

// hkLinkedTree::remove
hkLinkedTree::Node* hkLinkedTree::remove(Node* node, DestroyValue destroy)
{
    Node* neighbour = node->m_next ? node->m_next : node->m_previous;

    if (node->m_previous) {
        node->m_previous->m_next = node->m_next;
    } else if (node->m_parent) {
        node->m_parent->m_firstChild = node->m_next;
    } else if (node == m_first) {
        m_first = node->m_next;
    }
    if (node->m_next) {
        node->m_next->m_previous = node->m_previous;
    } else if (node->m_parent) {
        node->m_parent->m_lastChild = node->m_previous;
    } else if (node == m_last) {
        m_last = node->m_previous;
    }
    node->m_parent = 0;

    hkArray<Node*> open;
    open.pushBack(node);
    while (open.getSize()) {
        Node* current = open.back();
        Node* child = current->m_firstChild;
        open.popBack();
        destroy(current->getValue());
        deleteNode(current, m_valueSize);
        while (child) {
            open.pushBack(child);
            child = child->m_next;
        }
    }
    return neighbour;
}
