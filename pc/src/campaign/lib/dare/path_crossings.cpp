// path_crossings.cpp -- where the straight ways between nodes meet
#include "zone_geometry_inline.h"

#define NEARLY_PARALLEL 0.00001f

// PathSegment::Intersect: also gives the point at which the two lines meet
int PathSegment::Intersect(const PathSegment &other, PathNode *crossing) const
{
    float divisor;
    float other_part;
    float part;

    if (*start == *other.start || *start == *other.end) {
        crossing->x = start->x;
        crossing->y = start->y;
        crossing->zone = start->zone;
        return 1;
    }
    if (*end == *other.end || *end == *other.start) {
        crossing->x = end->x;
        crossing->y = end->y;
        crossing->zone = end->zone;
        return 1;
    }
    divisor = (end->x - start->x) * (other.end->y - other.start->y)
        - (end->y - start->y) * (other.end->x - other.start->x);
    if (fabs(divisor) < NEARLY_PARALLEL) {
        crossing->x = start->x;
        crossing->y = start->y;
        crossing->zone = start->zone;
        return 0;
    }
    other_part = (end->x - start->x) * (start->y - other.start->y)
        - (end->y - start->y) * (start->x - other.start->x);
    part = ((other.end->x - other.start->x) * (start->y - other.start->y)
            - (other.end->y - other.start->y) * (start->x - other.start->x))
        / divisor;
    crossing->x = (end->x - start->x) * part + start->x;
    crossing->y = (end->y - start->y) * part + start->y;
    crossing->zone = start->zone;
    if ((other_part > 0.0f && divisor >= 0.0f && other_part <= divisor)
        || (other_part < 0.0f && divisor <= 0.0f && other_part >= divisor) || other_part == 0.0f) {
        if (part >= 0.0f && part <= 1.0f) {
            return 1;
        }
    }
    return 0;
}

// PathNode::IsPassed: says whether the way between two nodes crosses the line from a third one
int PathNode::IsPassed(PathNode *from, PathNode *other, PathNode *to)
{
    PathSegment way;
    PathSegment line;
    PathNode crossing;

    way.start = from;
    way.end = to;
    line.start = other;
    line.end = this;
    return way.Intersect(line, &crossing) ? 1 : crossing == *this;
}

// PathSegment::GetCosine: the cosine of the angle between two segments
float PathSegment::GetCosine(const PathSegment &other) const
{
    float length = other.GetLength();
    float other_x;
    float other_y;
    float x;
    float y;

    if (length == 0.0f) {
        return 1.0f;
    }
    length = 1.0f / length;
    other_x = (other.end->x - other.start->x) * length;
    other_y = (other.end->y - other.start->y) * length;
    length = GetLength();
    if (length == 0.0f) {
        return 1.0f;
    }
    length = 1.0f / length;
    y = (end->y - start->y) * length;
    x = (end->x - start->x) * length;
    return y * other_y + x * other_x;
}
