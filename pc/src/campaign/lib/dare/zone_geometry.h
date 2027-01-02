// zone_geometry.h -- the corners, walls and doors of a sound zone and the lists made of them
#ifndef CAMPAIGN_LIB_DARE_ZONE_GEOMETRY_H
#define CAMPAIGN_LIB_DARE_ZONE_GEOMETRY_H

#include "sound_list.h"

// SNDZone is named in a message of the library. Every other name of this file is invented.

#define NO_INDEX (-2)
#define NO_OPENING (-2)
#define INVALID_OPENING (-1)
#define REMOVED_NODE (-5)
#define INVALID_OPENING (-1)
#define REMOVED_NODE (-5)
#define BEND_NODE ((SNDZone *)-3)
#define FAR_AWAY 1e30f
#define NEARLY_ZERO 1e-5f

class SNDZone;
class DynamicOpening;
class SoundPoint;

// The base of most classes of the library.
class SoundObject {
public:
    virtual ~SoundObject() {}

    void *operator new(size_t size) { return SND_fn_pvMallocSnd(size); }
    void operator delete(void *memory) { SND_fn_vFreeSnd(memory); }
    void *operator new[](size_t size) { return SND_fn_pvMallocSnd(size); }
    void operator delete[](void *memory) { SND_fn_vFreeSnd(memory); }
};

// A list that can take in all the values of another.
template <class T, class ARG = T> class PathList : public SoundList<T, ARG> {
public:
    void Prepend(const PathList &other)
    {
        Node *node = ((PathList &)other).GetLast();

        while (node) {
            AddFirst(GetPrevious(node));
        }
    }
    void Append(const PathList &other)
    {
        Node *node = ((PathList &)other).GetFirst();

        while (node) {
            AddLast(GetNext(node));
        }
    }
};

// A point in the plane.
class PlanePoint : public SoundObject {
public:
    PlanePoint();
    PlanePoint &operator=(const PlanePoint &other);
    int operator==(const PlanePoint &other) const { return x == other.x && y == other.y; }

    float x;
    float y;
};

// A straight line between two points, with its slope and the height at which it meets the axis.
class PlaneLine : public SoundObject {
public:
    PlaneLine();
    PlaneLine(float from_x, float from_y, float to_x, float to_y);
    PlaneLine &operator=(const PlaneLine &other)
    {
        from = other.from;
        to = other.to;
        slope = 0.0f;
        offset = 0.0f;
        return *this;
    }
    void UpdateSlope();

    PlanePoint from;
    PlanePoint to;
    float slope;
    float offset;
};

// A point of a path: a corner of a zone, the source of a sound, its listener or a dynamic opening.
class PathNode : public SoundObject {
public:
    PathNode();
    PathNode(const PathNode &other);
    PathNode(float x, float y);
    virtual ~PathNode() {}

    PathNode &operator=(const PathNode &other)
    {
        x = other.x;
        y = other.y;
        index = other.index;
        opening_id = other.opening_id;
        zone = other.zone;
        opening = other.opening;
        return *this;
    }
    void Set(float new_x, float new_y)
    {
        x = new_x;
        y = new_y;
    }

    int operator==(const PathNode &other) const;
    int operator!=(const PathNode &other) const;
    float GetDistance(const PathNode &other) const;
    float GetSquaredDistance(const PathNode &other) const;
    int IsPassed(PathNode *from, PathNode *other, PathNode *to);

    float x;
    float y;
    SNDZone *zone;
    DynamicOpening *opening;
    float normal_x;
    float normal_y;
    long index;
    long opening_id;
};

// The straight way from one node to another.
class PathSegment : public SoundObject {
public:
    PathSegment() {}
    PathSegment(PathNode *start, PathNode *end)
    {
        this->start = start;
        this->end = end;
    }

    void GetNormal(float *normal_x, float *normal_y) const
    {
        *normal_x = end->y - start->y;
        *normal_y = (end->x - start->x) * -1.0f;
    }
    float GetWidth() const { return end->x - start->x; }
    float GetHeight() const { return end->y - start->y; }
    int Crosses(const PathSegment &other) const;
    int Intersect(const PathSegment &other, PathNode *crossing) const;
    float GetCrossProduct(const PathSegment &other) const;
    float GetSide(const PathSegment &other) const;
    float GetCosine(const PathSegment &other) const;
    float GetLength() const;
    float GetSlope() const;
    float GetOffset() const;

    PathNode *start;
    PathNode *end;
    int unk_0c;
};

class NodeList : public PathList<PathNode *>, public SoundObject {
public:
    NodeList();
    ~NodeList();
    void DeleteAll();
};

struct NodeDistance {
    PathNode *node;
    float distance;
};

class NodeDistanceList : public PathList<NodeDistance>, public SoundObject {
public:
    NodeDistanceList();
    ~NodeDistanceList();
    NodeDistanceList &operator=(const NodeDistanceList &other);
};

class OpeningList : public PathList<DynamicOpening *>, public SoundObject {
public:
    OpeningList();
    ~OpeningList();
    OpeningList &operator=(const OpeningList &other);
};

// A door between two nodes of a zone. Its state is the share of sound it lets through.
class ZoneDoor : public SoundObject {
public:
    void Set(PathNode *start, PathNode *end, float state, long opening_id, long user);
    ZoneDoor &operator=(const ZoneDoor &other);

    PathNode *start;
    PathNode *end;
    float state;
    long opening_id;
    long user;
};

// A row of a zone's nodes that sound does not pass.
class ZoneWall : public SoundObject {
public:
    ZoneWall();
    ~ZoneWall();
    ZoneWall &operator=(const ZoneWall &other);
    void UpdateBounds();
    int IsNear(const PathSegment &segment) const;
    int Crosses(PathSegment *segment);
    void MoveNodeAway(unsigned long index, unsigned long from);
    int FindCrossings(PathSegment *segment, NodeList *nodes);
    int IsSeenFrom(unsigned long *index, PathNode *from);
    int IsBetween(unsigned long *index, PathNode *from);

    unsigned long count;
    PathNode *nodes;
    int closed;
    PathNode minimum;
    PathNode maximum;
};

class WallList : public PathList<ZoneWall *>, public SoundObject {
public:
    void DeleteAll();
};

// The shortest way between each two nodes of a zone: one half of a square table.
struct NodeRoute {
    long next_up;
    long next_down;
    float distance;
};

// The routes that start at one node. The table below is used through it: table[from][to].
class NodeRouteRow {
public:
    NodeRoute &operator[](unsigned long column);

    unsigned long row;
    unsigned long index;
    NodeRoute *routes;
    unsigned long size;
};

class NodeRouteTable : public NodeRouteRow {
public:
    NodeRouteTable()
    {
        routes = 0;
        size = 0;
    }
    ~NodeRouteTable()
    {
        if (routes) {
            SND_fn_vFreeSnd(routes);
            routes = 0;
            size = 0;
        }
    }

    int SetSize(unsigned long nodes);
    int Create(unsigned long nodes);
    unsigned long GetByteSize();
    NodeRoute *GetRoute(unsigned long index);
    NodeRouteRow &operator[](unsigned long from)
    {
        row = from;
        return *this;
    }
    long GetNext(unsigned long first, unsigned long second) const;
    void SetNext(unsigned long first, unsigned long second, long next);
    unsigned long GetIndex(long first, long second) const;
};

#endif
