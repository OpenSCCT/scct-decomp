// zone_geometry_inline.h -- the small functions of nodes and tables that the zones' own code inlines
#ifndef CAMPAIGN_LIB_DARE_ZONE_GEOMETRY_INLINE_H
#define CAMPAIGN_LIB_DARE_ZONE_GEOMETRY_INLINE_H

#include "zone_geometry.h"
#include <math.h>

#pragma intrinsic(sqrt, fabs)

// The original file held these functions beside their callers. zone_geometry.cpp defines the macro
// as nothing. That makes the compiler write every one of them out.
#ifndef GEOMETRY_INLINE
#define GEOMETRY_INLINE inline
#endif

// PlanePoint: a point at the origin
GEOMETRY_INLINE PlanePoint::PlanePoint()
{
    x = 0.0f;
    y = 0.0f;
}

// PlaneLine: a line without length
GEOMETRY_INLINE PlaneLine::PlaneLine()
{
    slope = 0.0f;
    offset = 0.0f;
}

// PlaneLine: a line between two points
GEOMETRY_INLINE PlaneLine::PlaneLine(float from_x, float from_y, float to_x, float to_y)
{
    slope = 0.0f;
    offset = 0.0f;
    from.x = from_x;
    from.y = from_y;
    to.x = to_x;
    to.y = to_y;
}

// PlanePoint::operator=
GEOMETRY_INLINE PlanePoint &PlanePoint::operator=(const PlanePoint &other)
{
    x = other.x;
    y = other.y;
    return *this;
}

// PathNode: a node without a place
GEOMETRY_INLINE PathNode::PathNode()
{
    index = NO_INDEX;
    opening_id = NO_OPENING;
    zone = 0;
    opening = 0;
}

// PathNode: a copy of a node
GEOMETRY_INLINE PathNode::PathNode(const PathNode &other)
{
    *this = other;
}

// PathNode: a node at a place
GEOMETRY_INLINE PathNode::PathNode(float x, float y)
{
    this->x = x;
    this->y = y;
    index = NO_INDEX;
    opening_id = NO_OPENING;
    zone = 0;
    opening = 0;
}

// NodeDistanceList: an empty list
GEOMETRY_INLINE NodeDistanceList::NodeDistanceList()
{
}

// NodeDistanceList: the nodes stay, only the list goes
GEOMETRY_INLINE NodeDistanceList::~NodeDistanceList()
{
}

// NodeList: an empty list
GEOMETRY_INLINE NodeList::NodeList()
{
}

// NodeList: the nodes stay, only the list goes
GEOMETRY_INLINE NodeList::~NodeList()
{
}

// OpeningList: an empty list
GEOMETRY_INLINE OpeningList::OpeningList()
{
}

// OpeningList: the openings stay, only the list goes
GEOMETRY_INLINE OpeningList::~OpeningList()
{
}

// PathNode::operator==: a node without a zone is in every zone
GEOMETRY_INLINE int PathNode::operator==(const PathNode &other) const
{
    return x == other.x && y == other.y && (zone == other.zone || !zone || !other.zone);
}

// PathNode::operator!=
GEOMETRY_INLINE int PathNode::operator!=(const PathNode &other) const
{
    return x != other.x || y != other.y;
}

// ZoneWall: a wall without nodes
GEOMETRY_INLINE ZoneWall::ZoneWall()
{
    nodes = 0;
}

// ZoneWall: the nodes belong to the zone
GEOMETRY_INLINE ZoneWall::~ZoneWall()
{
    nodes = 0;
}

#define VERTICAL_SLOPE 1e10f

// ZoneDoor::Set
GEOMETRY_INLINE void ZoneDoor::Set(PathNode *start, PathNode *end, float state, long opening_id, long user)
{
    this->state = state;
    this->opening_id = opening_id;
    this->start = start;
    this->end = end;
    this->user = user;
}

// ZoneDoor::operator=
GEOMETRY_INLINE ZoneDoor &ZoneDoor::operator=(const ZoneDoor &other)
{
    start = other.start;
    end = other.end;
    state = other.state;
    opening_id = other.opening_id;
    user = other.user;
    return *this;
}

// PlaneLine::UpdateSlope
GEOMETRY_INLINE void PlaneLine::UpdateSlope()
{
    slope = (to.y - from.y) / (to.x - from.x);
    offset = from.y - slope * from.x;
}

// PathSegment::GetCrossProduct
GEOMETRY_INLINE float PathSegment::GetCrossProduct(const PathSegment &other) const
{
    return (end->y - start->y) * (other.start->x - other.end->x)
        + (end->x - start->x) * (other.end->y - other.start->y);
}

// GetDirection: -1 for a negative number, otherwise 1
GEOMETRY_INLINE int GetDirection(float value)
{
    return value < 0.0f ? -1 : 1;
}

// PathNode::GetDistance
GEOMETRY_INLINE float PathNode::GetDistance(const PathNode &other) const
{
    float dy = other.y - y;
    float dx = other.x - x;

    return (float)sqrt(dx * dx + dy * dy);
}

// PathNode::GetSquaredDistance
GEOMETRY_INLINE float PathNode::GetSquaredDistance(const PathNode &other) const
{
    float dy = other.y - y;
    float dx = other.x - x;

    return dx * dx + dy * dy;
}

// PathSegment::GetSlope
GEOMETRY_INLINE float PathSegment::GetSlope() const
{
    if (start->x == end->x) {
        return VERTICAL_SLOPE;
    }
    return (start->y - end->y) / (start->x - end->x);
}

// PathSegment::GetOffset
GEOMETRY_INLINE float PathSegment::GetOffset() const
{
    return end->y - GetSlope() * end->x;
}

// IsBetween: says whether a value lies between two others or nearly so
GEOMETRY_INLINE int IsBetween(float value, float first, float second)
{
    float low = first > second ? second : first;
    float high = first < second ? second : first;

    return value >= low - 0.001f && high + 0.001f >= value;
}

// PathSegment::GetSide
GEOMETRY_INLINE float PathSegment::GetSide(const PathSegment &other) const
{
    float normal_x;
    float normal_y;
    float side;

    other.GetNormal(&normal_x, &normal_y);
    side = normal_y * GetHeight();
    side += normal_x * GetWidth();
    return side;
}

// PathSegment::GetLength
GEOMETRY_INLINE float PathSegment::GetLength() const
{
    float dy = start->y - end->y;
    float dx = start->x - end->x;

    return (float)sqrt(dx * dx + dy * dy);
}

// NodeRouteRow::operator[]: the route to another node
GEOMETRY_INLINE NodeRoute &NodeRouteRow::operator[](unsigned long column)
{
    unsigned long low;
    unsigned long high;
    unsigned long below;
    unsigned long route;

    if (column > row) {
        low = row;
        high = column;
    } else {
        low = column;
        high = row;
    }
    route = size * (size + 1) / 2;
    below = size - low;
    route -= below * (below + 1) / 2;
    route = route - low + high;
    index = route;
    return routes[route];
}

// NodeRouteTable::GetIndex
GEOMETRY_INLINE unsigned long NodeRouteTable::GetIndex(long first, long second) const
{
    unsigned long low;
    unsigned long high;

    if (first > second) {
        low = second;
        high = first;
    } else {
        low = first;
        high = second;
    }
    return size * (size + 1) / 2 - (size - low) * (size - low + 1) / 2 - low + high;
}

// NodeRouteTable::SetSize
GEOMETRY_INLINE int NodeRouteTable::SetSize(unsigned long nodes)
{
    if (routes) {
        SND_fn_vFreeSnd(routes);
    }
    size = nodes;
    routes = (NodeRoute *)SND_fn_pvMallocSnd((size * size / 2 + size / 2 + 1) * sizeof(NodeRoute));
    return routes != 0;
}

// NodeRouteTable::Create
GEOMETRY_INLINE int NodeRouteTable::Create(unsigned long nodes)
{
    if (routes) {
        SND_fn_vFreeSnd(routes);
    }
    size = nodes;
    routes = (NodeRoute *)SND_fn_pvMallocSnd((size * size / 2 + size / 2 + 1) * sizeof(NodeRoute));
    return routes != 0;
}

// NodeRouteTable::GetByteSize
GEOMETRY_INLINE unsigned long NodeRouteTable::GetByteSize()
{
    return (size * size / 2 + size / 2 + 1) * sizeof(NodeRoute);
}

// NodeRouteTable::GetNext
GEOMETRY_INLINE long NodeRouteTable::GetNext(unsigned long first, unsigned long second) const
{
    unsigned long route = GetIndex(first, second);

    if (first > second) {
        return routes[route].next_down;
    }
    return routes[route].next_up;
}

// NodeRouteTable::SetNext
GEOMETRY_INLINE void NodeRouteTable::SetNext(unsigned long first, unsigned long second, long next)
{
    if (first > second) {
        routes[GetIndex(first, second)].next_down = next;
    } else {
        routes[GetIndex(first, second)].next_up = next;
        if (first == second) {
            routes[GetIndex(first, second)].next_down = next;
        }
    }
}

#endif
