// point3.cpp -- points in three dimensions
#include "point_types.h"
#include <math.h>

#pragma intrinsic(fabs)

// Point3: a point at a place
Point3::Point3(float x, float y, float z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}

// Point3::Set: takes a place in the plane
void Point3::Set(const Point2 &other)
{
    x = other.x;
    y = other.y;
    z = 0.0f;
}

// Point3::Set
void Point3::Set(const Point3 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
}

// Point3::operator=
Point3 &Point3::operator=(const Point3 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
}

// Point3::IsNotAt
int Point3::IsNotAt(float at_x, float at_y, float at_z) const
{
    return x != at_x || y != at_y || z != at_z;
}

// Point3::operator+
Point3 Point3::operator+(const Point3 &other) const
{
    return Point3(x + other.x, y + other.y, z + other.z);
}

// Point3::operator+=
Point3 &Point3::operator+=(const Point3 &other)
{
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

// Point3::operator-
Point3 Point3::operator-(const Point3 &other) const
{
    return Point3(x - other.x, y - other.y, z - other.z);
}

// Point3::operator*
Point3 Point3::operator*(const float &factor) const
{
    return Point3(x * factor, y * factor, z * factor);
}

// Point3::operator+
Point3 Point3::operator+(const Vector3 &direction) const
{
    return Point3(x + direction.x, y + direction.y, z + direction.z);
}

// Point3::operator+=
Point3 &Point3::operator+=(const Vector3 &direction)
{
    x += direction.x;
    y += direction.y;
    z += direction.z;
    return *this;
}

// Point3::operator=: takes a place in the plane
Point3 &Point3::operator=(const Point2 &other)
{
    x = other.x;
    y = other.y;
    z = 0.0f;
    return *this;
}

// Point3: a copy of a point
Point3::Point3(const Point3 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
}

// Point3::Abs
Point3 Point3::Abs() const
{
    return Point3((float)fabs(x), (float)fabs(y), (float)fabs(z));
}
