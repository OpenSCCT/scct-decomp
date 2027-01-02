// zone_sight.cpp -- what can be seen from where inside a zone
#include "zone_geometry_inline.h"
#include "sound_zone.h"
#include <stdio.h>

// SNDZone::BuildTree: gives the lines of the walls to the structure that tells what they block
int SNDZone::BuildTree()
{
    PlaneLineList edges;
    PathList<ZoneWall *>::Node *node = walls.GetFirst();

    if (!node) {
        return 1;
    }
    while (node) {
        ZoneWall *wall = walls.GetNext(node);
        unsigned long end = wall->count;

        if (end && !wall->closed) {
            end--;
        }
        for (unsigned long i = 0; i < end; i++) {
            unsigned long next = (i + 1) % wall->count;

            edges.Add(PlaneLine(wall->nodes[i].x, wall->nodes[i].y, wall->nodes[next].x,
                                wall->nodes[next].y));
        }
    }
    lines = edges.GetSorted(&line_count, 1);
    return tree.Build(lines, line_count);
}

// SNDZone::IsTurnedBack: says whether a line goes back over the line before it
int SNDZone::IsTurnedBack(const PlaneLine *first, const PlaneLine *second)
{
    if (first->to == second->from) {
        float second_part;
        float first_part;

        if (first->to.x == first->from.x && second->to.x == second->from.x) {
            return 1;
        }
        second_part = (second->to.y - second->from.y) * (first->to.x - first->from.x);
        first_part = (first->to.y - first->from.y) * (second->to.x - second->from.x);
        if (second_part + 0.00001f >= first_part && second_part - 0.00001f <= first_part) {
            return 1;
        }
    }
    return 0;
}

// SNDZone::IsVisible
int SNDZone::IsVisible(const PathNode *from, const PathNode *to)
{
    if (!node_count) {
        return 1;
    }
    PlaneLine line(from->x, from->y, to->x, to->y);

    line.UpdateSlope();
    return !tree.IsBlocked(&line);
}

// SNDZone::IsSeenFrom: finds the corner with a number and asks its wall
int SNDZone::IsSeenFrom(long index, PathNode *from)
{
    ZoneWall *wall;
    unsigned long i;
    PathList<ZoneWall *>::Node *node = walls.GetFirst();

    while (node) {
        unsigned long count;

        wall = walls.GetNext(node);
        count = wall->count;
        i = 0;
        if (count > 0) {
            const long *number = &wall->nodes->index;

            do {
                if (*number == index) {
                    goto found;
                }
                i++;
                number += sizeof(PathNode) / sizeof(*number);
            } while (i < count);
        }
    }
found:
    return wall->IsSeenFrom(&i, from);
}

// SoundPoint::IsVisible
int SoundPoint::IsVisible(SoundPoint *other)
{
    SNDZone *zone = position.zone;

    return zone->IsVisible(&position, &other->position);
}

// SNDZone::AddWall: adds a copy of a wall
void SNDZone::AddWall(const ZoneWall &wall)
{
    ZoneWall *copy = new ZoneWall;

    *copy = wall;
    walls.AddLast(copy);
}

// SNDZone::FindCrossings
void SNDZone::FindCrossings(PathNode *from, PathNode *to, NodeList *found)
{
    PathSegment segment(from, to);
    PathList<ZoneWall *>::Node *node = walls.GetFirst();

    while (node) {
        ZoneWall *wall = walls.GetNext(node);

        wall->FindCrossings(&segment, found);
    }
}
