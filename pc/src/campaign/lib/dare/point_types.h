// point_types.h -- points and directions in two and three dimensions
#ifndef CAMPAIGN_LIB_DARE_POINT_TYPES_H
#define CAMPAIGN_LIB_DARE_POINT_TYPES_H

// No symbol names these types or their members: all names are invented.

struct Vector2 {
    Vector2();
    Vector2(float x, float y);
    Vector2 operator-() const;
    float Dot(const Vector2 &other) const;
    float GetSquaredLength() const;
    Vector2 GetNormal() const;

    float x;
    float y;
};

struct Point2 {
    Point2();
    Point2(float x, float y);
    Point2(const Point2 &other);
    void Set(const Point2 &other);
    Point2 &operator=(const Point2 &other);
    int IsAt(float at_x, float at_y) const;
    int IsNotAt(float at_x, float at_y) const;
    int IsBelow(const float &limit) const;
    Point2 operator+(const Point2 &other) const;
    Point2 operator-(const Point2 &other) const;
    Point2 operator*(const float &factor) const;
    Point2 operator+(const Vector2 &direction) const;
    Point2 Abs() const;
    Point2 Clamp(const Point2 &first, const Point2 &second) const;

    float x;
    float y;
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Point3 {
    Point3() {}
    Point3(float x, float y, float z);
    Point3(const Point3 &other);
    void Set(const Point2 &other);
    void Set(const Point3 &other);
    Point3 &operator=(const Point2 &other);
    Point3 &operator=(const Point3 &other);
    int IsNotAt(float at_x, float at_y, float at_z) const;
    Point3 operator+(const Point3 &other) const;
    Point3 &operator+=(const Point3 &other);
    Point3 operator-(const Point3 &other) const;
    Point3 operator*(const float &factor) const;
    Point3 operator+(const Vector3 &direction) const;
    Point3 &operator+=(const Vector3 &direction);
    Point3 Abs() const;

    float x;
    float y;
    float z;
};

#endif
