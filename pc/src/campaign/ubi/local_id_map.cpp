// local_id_map.cpp -- the map of the numbers a list of connections gives out itself

#include "tree_rebalance.h"

// FAKEMATCH: the original is clConnectList::Accept, which enters the number of a new connection in
// such a map.
int& PutLocalId( ExtAlloc::map<int, int>& LocalIds, int LocalId )
{
    return LocalIds[LocalId];
}
