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

    int IsEmpty() { return first == 0; }
    Node *GetFirst() { return first; }

    static T GetNext(Node *&position)
    {
        Node *node = position;
        position = node->next;
        return node->value;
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

    void Clear();

private:
    void Free(Node *node)
    {
        SND_fn_vFreeSnd(node);
        count--;
    }

    Node *first;
    Node *last;
    long count;
};

#endif
