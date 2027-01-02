// linked_list.h -- a list whose items hold their own links
#ifndef CAMPAIGN_LIB_DARE_LINKED_LIST_H
#define CAMPAIGN_LIB_DARE_LINKED_LIST_H

// Adds an item at the end of a list.
#define APPEND_TO_LIST(list_, item)                                                                \
    do {                                                                                           \
        (list_).Unlink(item);                                                                      \
        (item)->previous = (list_).last;                                                           \
        (item)->list = &(list_);                                                                   \
        if ((list_).first == 0) {                                                                  \
            (list_).first = (item);                                                                \
        } else {                                                                                   \
            (list_).last->next = (item);                                                           \
        }                                                                                          \
        (list_).last = (item);                                                                     \
        (list_).count++;                                                                           \
    } while (0)

// Takes an item out of its list. The item may be an expression that is read again each time.
#define REMOVE_FROM_LIST(item)                                                                     \
    do {                                                                                           \
        if ((item)->next) {                                                                        \
            (item)->next->previous = (item)->previous;                                             \
        }                                                                                          \
        if ((item)->previous) {                                                                    \
            (item)->previous->next = (item)->next;                                                 \
        }                                                                                          \
        if ((item)->list) {                                                                        \
            (item)->list->count--;                                                                 \
            if ((item)->list->first == (item)) {                                                   \
                (item)->list->first = (item)->next;                                                \
            }                                                                                      \
            if ((item)->list->last == (item)) {                                                    \
                (item)->list->last = (item)->previous;                                             \
            }                                                                                      \
        }                                                                                          \
        (item)->next = 0;                                                                          \
        (item)->previous = 0;                                                                      \
        (item)->list = 0;                                                                          \
    } while (0)

// T has the members next, previous and list. All names are invented.
template <class T> struct LinkedList {
    static __forceinline void Unlink(T *item)
    {
        if (item->next) {
            item->next->previous = item->previous;
        }
        if (item->previous) {
            item->previous->next = item->next;
        }
        if (item->list) {
            item->list->count--;
            if (item->list->first == item) {
                item->list->first = item->next;
            }
            if (item->list->last == item) {
                item->list->last = item->previous;
            }
        }
        item->next = 0;
        item->previous = 0;
        item->list = 0;
    }

    static __forceinline void InsertBefore(T *position, T *item)
    {
        T *previous = position->previous;
        Unlink(item);
        item->next = position;
        item->previous = previous;
        if (previous) {
            previous->next = item;
            item->list = previous->list;
        } else {
            position->list->first = item;
        }
        position->previous = item;
        item->list = position->list;
        item->list->count++;
    }

    T *first;
    T *last;
    long count;
};

#endif
