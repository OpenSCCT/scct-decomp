// event_name_converter.h -- finds the identifier of a sound event by its name
#ifndef CAMPAIGN_LIB_DARE_EVENT_NAME_CONVERTER_H
#define CAMPAIGN_LIB_DARE_EVENT_NAME_CONVERTER_H

#include "sound_library.h"

extern "C" {
#include "sndfile.h"
}

// CEventNameConverter and bGetEventListOffsetAndNbOfEvent are names from an error message. The rest is invented.

// A binary search tree that keeps itself balanced by the level of its nodes.
template <class T> struct EventNameNode {
    T element;
    EventNameNode *left;
    EventNameNode *right;
    long unk_14;
    long level;

    EventNameNode() : left(0), right(0), unk_14(1), level(1) {}
    // EventNameNode::EventNameNode: a node that holds a copy of an element (invented name)
    EventNameNode(const T &element, EventNameNode *left, EventNameNode *right)
        : element(element), left(left), right(right), unk_14(1), level(1) {}

    // EventNameNode::operator new: takes the memory of a node from the sound library
    static void *operator new(unsigned int size) { return SND_fn_pvMallocSnd(size); }
    // EventNameNode::operator delete: gives the memory of a node back
    static void operator delete(void *memory) { SND_fn_vFreeSnd(memory); }
};

template <class T> class EventNameTree {
public:
    typedef EventNameNode<T> Node;

    EventNameTree();
    ~EventNameTree();
    int IsFound();
    int IsEmpty();
    void Find(const T &element);
    // EventNameTree::Insert: adds an element to the tree (invented name)
    int Insert(const T &element) { return Insert(element, root); }
    // EventNameTree::Remove: removes an element from the tree (invented name)
    int Remove(const T &element) { return Remove(element, root); }
    void Clear();

private:
    Node *root;
    Node *sentinel;                 // stands for a missing node
    Node *cursor;

    int Insert(const T &element, Node *&link);
    int Remove(const T &element, Node *&link);
    void Free(Node *node);
    void Skew(Node *&link);
    void Split(Node *&link);
    static Node *RotateRight(Node *node);
    static Node *RotateLeft(Node *node);
};

// EventNameTree::RotateRight: lifts the left child above its parent (invented name)
template <class T> EventNameNode<T> *EventNameTree<T>::RotateRight(Node *node)
{
    Node *child = node->left;

    node->left = child->right;
    child->right = node;
    return child;
}

// EventNameTree::RotateLeft: lifts the right child above its parent (invented name)
template <class T> EventNameNode<T> *EventNameTree<T>::RotateLeft(Node *node)
{
    Node *child = node->right;

    node->right = child->left;
    child->left = node;
    return child;
}

// EventNameTree::Skew: removes a left link between two nodes of one level (invented name)
template <class T> void EventNameTree<T>::Skew(Node *&link)
{
    if (link->left->level == link->level) {
        link = RotateRight(link);
    }
}

// EventNameTree::Split: removes two right links in a row between nodes of one level (invented name)
template <class T> void EventNameTree<T>::Split(Node *&link)
{
    if (link->right->right->level == link->level) {
        link = RotateLeft(link);
        link->level++;
    }
}

// EventNameTree::IsFound: whether the last search found an element (invented name)
template <class T> int EventNameTree<T>::IsFound()
{
    return cursor != sentinel;
}

// EventNameTree::IsEmpty: whether the tree has no element (invented name)
template <class T> int EventNameTree<T>::IsEmpty()
{
    return root == sentinel;
}

// EventNameTree::Free: frees a node with the nodes below it (invented name)
template <class T> void EventNameTree<T>::Free(Node *node)
{
    if (node != sentinel) {
        Free(node->left);
        Free(node->right);
        delete node;
    }
}

// EventNameTree::Clear: removes every element of the tree (invented name)
template <class T> void EventNameTree<T>::Clear()
{
    Free(root);
    root = sentinel;
}

// EventNameTree::~EventNameTree: frees the nodes and the sentinel (invented name)
template <class T> EventNameTree<T>::~EventNameTree()
{
    Free(root);
    delete sentinel;
}

// EventNameTree::Insert: adds an element below a link and balances the tree (invented name)
template <class T> int EventNameTree<T>::Insert(const T &element, Node *&link)
{
    if (link == sentinel) {
        link = new Node(element, sentinel, sentinel);
        return 1;
    }
    if (element < link->element) {
        Insert(element, link->left);
    } else if (link->element < element) {
        Insert(element, link->right);
    } else {
        return 0;
    }
    Skew(link);
    Split(link);
    return 1;
}

// EventNameTree::Remove: removes an element below a link and balances the tree (invented name)
template <class T> int EventNameTree<T>::Remove(const T &element, Node *&link)
{
    static int removed;
    static Node *deleted;
    static Node *last;

    if (link != sentinel) {
        last = link;
        if (element < link->element) {
            Remove(element, link->left);
        } else {
            deleted = link;
            Remove(element, link->right);
        }
        if (link == last) {
            if (deleted != sentinel && element == deleted->element) {
                deleted->element = link->element;
                deleted = sentinel;
                link = link->right;
                delete last;
                removed = 1;
            } else {
                removed = 0;
            }
        } else if (link->left->level < link->level - 1 || link->right->level < link->level - 1) {
            link->level--;
            if (link->right->level > link->level) {
                link->right->level = link->level;
            }
            Skew(link);
            Skew(link->right);
            Skew(link->right->right);
            Split(link);
            Split(link->right);
        }
    }
    return removed;
}

// The name of an event, known by its checksum alone.
class EventName {
public:
    EventName();
    EventName(long id, unsigned long checksum);
    EventName(const EventName &other);
    virtual ~EventName();
    EventName &operator=(const EventName &other);
    int operator<(const EventName &other) const;
    bool operator!=(const EventName &other) const;
    int operator==(const EventName &other) const;
    long GetId() const;
    void SetChecksum(unsigned long value);

private:
    long id;
    unsigned long checksum;
};

class CEventNameConverter {
public:
    CEventNameConverter();
    ~CEventNameConverter();
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    int AddMap(const char *map, const char *file_name);
    int RemoveMap(const char *map, const char *file_name);
    int RemoveAll();
    int IsEmpty() { return names.IsEmpty(); }

private:
    EventNameTree<EventName> names;

    int bOpenEventTable(const char *file_name, SndFile *file);
    int bGetEventListOffsetAndNbOfEvent(SndFile file, const char *map, unsigned long *count,
                                        unsigned long **list);
};

#endif
