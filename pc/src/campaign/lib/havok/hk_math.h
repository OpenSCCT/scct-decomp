// hk_math.h -- vectors, rotations and transforms of the Havok library
//
// hkVector4, hkQuaternion, hkMatrix3, hkRotation and hkTransform are names in the library's own type table. The names
// of the members and functions are invented unless a comment says more.
#ifndef CAMPAIGN_LIB_HAVOK_HK_MATH_H
#define CAMPAIGN_LIB_HAVOK_HK_MATH_H

#include <math.h>
#include "havok_base.h"

class hkMatrix3;
class hkQuaternion;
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

inline int hkMax(int a, int b)
{
    return a > b ? a : b;
}

inline hkReal hkMax(hkReal a, hkReal b)
{
    return a > b ? a : b;
}

inline hkReal hkMin(hkReal a, hkReal b)
{
    return a < b ? a : b;
}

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
    __forceinline void setCross(const hkVector4& a, const hkVector4& b)
    {
        hkReal newX = a.y * b.z - a.z * b.y;
        hkReal newY = a.z * b.x - a.x * b.z;
        hkReal newZ = a.x * b.y - a.y * b.x;
        x = newX;
        y = newY;
        z = newZ;
        w = 0.0f;
    }
    void setAdd(const hkVector4& a, const hkVector4& b)
    {
        x = a.x + b.x;
        y = a.y + b.y;
        z = a.z + b.z;
        w = a.w + b.w;
    }
    // The sum of the coordinates; the fourth number is that of the first vector.
    void setAdd3(const hkVector4& a, const hkVector4& b)
    {
        x = a.x + b.x;
        y = a.y + b.y;
        z = a.z + b.z;
        w = a.w;
    }
    void setSub(const hkVector4& a, const hkVector4& b)
    {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
        w = a.w - b.w;
    }
    // The same with a difference.
    void setSub3(const hkVector4& a, const hkVector4& b)
    {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
        w = a.w;
    }
    void setXyzWithW(const hkVector4& a, hkReal newW); // 0x5157d0
    // The same inside its callers.
    void setXyzW(const hkVector4& a, hkReal newW)
    {
        *this = a;
        (*this)(3) = newW;
    }
    // The sign of all four numbers.
    void setNeg4(const hkVector4& a)
    {
        x = -a.x;
        y = -a.y;
        z = -a.z;
        w = -a.w;
    }
    // A small number that takes the place of the last one.
    unsigned short getInt16W() const { return *reinterpret_cast<const unsigned short*>(&w); }
    void setMul(hkReal s, const hkVector4& a)
    {
        x = s * a.x;
        y = s * a.y;
        z = s * a.z;
        w = s * a.w;
    }
    __forceinline void addMul(hkReal s, const hkVector4& a)
    {
        x += s * a.x;
        y += s * a.y;
        z += s * a.z;
        w += s * a.w;
    }
    // Drops the signs.
    void setAbs(const hkVector4& a)
    {
        x = hkMath::fabs(a.x);
        y = hkMath::fabs(a.y);
        z = hkMath::fabs(a.z);
        w = hkMath::fabs(a.w);
    }
    // The number of the axis along which the vector is longest.
    __forceinline int getLargestAxis() const // 0x577560
    {
        hkVector4 size;
        size.setAbs(*this);
        if (size.x < size.y) {
            return size.y < size.z ? 2 : 1;
        }
        return size.x < size.z ? 2 : 0;
    }
    // The smaller and the larger of each pair of numbers.
    __forceinline void setMin(const hkVector4& a, const hkVector4& b)
    {
        x = a.x < b.x ? a.x : b.x;
        y = a.y < b.y ? a.y : b.y;
        z = a.z < b.z ? a.z : b.z;
        w = a.w < b.w ? a.w : b.w;
    }
    __forceinline void setMax(const hkVector4& a, const hkVector4& b)
    {
        x = a.x > b.x ? a.x : b.x;
        y = a.y > b.y ? a.y : b.y;
        z = a.z > b.z ? a.z : b.z;
        w = a.w > b.w ? a.w : b.w;
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, hkReal s)
    {
        *this = a;
        addMul(s, b);
    }
    // Turns a direction. The first one is a call in retail (0x56ee10), the second one stands inside its callers.
    // From a on to b: a for 0, b for 1.
    __forceinline void setInterpolated(const hkVector4& a, const hkVector4& b, hkReal t)
    {
        hkReal s = 1.0f - t;
        x = b.x * t + a.x * s;
        y = b.y * t + a.y * s;
        z = b.z * t + a.z * s;
        w = b.w * t + a.w * s;
    }
    void setRotated(const hkRotation& rotation, const hkVector4& direction);
    void setRotatedInline(const hkRotation& rotation, const hkVector4& direction);
    void setProductColumn(const hkRotation& rotation, const hkVector4& direction);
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
    void setInverseTransformed(const hkTransform& transform, const hkVector4& point); // 0x56edb0
    // The same inside its callers.
    void setInverseTransformedPoint(const hkTransform& transform, const hkVector4& point);
    void setInverseTransformedInline(const hkTransform& transform, const hkVector4& point);
    void setRotated(const hkQuaternion& rotation, const hkVector4& direction);        // 0xd7570
    void setInverseRotated(const hkQuaternion& rotation, const hkVector4& direction); // 0x1b8260
    void setMul(const hkMatrix3& matrix, const hkVector4& vector);                  // 0x56eed0
    void setNeg(const hkVector4& a)
    {
        x = -a.x;
        y = -a.y;
        z = -a.z;
        w = -a.w;
    }
    // Changes the sign of each coordinate whose partner is negative.
    __forceinline void flipSigns3(const hkVector4& signs)
    {
        *(unsigned int*)&x ^= *(const unsigned int*)&signs.x & 0x80000000;
        *(unsigned int*)&y ^= *(const unsigned int*)&signs.y & 0x80000000;
        *(unsigned int*)&z ^= *(const unsigned int*)&signs.z & 0x80000000;
    }
    // A bit for each number that is less than the other one: 8 for x, 4 for y, 2 for z and 1 for w.
    __forceinline int getLessMask(const hkVector4& other) const
    {
        bool lessX = x < other.x;
        bool lessY = y < other.y;
        bool lessZ = z < other.z;
        bool lessW = w < other.w;
        return lessX * 8 | lessY * 4 | lessZ * 2 | lessW;
    }
    // One divided by the length; 0 for a zero vector.
    hkReal inverseLength3() const
    {
        hkReal lengthSquared = lengthSquared3();
        return lengthSquared != 0.0f ? 1.0f / (hkReal)sqrt(lengthSquared) : 0.0f;
    }
    // Makes the length 1 and returns what it was.
    __forceinline hkReal normalizeWithLength3()
    {
        hkReal length = length3();
        setMul(1.0f / length);
        return length;
    }
    hkReal length3() const { return (hkReal)sqrt(lengthSquared3()); }
    // Some vector at a right angle to this one, of another length.
    __forceinline void setPerpendicular(const hkVector4& vector)
    {
        int smallest = 0;
        int first = 1;
        int second = 2;
        hkReal sizeX = hkMath::fabs(vector(0));
        hkReal sizeY = hkMath::fabs(vector(1));
        hkReal sizeZ = hkMath::fabs(vector(2));
        if (sizeY < sizeX) {
            first = 0;
            sizeX = sizeY;
            smallest = 1;
        }
        if (sizeZ < sizeX) {
            second = smallest;
            smallest = 2;
        }
        (*this)(smallest) = 0.0f;
        (*this)(first) = vector(second);
        (*this)(second) = -vector(first);
    }
    void setMul4(const hkVector4& a, const hkVector4& b)
    {
        x = a.x * b.x;
        y = a.y * b.y;
        z = a.z * b.z;
        w = a.w * b.w;
    }
    void mul4(const hkVector4& other)
    {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        w *= other.w;
    }
    void add(const hkVector4& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        w += other.w;
    }
    void sub(const hkVector4& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        w -= other.w;
    }
    // Leaves w alone.
    void sub3(const hkVector4& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
    }
    hkReal dot4(const hkVector4& other) const
    {
        return x * other.x + y * other.y + z * other.z + w * other.w;
    }
    hkReal length4() const { return (hkReal)sqrt(dot4(*this)); }
    hkReal sum3() const { return x + y + z; }
    // Whether no coordinate differs by more than the tolerance.
    __forceinline hkBool equals3(const hkVector4& other, hkReal tolerance) const
    {
        hkVector4 difference;
        difference.setSub(*this, other);
        difference.setAbs(difference);
        bool largerX = tolerance < difference.x;
        bool largerY = tolerance < difference.y;
        bool largerZ = tolerance < difference.z;
        bool largerW = tolerance < difference.w;
        return (((largerX * -8) | (largerY * 4) | (largerZ * 2) | largerW) & 0xe) == 0;
    }
    // Turns a direction the other way round, inside its callers.
    // Does no number differ from the other one by more than tolerance (0x598bc0)?
    __forceinline hkBool equals4(const hkVector4& other, hkReal tolerance) const
    {
        hkVector4 difference;
        difference.setSub(*this, other);
        difference.setAbs(difference);
        bool largerX = tolerance < difference.x;
        bool largerY = tolerance < difference.y;
        bool largerZ = tolerance < difference.z;
        bool largerW = tolerance < difference.w;
        return (largerX * 8 | largerY * 4 | largerZ * 2 | largerW) == 0;
    }
    void setInverseRotatedInline(const hkRotation& rotation, const hkVector4& direction);
    // Whether the numbers are numbers.
    hkBool isOk3() const;                         // 0x56ec60
    hkBool isOk4() const;                         // 0x56eca0
    hkBool isNormalized3(hkReal tolerance) const; // 0x56ece0
};

// 0x1131be30: four zeros. The name is invented.
extern hkVector4 hkZeroVector;

// A rotation as a quaternion.
class hkQuaternion {
public:
    hkVector4 m_vector;

    hkQuaternion() {}
    hkQuaternion(hkReal x, hkReal y, hkReal z, hkReal w); // 0x56fa10
    hkQuaternion(const hkVector4& axis, hkReal angle) { setAxisAngle(axis, angle); }

    void setIdentity()
    {
        m_vector.setZero();
        m_vector(3) = 1.0f;
    }
    // Makes the length 1. A zero quaternion stays as it is.
    __forceinline void normalize()
    {
        hkVector4& v = m_vector;
        hkReal lengthSquared = v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;
        hkReal scale = lengthSquared != 0.0f ? 1.0f / (hkReal)sqrt(lengthSquared) : 0.0f;
        v.setMul(scale);
    }
    void setAxisAngle(const hkVector4& axis, hkReal angle); // 0x56fa30
    // Adds a part of another one, by way of products of their own.
    __forceinline void addMul(hkReal s, const hkQuaternion& a)
    {
        hkReal productX = s * a.m_vector.x;
        hkReal productY = s * a.m_vector.y;
        hkReal productZ = s * a.m_vector.z;
        hkReal productW = s * a.m_vector.w;
        m_vector.x += productX;
        m_vector.y += productY;
        m_vector.z += productZ;
        m_vector.w += productW;
    }
    // The same as normalize, as a call in retail.
    void renormalize(); // 0x568530
    hkReal length() const; // 0x56f9e0
    hkBool isOk() const;   // 0x56fcf0
    // A rotation between two others.
    void setSlerp(const hkQuaternion& a, const hkQuaternion& b, hkReal t); // 0x56fb90
    void setMul(const hkQuaternion& a, const hkQuaternion& b); // 0x5687d0
    void setMulInverse(const hkQuaternion& a, const hkQuaternion& b); // 0x576300
    void getAxis(hkVector4& axis) const; // 0x1b7480
    hkReal calcAngle() const;            // 0x1b7430, the same as getAngle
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

    hkReal& operator()(int row, int column) { return (&m_column0)[column](row); }
    const hkReal& operator()(int row, int column) const { return (&m_column0)[column](row); }

    __forceinline void setIdentity()
    {
        m_column0.setZero();
        m_column1.setZero();
        m_column2.setZero();
        m_column0(0) = 1.0f;
        m_column1(1) = 1.0f;
        m_column2(2) = 1.0f;
    }
    void setZero()
    {
        m_column0.setZero();
        m_column1.setZero();
        m_column2.setZero();
    }
    // Three numbers on the diagonal, 0 elsewhere.
    void setDiagonal(hkReal a, hkReal b, hkReal c)
    {
        m_column0.setZero();
        m_column1.setZero();
        m_column2.setZero();
        m_column0(0) = a;
        m_column1(1) = b;
        m_column2(2) = c;
    }
    void setRows(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_column0.set(a(0), b(0), c(0));
        m_column1.set(a(1), b(1), c(1));
        m_column2.set(a(2), b(2), c(2));
    }
    hkReal getDeterminant() const
    {
        hkVector4 cross;
        cross.setCross(m_column1, m_column2);
        return m_column0.dot3(cross);
    }
    hkBool isOk() const;                                                          // 0x56ef30
    hkBool isApproximatelyEqual(const hkMatrix3& other, hkReal tolerance) const; // 0x56f070
    void transpose();                                                             // 0x56ef70
    void setTranspose(const hkMatrix3& other);                                    // 0x56efa0
    void setMul(hkReal s, const hkMatrix3& other);                                // 0x56eff0
    // The matrix that makes a cross product with the vector.
    void setCrossMatrix(const hkVector4& vector); // 0x56f290
    void add(const hkMatrix3& other);             // 0x56f2e0
    void sub(const hkMatrix3& other);             // 0x56f350
    void mul(hkReal s);                           // 0x56f3c0
    // Returns 1 when the matrix has no inverse.
    int invert(hkReal tolerance); // 0x56f6c0
};

class hkRotation : public hkMatrix3 {
public:
    hkRotation() {}
    explicit hkRotation(const hkQuaternion& rotation) { set(rotation); }

    void set(const hkQuaternion& rotation);                  // 0x56fd70
    void setAxisAngle(const hkVector4& axis, hkReal angle);  // 0x56fe50
    void setMul(const hkRotation& a, const hkRotation& b);        // 0x56f490
    void mul(const hkRotation& other);                            // 0x56f850
    // Turns further about one of the three axes.
    void rotateAboutAxis(int axis, hkReal angle); // 0x56f590
    void setMulInverse(const hkRotation& a, const hkRotation& b); // 0x56f920
    // Expresses the rotation in the axes of a matrix.
    void changeBasis(const hkMatrix3& basis); // 0x56f9b0
};

__forceinline void hkVector4::setRotatedInline(const hkRotation& rotation, const hkVector4& direction)
{
    hkReal dx = direction(0);
    hkReal dy = direction(1);
    hkReal dz = direction(2);
    x = dx * rotation.m_column0.x + dy * rotation.m_column1.x + dz * rotation.m_column2.x;
    y = dx * rotation.m_column0.y + dy * rotation.m_column1.y + dz * rotation.m_column2.y;
    z = dx * rotation.m_column0.z + dy * rotation.m_column1.z + dz * rotation.m_column2.z;
    (*this)(3) = 0.0f;
}

// A column of a product of two rotations. It is setRotatedInline with the columns named first, which retail shows by
// the order of its sums.
__forceinline void hkVector4::setProductColumn(const hkRotation& rotation, const hkVector4& direction)
{
    const hkVector4& column0 = rotation.m_column0;
    const hkVector4& column1 = rotation.m_column1;
    const hkVector4& column2 = rotation.m_column2;
    hkReal dx = direction(0);
    hkReal dy = direction(1);
    hkReal dz = direction(2);
    x = dx * column0.x + dy * column1.x + dz * column2.x;
    y = dx * column0.y + dy * column1.y + dz * column2.y;
    z = dx * column0.z + dy * column1.z + dz * column2.z;
    (*this)(3) = 0.0f;
}

__forceinline void hkVector4::setInverseRotatedInline(const hkRotation& rotation, const hkVector4& direction)
{
    const hkVector4& column0 = rotation.m_column0;
    const hkVector4& column1 = rotation.m_column1;
    const hkVector4& column2 = rotation.m_column2;
    hkReal dx = direction(0);
    hkReal dy = direction(1);
    hkReal dz = direction(2);
    x = dx * column0.x + dy * column0.y + dz * column0.z;
    y = dx * column1.x + dy * column1.y + dz * column1.z;
    z = dx * column2.x + dy * column2.y + dz * column2.z;
    (*this)(3) = 0.0f;
}

// A rotation and a translation.
class hkTransform {
public:
    HK_SIZED_ALLOCATION(hkTransform, HK_USE_MATH)

    hkRotation m_rotation;
    hkVector4 m_translation;

    hkTransform() {}
    __forceinline hkTransform(const hkTransform& other)
        : m_rotation(other.m_rotation), m_translation(other.m_translation)
    {
    }
    // Takes the numbers of another transform over; the name is invented.
    __forceinline void set(const hkTransform& other)
    {
        m_rotation.m_column0 = other.m_rotation.m_column0;
        m_rotation.m_column1 = other.m_rotation.m_column1;
        m_rotation.m_column2 = other.m_rotation.m_column2;
        m_translation = other.m_translation;
    }
    hkTransform(const hkQuaternion& rotation, const hkVector4& translation)
    {
        m_rotation.set(rotation);
        m_translation = translation;
    }

    void setMul(const hkTransform& a, const hkTransform& b); // 0x56e850
    void setMulEq(const hkTransform& other);                 // 0x56eb60
    void setInverse(const hkTransform& other);               // 0x56e7d0
    void setMulInverseMul(const hkTransform& a, const hkTransform& b); // 0x56e9b0
    void setMulMulInverse(const hkTransform& a, const hkTransform& b); // 0x56ebf0
    // The transform as a matrix of 16 numbers.
    void getMatrix(hkReal* matrix) const; // 0x56e6b0
    void setMatrix(const hkReal* matrix); // 0x56e720
    hkBool isOk() const;                  // 0x56e790
    // 0x5867b0
    hkBool isApproximatelyEqual(const hkTransform& other, hkReal tolerance) const;
    __forceinline void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
};

// Whether neither the turn nor the movement differs by more than the tolerance.
inline hkBool hkTransform::isApproximatelyEqual(const hkTransform& other, hkReal tolerance) const
{
    return m_rotation.isApproximatelyEqual(other.m_rotation, tolerance)
        && m_translation.equals3(other.m_translation, tolerance);
}

// 0x111cf450: no turn and no movement.
extern hkTransform hkIdentityTransform;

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

__forceinline void hkVector4::setInverseTransformedInline(const hkTransform& transform, const hkVector4& point)
{
    hkReal px = point.x - transform.m_translation.x;
    hkReal py = point.y - transform.m_translation.y;
    hkReal pz = point.z - transform.m_translation.z;
    x = px * transform.m_rotation.m_column0.x + py * transform.m_rotation.m_column0.y + pz * transform.m_rotation.m_column0.z;
    y = px * transform.m_rotation.m_column1.x + py * transform.m_rotation.m_column1.y + pz * transform.m_rotation.m_column1.z;
    z = px * transform.m_rotation.m_column2.x + py * transform.m_rotation.m_column2.y + pz * transform.m_rotation.m_column2.z;
}

// The same by way of a vector of its own.
__forceinline void hkVector4::setInverseTransformedPoint(const hkTransform& transform, const hkVector4& point)
{
    hkVector4 relative;
    relative.setSub(point, transform.m_translation);
    hkReal dx = relative.x;
    hkReal dz = relative.z;
    hkReal dy = relative.y;
    x = dx * transform.m_rotation.m_column0.x + dy * transform.m_rotation.m_column0.y + dz * transform.m_rotation.m_column0.z;
    y = dx * transform.m_rotation.m_column1.x + dy * transform.m_rotation.m_column1.y + dz * transform.m_rotation.m_column1.z;
    z = dx * transform.m_rotation.m_column2.x + dy * transform.m_rotation.m_column2.y + dz * transform.m_rotation.m_column2.z;
}

#endif // CAMPAIGN_LIB_HAVOK_HK_MATH_H
