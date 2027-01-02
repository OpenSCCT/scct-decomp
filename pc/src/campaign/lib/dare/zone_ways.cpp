// zone_ways.cpp -- the shortest ways between the corners of a zone and between points in it
#include "zone_geometry_inline.h"
#include "sound_zone.h"

#define NO_DISTANCE 1e30f

// SNDZone::AddRoute: adds the nodes of a stored way to a list
void SNDZone::AddRoute(PathNode *from, PathNode *to, NodeList *found)
{
    PathNode *node = from;
    long next;

    found->AddLast(node);
    next = routes.GetNext(from->index, to->index);
    while (next != to->index && next != NO_INDEX) {
        node = &nodes[next];
        found->AddLast(node);
        next = routes.GetNext(node->index, to->index);
    }
    if (to->index != node->index) {
        found->AddLast(to);
    }
}
