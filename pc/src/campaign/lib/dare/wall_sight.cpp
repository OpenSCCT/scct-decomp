// wall_sight.cpp -- which corners of a wall a node can go to, and where a way crosses a wall
#include "zone_geometry_inline.h"

// ZoneWall::IsSeenFrom: says whether a way can touch the wall at a corner and go on past it
int ZoneWall::IsSeenFrom(unsigned long *index, PathNode *from)
{
    PathNode *previous;
    PathNode *next;
    PathNode *node;

    if (!closed) {
        if (*index == 0 || *index == count - 1) {
            return 1;
        }
        previous = &nodes[*index - 1];
        next = &nodes[*index + 1];
    } else if (*index == 0) {
        previous = &nodes[count - 1];
        next = &nodes[*index + 1];
    } else if (*index == count - 1) {
        previous = &nodes[*index - 1];
        next = &nodes[0];
    } else {
        previous = &nodes[*index - 1];
        next = &nodes[*index + 1];
    }
    node = &nodes[*index];

    PathSegment before(previous, node);
    PathSegment after(node, next);
    PathSegment way(from, node);
    float side_before = way.GetSide(before);
    float side_after = way.GetSide(after);

    if (side_before == 0.0f || side_after == 0.0f) {
        return 1;
    }
    if (GetDirection(side_before) != GetDirection(side_after)) {
        return 1;
    }
    return GetDirection(before.GetSide(after)) != GetDirection(side_before);
}
