// matrix3.cpp -- hkVector4, hkMatrix3 and hkRotation: the functions that are not inline
//
// The library's own type table names the classes. The names of the functions are invented.
#include "number_check.h"

// hkVector4::isOk3: whether the three coordinates are numbers.
hkBool hkVector4::isOk3() const
{
    return areNumbers(&x, 3);
}

// hkVector4::isOk4: whether all four numbers are numbers.
hkBool hkVector4::isOk4() const
{
    return areNumbers(&x, 4);
}

// hkVector4::isNormalized3: whether the length is 1.
hkBool hkVector4::isNormalized3(hkReal tolerance) const
{
    hkBool numbers = isOk3();
    if (numbers && hkMath::fabs(lengthSquared3() - 1.0f) < tolerance) {
        return true;
    }
    return false;
}

// hkVector4::setTransformedPoint: turns a point by the rotation and moves it by the translation.
void hkVector4::setTransformedPoint(const hkTransform& transform, const hkVector4& point)
{
    hkReal px = point(0);
    hkReal py = point(1);
    hkReal pz = point(2);
    (*this)(0) = px * transform.m_rotation(0, 0) + py * transform.m_rotation(0, 1)
        + pz * transform.m_rotation(0, 2)
        + transform.m_translation(0);
    (*this)(1) = px * transform.m_rotation(1, 0) + py * transform.m_rotation(1, 1)
        + pz * transform.m_rotation(1, 2)
        + transform.m_translation(1);
    (*this)(2) = px * transform.m_rotation(2, 0) + py * transform.m_rotation(2, 1)
        + pz * transform.m_rotation(2, 2)
        + transform.m_translation(2);
    (*this)(3) = 0.0f;
}

// hkVector4::setInverseTransformed: the way back of setTransformedPoint. It leaves w alone.
void hkVector4::setInverseTransformed(const hkTransform& transform, const hkVector4& point)
{
    setInverseTransformedInline(transform, point);
}

// hkVector4::setRotated: turns a direction.
void hkVector4::setRotated(const hkRotation& rotation, const hkVector4& direction)
{
    hkReal dx = direction(0);
    hkReal dy = direction(1);
    hkReal dz = direction(2);
    (*this)(0) = dx * rotation(0, 0) + dy * rotation(0, 1) + dz * rotation(0, 2);
    (*this)(1) = dx * rotation(1, 0) + dy * rotation(1, 1) + dz * rotation(1, 2);
    (*this)(2) = dx * rotation(2, 0) + dy * rotation(2, 1) + dz * rotation(2, 2);
    (*this)(3) = 0.0f;
}

// hkVector4::setInverseRotated: turns a direction the other way round.
void hkVector4::setInverseRotated(const hkRotation& rotation, const hkVector4& direction)
{
    hkReal dx = direction(0);
    hkReal dy = direction(1);
    hkReal dz = direction(2);
    (*this)(0) = dx * rotation(0, 0) + dy * rotation(1, 0) + dz * rotation(2, 0);
    (*this)(1) = dx * rotation(0, 1) + dy * rotation(1, 1) + dz * rotation(2, 1);
    (*this)(2) = dx * rotation(0, 2) + dy * rotation(1, 2) + dz * rotation(2, 2);
    (*this)(3) = 0.0f;
}

// hkVector4::setMul: a vector times a matrix.
void hkVector4::setMul(const hkMatrix3& matrix, const hkVector4& vector)
{
    hkReal dx = vector(0);
    hkReal dy = vector(1);
    hkReal dz = vector(2);
    (*this)(0) = dx * matrix(0, 0) + dy * matrix(0, 1) + dz * matrix(0, 2);
    (*this)(1) = dx * matrix(1, 0) + dy * matrix(1, 1) + dz * matrix(1, 2);
    (*this)(2) = dx * matrix(2, 0) + dy * matrix(2, 1) + dz * matrix(2, 2);
    (*this)(3) = 0.0f;
}

// Exchanges two numbers.
static __forceinline void exchange(hkReal& a, hkReal& b)
{
    hkReal old = a;
    a = b;
    b = old;
}

// hkMatrix3::isOk: whether all 12 numbers are numbers.
hkBool hkMatrix3::isOk() const
{
    return areNumbers(&m_column0.x, 12);
}

// hkMatrix3::transpose
void hkMatrix3::transpose()
{
    exchange(m_column1(0), m_column0(1));
    exchange(m_column2(0), m_column0(2));
    exchange(m_column2(1), m_column1(2));
}

// hkMatrix3::setTranspose
void hkMatrix3::setTranspose(const hkMatrix3& other)
{
    m_column0(0) = other.m_column0(0);
    m_column1(1) = other.m_column1(1);
    m_column2(2) = other.m_column2(2);
    m_column0(3) = 0.0f;
    m_column1(3) = 0.0f;
    m_column2(3) = 0.0f;
    m_column0(1) = other.m_column1(0);
    m_column1(0) = other.m_column0(1);
    m_column0(2) = other.m_column2(0);
    m_column2(0) = other.m_column0(2);
    m_column1(2) = other.m_column2(1);
    m_column2(1) = other.m_column1(2);
}

// hkMatrix3::setMul: every number times s.
void hkMatrix3::setMul(hkReal s, const hkMatrix3& other)
{
    m_column0.setMul(s, other.m_column0);
    m_column1.setMul(s, other.m_column1);
    m_column2.setMul(s, other.m_column2);
}

// hkMatrix3::isApproximatelyEqual: whether no coordinate differs by more than the tolerance.
hkBool hkMatrix3::isApproximatelyEqual(const hkMatrix3& other, hkReal tolerance) const
{
    return (m_column0.equals3(other.m_column0, tolerance) && m_column1.equals3(other.m_column1,
        tolerance)
        && m_column2.equals3(other.m_column2, tolerance));
}

// hkMatrix3::setCrossMatrix: times a vector it gives the cross product with this vector.
void hkMatrix3::setCrossMatrix(const hkVector4& vector)
{
    m_column0.set(0.0f, vector.z, -vector.y);
    m_column1.set(-vector.z, 0.0f, vector.x);
    m_column2.set(vector.y, -vector.x, 0.0f);
}

// hkMatrix3::sub
void hkMatrix3::sub(const hkMatrix3& other)
{
    m_column0.sub(other.m_column0);
    m_column1.sub(other.m_column1);
    m_column2.sub(other.m_column2);
}

// hkMatrix3::mul: every number times s.
void hkMatrix3::mul(hkReal s)
{
    m_column0.setMul(s);
    m_column1.setMul(s);
    m_column2.setMul(s);
}

// hkRotation::setMul: first b, then a.
void hkRotation::setMul(const hkRotation& a, const hkRotation& b)
{
    for (int i = 0; i < 3; i++) {
        (&m_column0)[i].setProductColumn(a, (&b.m_column0)[i]);
    }
}

// hkRotation::mul: puts another rotation in front of this one.
void hkRotation::mul(const hkRotation& other)
{
    hkRotation product;
    product.setMul(*this, other);
    *this = product;
}

// hkRotation::setMulInverse: first the way back of b, then a.
void hkRotation::setMulInverse(const hkRotation& a, const hkRotation& b)
{
    hkRotation inverse = b;
    inverse.transpose();
    setMul(a, inverse);
}

// hkRotation::changeBasis
void hkRotation::changeBasis(const hkMatrix3& basis)
{
    hkRotation part;
    part.setMulInverse(*this, (const hkRotation&)basis);
    setMul((const hkRotation&)basis, part);
}
