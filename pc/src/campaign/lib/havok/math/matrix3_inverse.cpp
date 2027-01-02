// matrix3_inverse.cpp -- hkMatrix3: sum and inverse
//
// The library's own type table names the class. The names of the functions are invented.
#include "../hk_math.h"

// Adds another matrix.
void hkMatrix3::add(const hkMatrix3& other)
{
    hkVector4& column0 = m_column0;
    hkVector4& column1 = m_column1;
    hkVector4& column2 = m_column2;
    column0.add(other.m_column0);
    column1.add(other.m_column1);
    column2.add(other.m_column2);
}

// Turns the matrix into its inverse. Returns 1 and leaves it alone when the determinant is too small.
int hkMatrix3::invert(hkReal tolerance)
{
    const hkVector4& column0 = m_column0;
    const hkVector4& column2 = m_column2;
    const hkVector4& column1 = m_column1;
    hkVector4 row0;
    hkVector4 row1;
    hkVector4 row2;
    const hkVector4& right0 = m_column2;
    const hkVector4* left0 = &m_column1;
    row0.setCross(*left0, right0);
    const hkVector4& right1 = m_column0;
    row1.setCross(m_column2, right1);
    const hkVector4* right2 = &m_column1;
    const hkVector4& left2 = m_column0;
    row2.setCross(left2, *right2);
    hkReal determinant = m_column0(0) * row0(0);
    determinant += m_column0(1) * row0(1);
    determinant += m_column0(2) * row0(2);
    if (hkMath::fabs(determinant) > tolerance * tolerance * tolerance) {
        hkReal inverse = 1.0f / determinant;
        row0.setMul(inverse);
        row1.setMul(inverse);
        row2.setMul(inverse);
        m_column0.set(row0.x, row1.x, row2.x);
        m_column1.set(row0.y, row1.y, row2.y);
        m_column2.set(row0.z, row1.z, row2.z);
        return 0;
    }
    return 1;
}
