// zone_setup.cpp -- builds a zone from the game's description and drops what it cannot use
#include "zone_geometry_inline.h"
#include "sound_zone.h"

// SNDZone: a zone as the game describes it
SNDZone::SNDZone(const ZoneParam *param)
    : line_count(0), lines(0), nodes(0), doors(0), valid(1)
{
    Init(param);
}

// SNDZone::RemInvNode_GetNewNodeList: copies the nodes that are still used
int SNDZone::RemInvNode_GetNewNodeList(PathNode **new_nodes, unsigned long *new_count)
{
    unsigned long i;
    unsigned long removed;
    unsigned long passed;
    unsigned long next;
    PathList<ZoneWall *>::Node *node;

    if (!new_nodes) {
        return 0;
    }
    removed = 0;
    for (i = 0; i < node_count; i++) {
        if (nodes[i].index == REMOVED_NODE) {
            removed++;
        }
    }
    *new_count = node_count - removed;
    *new_nodes = new PathNode[*new_count];
    if (!*new_nodes) {
        SND_fn_vDisplayError(E_uwSndMemoryAllocError,
                             "Not enought memory to remove invalid node array");
        return 0;
    }
    next = 0;
    passed = 0;
    for (i = 0; i < node_count; i++) {
        if (nodes[i].index == REMOVED_NODE) {
            if (nodes[i].opening_id != NO_OPENING) {
                SND_fn_vDisplayError(E_uwSndMemoryAllocError,
                                     "SNDZone::RemInvNode_GetNewNodeList> A usefull node is linked"
                                     " to a door !! Cannot remove it");
                delete[] *new_nodes;
                return 0;
            }
            node = walls.GetFirst();
            while (node) {
                ZoneWall *wall = walls.GetNext(node);

                if (wall->nodes - nodes > (long)(i - passed)) {
                    wall->nodes--;
                }
            }
            passed++;
        } else {
            (*new_nodes)[next] = nodes[i];
            (*new_nodes)[next].index = next;
            next++;
        }
    }
    node = walls.GetFirst();
    while (node) {
        ZoneWall *wall = walls.GetNext(node);

        wall->nodes = &(*new_nodes)[wall->nodes - nodes];
    }
    return 1;
}

// SNDZone::ConnectDoors: finds the two nodes of each door by the door's number
int SNDZone::ConnectDoors()
{
    unsigned long i;

    for (i = 0; i < door_count; i++) {
        doors[i].start = (PathNode *)NO_INDEX;
        doors[i].end = (PathNode *)NO_INDEX;
    }
    for (i = 0; i < node_count; i++) {
        if (nodes[i].opening_id != NO_OPENING) {
            for (unsigned long j = 0; j < door_count; j++) {
                if (doors[j].opening_id == nodes[i].opening_id) {
                    if (doors[j].start == (PathNode *)NO_INDEX) {
                        doors[j].start = &nodes[i];
                    } else if (doors[j].end == (PathNode *)NO_INDEX) {
                        doors[j].end = &nodes[i];
                    }
                }
            }
        }
    }
    return 1;
}

// SNDZone::RemoveInvalidNodes
int SNDZone::RemoveInvalidNodes(unsigned long *removed)
{
    PathNode *new_nodes;
    unsigned long new_count;

    if (!RemInvNode_GetNewNodeList(&new_nodes, &new_count)) {
        return 0;
    }
    if (removed) {
        *removed = node_count - new_count;
    }
    delete[] nodes;
    nodes = new_nodes;
    node_count = new_count;
    return ConnectDoors();
}

// SNDZone::Init
int SNDZone::Init(const ZoneParam *param)
{
    unsigned long i;

    node_count = param->node_count;
    if (node_count) {
        nodes = new PathNode[node_count];
        if (!nodes) {
            SND_fn_vDisplayError(E_uwSndMemoryAllocError,
                                 "Not enought memory for creating new Zone");
            return 0;
        }
    }
    for (i = 0; i < param->node_count; i++) {
        nodes[i].x = param->nodes[i].x;
        nodes[i].y = param->nodes[i].y;
        nodes[i].normal_x = param->nodes[i].normal_x;
        nodes[i].normal_y = param->nodes[i].normal_y;
        nodes[i].index = i;
        nodes[i].zone = this;
    }
    door_count = param->door_count;
    if (door_count) {
        doors = new ZoneDoor[param->door_count];
        if (!doors) {
            SND_fn_vDisplayError(E_uwSndMemoryAllocError,
                                 "Not enought memory for creating new Zone");
            return 0;
        }
        for (i = 0; i < param->door_count; i++) {
            if (param->doors[i].opening_id == INVALID_OPENING) {
                SND_fn_vDisplayError(E_uwSndFatalErr,
                                     "-1 (DPSP_INVALID_DYN_OCC_ID) is a reserved Handle for"
                                     " dynamic occluder Id");
                return 0;
            }
            if (param->doors[i].start >= param->node_count
                || param->doors[i].end >= param->node_count) {
                SND_fn_vDisplayError(E_uwSndFatalErr, "A door is connected to an invalid node");
                return 0;
            }
            doors[i].Set(&nodes[param->doors[i].start], &nodes[param->doors[i].end],
                         param->doors[i].state, param->doors[i].opening_id, param->doors[i].user);
            nodes[param->doors[i].end].opening_id = param->doors[i].opening_id;
            nodes[param->doors[i].start].opening_id = param->doors[i].opening_id;
        }
    }
    for (i = 0; i < param->wall_count; i++) {
        ZoneWall *wall = new ZoneWall;

        if (!nodes) {
            SND_fn_vDisplayError(E_uwSndMemoryAllocError,
                                 "Not enought memory for creating new Zone");
            return 0;
        }
        wall->count = param->walls[i].count;
        wall->closed = param->walls[i].closed;
        wall->nodes = &nodes[param->walls[i].first];
        walls.AddLast(wall);
        wall->UpdateBounds();
    }
    valid = 1;
    if (!ValidDataIntegrity()) {
        return 0;
    }
    routes.Create(node_count);
    return BuildTree();
}
