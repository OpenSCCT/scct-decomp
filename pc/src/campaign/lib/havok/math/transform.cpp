// transform.cpp -- hkTransform: products and inverses
//
// The library's own type table names the class. The names of the functions are invented.
#include "number_check.h"

// hkTransform::getMatrix: writes the transform as four columns of four numbers.
void hkTransform::getMatrix(hkReal* matrix) const
{
    const hkVector4* column = &m_rotation.m_column0;
    for (int i = 0; i < 4; i++) {
        matrix[4 * i] = column[i](0);
        matrix[4 * i + 1] = column[i](1);
        matrix[4 * i + 2] = column[i](2);
        matrix[4 * i + 3] = 0.0f;
    }
    matrix[15] = 1.0f;
}

// hkTransform::setMatrix: reads four columns of four numbers.
void hkTransform::setMatrix(const hkReal* matrix)
{
    hkVector4* column = &m_rotation.m_column0;
    for (int i = 0; i < 4; i++) {
        column[i](0) = matrix[4 * i];
        column[i](1) = matrix[4 * i + 1];
        column[i](2) = matrix[4 * i + 2];
        column[i](3) = 0.0f;
    }
    m_translation(3) = 1.0f;
}

// hkTransform::isOk: whether all 16 numbers are numbers.
hkBool hkTransform::isOk() const
{
    return areNumbers(&m_rotation.m_column0.x, 16);
}

// hkTransform::setInverse
void hkTransform::setInverse(const hkTransform& other)
{
    m_rotation.setTranspose(other.m_rotation);
    hkVector4 back;
    back.setNeg(other.m_translation);
    m_translation.setRotatedInline(m_rotation, back);
}

// hkTransform::setMul: first b, then a.
void hkTransform::setMul(const hkTransform& a, const hkTransform& b)
{
    for (int i = 0; i < 4; i++) {
        (&m_rotation.m_column0)[i].setProductColumn(a.m_rotation, (&b.m_rotation.m_column0)[i]);
    }
    m_translation.add(a.m_translation);
}

// hkTransform::setMulInverseMul: first b, then the way back of a.
void hkTransform::setMulInverseMul(const hkTransform& a, const hkTransform& b)
{
    for (int i = 0; i < 4; i++) {
        const hkVector4& direction = (&b.m_rotation.m_column0)[i];
        hkVector4& column = (&m_rotation.m_column0)[i];
        const hkVector4& column2 = a.m_rotation.m_column2;
        hkReal dx = direction(0);
        hkReal dy = direction(1);
        hkReal dz = direction(2);
        column.x = dx * a.m_rotation.m_column0.x + dy * a.m_rotation.m_column0.y
            + dz * a.m_rotation.m_column0.z;
        column.y = dx * a.m_rotation.m_column1.x + dy * a.m_rotation.m_column1.y
            + dz * a.m_rotation.m_column1.z;
        column.z = dx * column2.x + dy * column2.y + dz * column2.z;
        column(3) = 0.0f;
    }
    hkVector4 origin;
    origin.setInverseRotatedInline(a.m_rotation, a.m_translation);
    m_translation.sub(origin);
}

// hkTransform::setMulEq: puts another transform in front of this one.
void hkTransform::setMulEq(const hkTransform& other)
{
    hkTransform old;
    old.set(*this);
    setMul(old, other);
}

// hkTransform::setMulMulInverse: first the way back of b, then a.
void hkTransform::setMulMulInverse(const hkTransform& a, const hkTransform& b)
{
    hkTransform inverse;
    inverse.setInverse(b);
    setMul(a, inverse);
}
