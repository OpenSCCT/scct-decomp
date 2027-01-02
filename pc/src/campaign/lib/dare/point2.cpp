// point2.cpp -- points in two dimensions
#include "point_types.h"
#include <math.h>

#pragma intrinsic(fabs)

#define MINIMUM(first, second) ((first) < (second) ? (first) : (second))
#define MAXIMUM(first, second) ((first) > (second) ? (first) : (second))

// Point2: a point at a place
Point2::Point2(float x, float y)
{
    this->x = x;
    this->y = y;
}

// Point2::Set
void Point2::Set(const Point2 &other)
{
    x = other.x;
    y = other.y;
}

// Point2::operator=
Point2 &Point2::operator=(const Point2 &other)
{
    x = other.x;
    y = other.y;
    return *this;
}

// Point2::IsNotAt
int Point2::IsNotAt(float at_x, float at_y) const
{
    return x != at_x || y != at_y;
}

// Point2::IsBelow
int Point2::IsBelow(const float &limit) const
{
    return x < limit && y < limit;
}

// Point2::operator+
Point2 Point2::operator+(const Point2 &other) const
{
    return Point2(x + other.x, y + other.y);
}

// Point2::operator-
Point2 Point2::operator-(const Point2 &other) const
{
    return Point2(x - other.x, y - other.y);
}

// Point2::operator*
Point2 Point2::operator*(const float &factor) const
{
    return Point2(x * factor, y * factor);
}

// Point2::operator+
Point2 Point2::operator+(const Vector2 &direction) const
{
    return Point2(x + direction.x, y + direction.y);
}

// Point2: a copy of a point
Point2::Point2(const Point2 &other)
{
    x = other.x;
    y = other.y;
}

// Point2::Abs
Point2 Point2::Abs() const
{
    return Point2((float)fabs(x), (float)fabs(y));
}

// Point2::Clamp: the nearest point of the rectangle between two corners
Point2 Point2::Clamp(const Point2 &first, const Point2 &second) const
{
    Point2 result(x, y);
    float left = MINIMUM(first.x, second.x);
    float right = MAXIMUM(first.x, second.x);

    if (result.x < left) {
        result.x = left;
    } else if (result.x > right) {
        result.x = right;
    }
    float bottom = MINIMUM(first.y, second.y);
    float top = MAXIMUM(first.y, second.y);

    if (result.y < bottom) {
        result.y = bottom;
    } else if (result.y > top) {
        result.y = top;
    }
    return result;
}
