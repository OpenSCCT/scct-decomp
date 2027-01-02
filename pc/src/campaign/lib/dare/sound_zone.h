// sound_zone.h -- an area of a map with its walls, its doors and the ways between its corners
#ifndef CAMPAIGN_LIB_DARE_SOUND_ZONE_H
#define CAMPAIGN_LIB_DARE_SOUND_ZONE_H

#include "dynamic_opening.h"

// SNDZone and two of its members are named in messages of the library. The other names are invented.

struct NodeParam {
    float x;
    float y;
    float normal_x;
    float normal_y;
};

struct WallParam {
    int closed;
    unsigned long first;
    unsigned long count;
};

struct DoorParam {
    unsigned long start;
    unsigned long end;
    float state;
    long opening_id;
    long user;
};

// How the game describes a zone.
struct ZoneParam {
    unsigned long node_count;
    NodeParam *nodes;
    unsigned long wall_count;
    WallParam *walls;
    unsigned long door_count;
    DoorParam *doors;
};

// VIEW: part of ZoneColumns, to be joined with zone_columns.h
class LineTree : public SoundObject {
public:
    LineTree() : unk_04(0), unk_10(0) {}
    ~LineTree();
    int Build(PlaneLine *lines, unsigned long count);
    int IsBlocked(PlaneLine *line);

    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
};

// VIEW: part of ZoneEdgeList, to be joined with zone_columns.h
class PlaneLineList : public SoundObject {
public:
    PlaneLineList();
    virtual ~PlaneLineList();
    void Add(const PlaneLine &line);
    PlaneLine *GetSorted(unsigned long *count, int is_handed_over);

    int count;
    int capacity;
    int sorted_count;
    PlaneLine *lines;
    PlaneLine *sorted;
};

// Follows the corners of a zone from one of them on and stores the shortest ways.
class WayFinder {
public:
    void Find(PathNode *from, SNDZone *zone);

    PathList<PathNode *> open;
    PathList<PathNode *> closed;
};

class SNDZone : public SoundObject {
public:
    SNDZone();
    SNDZone(const ZoneParam *param);
    ~SNDZone();
    int Init(const ZoneParam *param);
    void UpdateRoutes();
    int ConnectDoors();
    int BuildTree();
    int RemInvNode_GetNewNodeList(PathNode **new_nodes, unsigned long *new_count);
    int RemoveInvalidNodes(unsigned long *removed);
    int RemoveInvalidDoors(unsigned long new_count);
    int ValidDataIntegrity();
    int CountValidDoors(unsigned long *count);
    int IsVisible(const PathNode *from, const PathNode *to);
    int IsTurnedBack(const PlaneLine *first, const PlaneLine *second);
    int IsSeenFrom(long index, PathNode *from);
    int IsClear(PathNode *from, PathNode *to);
    int IsReached(SoundPoint *from, SoundPoint *to);
    void FindCrossings(PathNode *from, PathNode *to, NodeList *nodes);
    void AddWall(const ZoneWall &wall);
    void GetVisibleNodes(PathNode *from, NodeList *found);
    void GetSeenNodes(PathNode *from, NodeList *found);
    void GetStraightNodes(PathNode *from, NodeList *found);
    void AddRoute(PathNode *from, PathNode *to, NodeList *found);
    void AddWay(PathNode *from, PathNode *to, PathList<PathNode *> *found);
    float GetWay(PathNode *from, PathNode *to, NodeList *found, NodeList *second_found,
                 float *second_distance);
    float GetWayBetween(SoundPoint *from, SoundPoint *to, NodeList *found,
                        NodeList *second_found, float *second_distance);

    LineTree tree;
    unsigned long line_count;
    PlaneLine *lines;
    PathNode *nodes;
    ZoneDoor *doors;
    unsigned long node_count;
    unsigned long door_count;
    int valid;
    NodeRouteTable routes;
    PathList<ZoneWall *> walls;
    PathList<DynamicOpening *> openings;
};

#endif
