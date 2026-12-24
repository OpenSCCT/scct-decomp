// sound_list.h -- the doubly linked list of the sound library
#ifndef CAMPAIGN_LIB_DARE_SOUND_LIST_H
#define CAMPAIGN_LIB_DARE_SOUND_LIST_H

#include "sound_library.h"

// All names are invented.
template <class T> class SoundList {
public:
    struct Node {
        Node *next;
        Node *previous;
        T value;
    };

    SoundList()
    {
        count = 0;
        last = 0;
        first = 0;
    }
    ~SoundList() { Clear(); }

    int IsEmpty() { return first == 0; }
    unsigned long GetCount() { return count; }
    Node *GetFirst() { return first; }
    Node *GetLast() { return last; }

    static T &GetNext(Node *&position)
    {
        Node *node = position;
        position = node->next;
        return node->value;
    }

    static T &GetPrevious(Node *&position)
    {
        Node *node = position;
        position = node->previous;
        return node->value;
    }

    static T &GetAt(Node *position) { return position->value; }

    void AddFirst(T value)
    {
        Node *node = NewNode(0, first);
        node->value = value;
        if (first) {
            first->previous = node;
        } else {
            last = node;
        }
        first = node;
    }

    void AddLast(T value)
    {
        Node *node = NewNode(last, 0);
        node->value = value;
        if (last) {
            last->next = node;
        } else {
            first = node;
        }
        last = node;
    }

    T RemoveFirst()
    {
        Node *node = first;
        T value = node->value;
        first = node->next;
        if (first) {
            first->previous = 0;
        } else {
            last = 0;
        }
        Free(node);
        return value;
    }

    T RemoveLast()
    {
        Node *node = last;
        T value = node->value;
        last = node->previous;
        if (last) {
            last->next = 0;
        } else {
            first = 0;
        }
        Free(node);
        return value;
    }

    void Remove(Node *node)
    {
        if (node == first) {
            first = node->next;
        } else {
            node->previous->next = node->next;
        }
        if (node == last) {
            last = node->previous;
        } else {
            node->next->previous = node->previous;
        }
        Free(node);
    }

    // Finds the first value after a node, or the first of all.
    Node *Find(T value, Node *after = 0)
    {
        Node *node = after ? after->next : first;
        while (node) {
            if (node->value == value) {
                return node;
            }
            node = node->next;
        }
        return 0;
    }

    Node *FindIndex(unsigned long index)
    {
        if (index < count) {
            Node *node = first;
            while (index--) {
                node = node->next;
            }
            return node;
        }
        return 0;
    }

    void Clear()
    {
        while (count) {
            RemoveFirst();
        }
    }

private:
    Node *NewNode(Node *previous, Node *next)
    {
        Node *node = (Node *)SND_fn_pvMallocSnd(sizeof(Node));
        if (node) {
            node->next = next;
            node->previous = previous;
            count++;
        }
        return node;
    }

    void Free(Node *node)
    {
        SND_fn_vFreeSnd(node);
        count--;
    }

    Node *first;
    Node *last;
    unsigned long count;
};

#endif
