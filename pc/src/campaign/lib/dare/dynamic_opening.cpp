// dynamic_opening.cpp -- openings between two zones and the ways from one opening to another
#include "zone_geometry_inline.h"
#include "sound_zone.h"

#define OPENING_ZONE ((SNDZone *)-3)

// DynamicOpening: an opening between no zones
DynamicOpening::DynamicOpening()
{
}

// DynamicOpening::Init
int DynamicOpening::Init(OpeningParam param)
{
    zones[0] = param.first_zone;
    zones[1] = param.second_zone;
    if (!zones[0] || !zones[1]) {
        return 0;
    }
    start.x = param.start_x;
    start.opening_id = param.id;
    start.opening = this;
    start.y = param.start_y;
    start.zone = OPENING_ZONE;
    end.zone = OPENING_ZONE;
    end.x = param.end_x;
    end.y = param.end_y;
    end.opening_id = param.id;
    center.x = (param.end_x + param.start_x) * 0.5f;
    center.y = (param.end_y + param.start_y) * 0.5f;
    id = param.id;
    center.opening_id = param.id;
    end.opening = this;
    center.opening = this;
    center.zone = OPENING_ZONE;
    position = center;
    state = param.state;
    user = param.user;

    NodeList found;

    for (int i = 0; i < 2; i++) {
        PathList<PathNode *>::Node *node;

        found.Clear();
        (i == 0 ? zones[0] : zones[1])->GetStraightNodes(&position, &found);
        node = found.GetFirst();
        while (node) {
            NodeDistance corner;

            corner.node = found.GetNext(node);
            corner.distance = corner.node->GetDistance(position);
            side_nodes[i].AddLast(corner);
        }
    }
    return 1;
}

// DynamicOpening::GetNeighbours: the openings of both zones, or of the zone on the far side only
void DynamicOpening::GetNeighbours(OpeningList *found, DynamicOpening *from)
{
    SNDZone *shared = 0;
    PathList<DynamicOpening *>::Node *node;

    if (from) {
        shared = GetSharedZone(from);
    }
    if (shared != zones[0]) {
        found->Append(zones[0]->openings);
    }
    if (shared != zones[1]) {
        found->Append(zones[1]->openings);
    }
    while ((node = found->Find(this)) != 0) {
        found->Remove(node);
    }
}

// SoundPoint::GetOpenings: the openings of the point's zone that can be seen from it
void SoundPoint::GetOpenings(OpeningList *found)
{
    PathList<DynamicOpening *>::Node *node;

    if (openings_valid && has_openings) {
        *found = openings;
        return;
    }
    node = position.zone->openings.GetFirst();
    while (node) {
        SNDZone *zone = position.zone;
        DynamicOpening *opening = zone->openings.GetNext(node);

        if (zone->IsVisible(&position, &opening->position)) {
            found->AddLast(opening);
        }
    }
    openings = *found;
    has_openings = 1;
    openings_valid = 1;
}

// DynamicOpening::GetNodes: the corners that can be seen from the opening on the side of a zone
void DynamicOpening::GetNodes(SNDZone *zone, NodeDistanceList *found)
{
    *found = side_nodes[zone != zones[0]];
}
