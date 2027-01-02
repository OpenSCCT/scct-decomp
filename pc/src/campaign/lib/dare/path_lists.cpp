// path_lists.cpp -- the lists of nodes, openings, zones and sounds
#include "propagation_manager.h"
#include "sound_zone.h"

// PathList<NodeDistance>: a list of nodes with the way to each
template class PathList<NodeDistance>;
// WaitingEvent lists: only what retail has, because events cannot be compared
template void SoundList<WaitingEvent>::AddLast(WaitingEvent value);
template WaitingEvent SoundList<WaitingEvent>::RemoveFirst();
// SoundList<PathNode *>
template class SoundList<PathNode *>;
// PathList<PathNode *>
template class PathList<PathNode *>;
// PathList<TravellingSound *>
template class PathList<TravellingSound *>;

// A list whose values are passed by reference, as the library's list of volumetric sounds.
template class SoundList<void *, void *const &>;

// NodeDistanceList::operator=
NodeDistanceList &NodeDistanceList::operator=(const NodeDistanceList &other)
{
    Node *node;

    Clear();
    node = ((NodeDistanceList &)other).GetFirst();
    while (node) {
        AddLast(GetNext(node));
    }
    return *this;
}

// OpeningList::operator=
OpeningList &OpeningList::operator=(const OpeningList &other)
{
    Node *node;

    Clear();
    node = ((OpeningList &)other).GetFirst();
    while (node) {
        AddLast(GetNext(node));
    }
    return *this;
}

// NodeList::DeleteAll: deletes the nodes as well
void NodeList::DeleteAll()
{
    while (GetCount()) {
        delete RemoveFirst();
    }
}

// WallList::DeleteAll: deletes the walls as well
void WallList::DeleteAll()
{
    while (GetCount()) {
        delete RemoveFirst();
    }
}
