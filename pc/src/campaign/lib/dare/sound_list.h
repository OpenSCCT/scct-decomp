// sound_list.h -- the doubly linked list of the sound library
#ifndef CAMPAIGN_LIB_DARE_SOUND_LIST_H
#define CAMPAIGN_LIB_DARE_SOUND_LIST_H

#include "sound_library.h"

// All names are invented. ARG is the type in which a value is passed.
template <class T, class ARG = T> class SoundList {
public:
    struct Node {
        Node *next;
        Node *previous;
        T value;
    };

    // SoundList: an empty list
    SoundList()
    {
        count = 0;
        last = 0;
        first = 0;
    }
    ~SoundList() { Clear(); }

    // SoundList: whether the list has no values
    int IsEmpty() { return count == 0; }

    // SoundList: the number of values
    unsigned long GetCount() { return count; }

    // SoundList: the position of the first value
    Node *GetFirst() { return first; }

    // SoundList: the first value
    T &GetFirstValue() { return first->value; }
    Node *GetLast() { return last; }

    // SoundList: the value at a position, which moves on to the next
    T &GetNext(Node *&position)
    {
        Node *node = position;
        position = node->next;
        return node->value;
    }

    T &GetPrevious(Node *&position)
    {
        Node *node = position;
        position = node->previous;
        return node->value;
    }

    T &GetAt(Node *position) { return position->value; }

    // SoundList: puts a value in front of the others
    void AddFirst(ARG value)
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

    // SoundList: puts a value behind the others
    void AddLast(ARG value)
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

    // SoundList: takes the first value out
    T RemoveFirst()
    {
        T value = first->value;
        Node *node = first;
        first = first->next;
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

    // SoundList: takes the value at a position out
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
    Node *Find(ARG value, Node *after = 0)
    {
        Node *node = !after ? first : after->next;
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

    // SoundList: takes every value out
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
