// hk_math.h -- vectors, rotations and transforms of the Havok library
//
// hkVector4, hkQuaternion, hkMatrix3, hkRotation and hkTransform are names in the library's own type table. The names
// of the members and functions are invented unless a comment says more.
#ifndef CAMPAIGN_LIB_HAVOK_HK_MATH_H
#define CAMPAIGN_LIB_HAVOK_HK_MATH_H

#include <math.h>
#include "havok_base.h"

class hkMatrix3;
class hkRotation;
class hkTransform;

// The library's own names for functions of the C library.
struct hkMath {
    static hkReal fabs(hkReal x) { return (hkReal)::fabs(x); }
    // A number that is a little too large counts as 1.
    static hkReal acos(hkReal x)
    {
        if (fabs(x) >= 1.0f) {
            return x > 0.0f ? 0.0f : 3.14159265f;
        }
        return (hkReal)::acos(x);
    }
};

// Three coordinates and a fourth number, on a 16-byte boundary.
class __declspec(align(16)) hkVector4 {
public:
    hkReal x, y, z, w;

    hkVector4() {}
    hkVector4(hkReal newX, hkReal newY, hkReal newZ, hkReal newW = 0.0f) : x(newX), y(newY), z(newZ), w(newW) {}
    // Written out: a structure with vectors in it is copied number by number in retail (0x5a4620).
    hkVector4(const hkVector4& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}
    hkVector4& operator=(const hkVector4& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }

    hkReal& operator()(int i) { return (&x)[i]; }
    const hkReal& operator()(int i) const { return (&x)[i]; }

    void set(hkReal newX, hkReal newY, hkReal newZ, hkReal newW = 0.0f)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
    void setAll(hkReal value) { x = y = z = w = value; }
    void setZero() { setAll(0.0f); }
    hkReal dot3(const hkVector4& other) const
    {
        hkReal productX = x * other.x;
        hkReal productY = y * other.y;
        hkReal productZ = z * other.z;
        return productX + productY + productZ;
    }
    void setXyz(const hkVector4& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    void setCross(const hkVector4& a, const hkVector4& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
        w = 0.0f;
    }
    void setAdd(const hkVector4& a, const hkVector4& b)
    {
        x = a.x + b.x;
        y = a.y + b.y;
        z = a.z + b.z;
        w = a.w + b.w;
    }
    void setSub(const hkVector4& a, const hkVector4& b)
    {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
        w = a.w - b.w;
    }
    void setMul(hkReal s, const hkVector4& a)
    {
        x = s * a.x;
        y = s * a.y;
        z = s * a.z;
        w = s * a.w;
    }
    void addMul(hkReal s, const hkVector4& a)
    {
        x += s * a.x;
        y += s * a.y;
        z += s * a.z;
        w += s * a.w;
    }
    void setAddMul(const hkVector4& a, const hkVector4& b, hkReal s)
    {
        *this = a;
        addMul(s, b);
    }
    // Turns a direction. The first one is a call in retail (0x56ee10), the second one stands inside its callers.
    void setRotated(const hkRotation& rotation, const hkVector4& direction);
    void setRotatedInline(const hkRotation& rotation, const hkVector4& direction);
    hkReal lengthSquared3() const { return x * x + y * y + z * z; }
    void setMul(hkReal s)
    {
        x *= s;
        y *= s;
        z *= s;
        w *= s;
    }
    // Makes the length 1; a zero vector stays as it is.
    __forceinline void normalize3()
    {
        hkReal lengthSquared = lengthSquared3();
        setMul(lengthSquared != 0.0f ? 1.0f / (hkReal)sqrt(lengthSquared) : 0.0f);
    }
    // Turns a point by the rotation and moves it by the translation.
    void setTransformed(const hkTransform& transform, const hkVector4& point);
    // The same, which is a call in retail (0x56ed40).
    void setTransformedPoint(const hkTransform& transform, const hkVector4& point);
    // Turns a direction the other way round.
    void setInverseRotated(const hkRotation& rotation, const hkVector4& direction); // 0x56ee70
    void setMul(const hkMatrix3& matrix, const hkVector4& vector);                  // 0x56eed0
    void setNeg(const hkVector4& a)
    {
        x = -a.x;
        y = -a.y;
        z = -a.z;
        w = -a.w;
    }
    hkReal length3() const { return (hkReal)sqrt(lengthSquared3()); }
};

// 0x111cf450: the unit vectors.
extern hkVector4 hkUnitVectors[4];

// A rotation as a quaternion.
class hkQuaternion {
public:
    hkVector4 m_vector;

    hkQuaternion() {}
    hkQuaternion(const hkVector4& axis, hkReal angle) { setAxisAngle(axis, angle); }

    void setIdentity()
    {
        m_vector.setZero();
        m_vector(3) = 1.0f;
    }
    void setAxisAngle(const hkVector4& axis, hkReal angle); // 0x56fa30
    void setMul(const hkQuaternion& a, const hkQuaternion& b); // 0x5687d0
    void setFromRotation(const hkMatrix3& rotation); // 0x56fa70
    // The turn back (0x57aea0).
    void setInverse(const hkQuaternion& rotation)
    {
        m_vector.setNeg(rotation.m_vector);
        m_vector.w = rotation.m_vector.w;
    }
    // The angle of the turn.
    hkReal getAngle() const
    {
        return 2.0f * hkMath::acos(hkMath::fabs(m_vector.w));
    }
};

// Three columns.
class hkMatrix3 {
public:
    hkVector4 m_column0;
    hkVector4 m_column1;
    hkVector4 m_column2;

    void setIdentity()
    {
        m_column0.setZero();
        m_column1.setZero();
        m_column2.setZero();
        m_column0(0) = 1.0f;
        m_column1(1) = 1.0f;
        m_column2(2) = 1.0f;
    }
    hkReal getDeterminant() const
    {
        hkVector4 cross;
        cross.setCross(m_column1, m_column2);
        return m_column0.dot3(cross);
    }
};

class hkRotation : public hkMatrix3 {
public:
    hkRotation() {}
    explicit hkRotation(const hkQuaternion& rotation) { set(rotation); }

    void set(const hkQuaternion& rotation);                  // 0x56fd70
    void setAxisAngle(const hkVector4& axis, hkReal angle);  // 0x56fe50
    void setMul(const hkRotation& a, const hkRotation& b);        // 0x56f490
    void setMulInverse(const hkRotation& a, const hkRotation& b); // 0x56f920
    // Expresses the rotation in the axes of a matrix.
    void changeBasis(const hkMatrix3& basis); // 0x56f9b0
};

inline void hkVector4::setRotatedInline(const hkRotation& rotation, const hkVector4& direction)
{
    hkReal dx = direction.x;
    hkReal dy = direction.y;
    hkReal dz = direction.z;
    x = dx * rotation.m_column0.x + dy * rotation.m_column1.x + dz * rotation.m_column2.x;
    y = dx * rotation.m_column0.y + dy * rotation.m_column1.y + dz * rotation.m_column2.y;
    z = dx * rotation.m_column0.z + dy * rotation.m_column1.z + dz * rotation.m_column2.z;
    w = 0.0f;
}

// A rotation and a translation.
class hkTransform {
public:
    hkRotation m_rotation;
    hkVector4 m_translation;

    hkTransform() {}
    hkTransform(const hkQuaternion& rotation, const hkVector4& translation)
    {
        m_rotation.set(rotation);
        m_translation = translation;
    }

    void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
};

__forceinline void hkVector4::setTransformed(const hkTransform& transform, const hkVector4& point)
{
    hkReal px = point.x;
    hkReal py = point.y;
    hkReal pz = point.z;
    x = px * transform.m_rotation.m_column0.x + py * transform.m_rotation.m_column1.x + pz * transform.m_rotation.m_column2.x + transform.m_translation.x;
    y = px * transform.m_rotation.m_column0.y + py * transform.m_rotation.m_column1.y + pz * transform.m_rotation.m_column2.y + transform.m_translation.y;
    z = px * transform.m_rotation.m_column0.z + py * transform.m_rotation.m_column1.z + pz * transform.m_rotation.m_column2.z + transform.m_translation.z;
    w = 0.0f;
}

#endif // CAMPAIGN_LIB_HAVOK_HK_MATH_H
