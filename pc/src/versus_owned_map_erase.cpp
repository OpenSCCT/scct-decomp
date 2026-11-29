// versus_owned_map_erase.cpp -- erase a range of a map that owns the objects it maps to
#include "versus_build.h"
#include "versus_owned_map.h"

// TOwnedMap::EraseRange
// Deletes the object of every entry in [First, Last), erases the entries and returns how many
// there were.
int TOwnedMap::EraseRange(FTreeCursor First, FTreeCursor Last)
{
    FTreeNode* Node;
    int Count;

    Count = 0;
    for (Node = First.Node; Node != Last.Node && Node != Tree.Header; Node = NextTreeNode(Node)) {
        if (Node->Value != 0) {
            delete Node->Value;
        }
        Node->Value = 0;
        ++Count;
    }
    Erase(First, Last);
    return Count;
}
