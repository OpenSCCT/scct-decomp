// observer_list.h -- a doubly linked list that tells its class when an entry comes or goes
//
// The names are invented.
#ifndef CAMPAIGN_NETZ_OBSERVER_LIST_H
#define CAMPAIGN_NETZ_OBSERVER_LIST_H

#include "../core/containers.h"

template<class T> class TObserverList {
public:
    struct TNode {
        TNode *Previous;            // 0x00
        TNode *Next;                // 0x04
        T      Data;                // 0x08

        TNode(const T &InData) : Previous(0), Next(0), Data(InData) {}
    };

    // A place in the list, or none.
    class TIterator {
    public:
        TIterator(TNode *InNode) : Node(InNode) {}
        UBOOL operator==(const TIterator &Other) const { return Other.Node == Node; }
        UBOOL operator!=(const TIterator &Other) const { return Other.Node != Node; }
        UBOOL IsValid() const { return Node != 0; }

        TNode *Node;
    };

    TObserverList() : First(0), Last(0) {}
    virtual ~TObserverList() {}
    virtual void Added() {}
    virtual void Removed() {}

    void Add(T Data)
    {
        TNode *Node = new TNode(Data);
        if (Last == 0) {
            First = Node;
            Last = Node;
        } else {
            Last->Next = Node;
            Node->Previous = Last;
            Last = Node;
        }
        Added();
    }

    // Takes the first entry out.
    T RemoveFirst()
    {
        TNode *Node = First;
        First = Node->Next;
        if (First) {
            First->Previous = 0;
        } else {
            Last = 0;
        }
        T Data = Node->Data;
        delete Node;
        Removed();
        return Data;
    }

    // Takes the last entry out.
    T RemoveLast()
    {
        TNode *Node = Last;
        Last = Node->Previous;
        if (Last) {
            Last->Next = 0;
        } else {
            First = 0;
        }
        T Data = Node->Data;
        delete Node;
        Removed();
        return Data;
    }

    // Takes an entry out and gives the one behind it, or none when it stood at an end.
    TIterator Remove(TIterator Place)
    {
        if (Place.Node == First) {
            RemoveFirst();
            return TIterator(0);
        }
        if (Place.Node == Last) {
            RemoveLast();
            return TIterator(0);
        }
        if (Place.Node) {
            TNode *Previous = Place.Node->Previous;
            TNode *Next = Place.Node->Next;
            Previous->Next = Next;
            Next->Previous = Previous;
            delete Place.Node;
            Removed();
            return TIterator(Previous->Next);
        }
        return TIterator(0);
    }

    TIterator Find(T Data) const
    {
        for (TNode *Node = First; Node; Node = Node->Next) {
            if (Node->Data == Data) {
                return TIterator(Node);
            }
        }
        return TIterator(0);
    }

    TNode *First;                   // 0x04
    TNode *Last;                    // 0x08
};

#endif // CAMPAIGN_NETZ_OBSERVER_LIST_H
