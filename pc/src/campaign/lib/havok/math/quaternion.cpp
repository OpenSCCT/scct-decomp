// quaternion.cpp -- hkQuaternion and the rotations that are made of one
//
// The library's own type table names the classes. The names of the functions are invented.
#include "../hk_math.h"

// hkQuaternion::length
hkReal hkQuaternion::length() const
{
    return m_vector.length4();
}

// hkQuaternion::hkQuaternion
hkQuaternion::hkQuaternion(hkReal x, hkReal y, hkReal z, hkReal w)
{
    m_vector.set(x, y, z, w);
}

// hkQuaternion::setAxisAngle
void hkQuaternion::setAxisAngle(const hkVector4& axis, hkReal angle)
{
    hkReal half = 0.5f * angle;
    m_vector.setMul((hkReal)sin(half), axis);
    m_vector(3) = (hkReal)cos(half);
}

// hkQuaternion::setFromRotation
void hkQuaternion::setFromRotation(const hkMatrix3& rotation)
{
    hkReal trace = rotation(0, 0) + rotation(1, 1) + rotation(2, 2);
    if (trace > 0.0f) {
        hkReal s = (hkReal)sqrt(trace + 1.0f);
        hkReal t = 0.5f / s;
        m_vector(0) = (rotation(2, 1) - rotation(1, 2)) * t;
        m_vector(1) = (rotation(0, 2) - rotation(2, 0)) * t;
        m_vector(2) = (rotation(1, 0) - rotation(0, 1)) * t;
        m_vector(3) = 0.5f * s;
    } else {
        int next[3] = { 1, 2, 0 };
        int i = 0;
        if (rotation(1, 1) > rotation(0, 0)) {
            i = 1;
        }
        if (rotation(2, 2) > rotation(i, i)) {
            i = 2;
        }
        int j = next[i];
        int k = next[j];
        hkReal s = (hkReal)sqrt(rotation(i, i) - (rotation(j, j) + rotation(k, k)) + 1.0f);
        hkReal t = 0.5f / s;
        m_vector(i) = 0.5f * s;
        m_vector(3) = (rotation(k, j) - rotation(j, k)) * t;
        m_vector(j) = (rotation(j, i) + rotation(i, j)) * t;
        m_vector(k) = (rotation(k, i) + rotation(i, k)) * t;
    }
}

// hkQuaternion::isOk: whether all numbers are numbers and the length is 1.
hkBool hkQuaternion::isOk() const
{
    hkBool numbers = m_vector.isOk4();
    bool unit = hkMath::fabs(m_vector.length4() - 1.0f) < 0.001f;
    return numbers && unit;
}

// hkRotation::set
void hkRotation::set(const hkQuaternion& rotation)
{
    const hkVector4& q = rotation.m_vector;
    hkReal x2 = q.x + q.x;
    hkReal y2 = q.y + q.y;
    hkReal z2 = q.z + q.z;
    hkReal xx = q.x * x2;
    hkReal xy = q.x * y2;
    hkReal xz = q.x * z2;
    hkReal yy = q.y * y2;
    hkReal yz = q.y * z2;
    hkReal zz = q.z * z2;
    hkReal wx = q.w * x2;
    hkReal wy = q.w * y2;
    hkReal wz = q.w * z2;
    m_column0.set(1.0f - (yy + zz), xy + wz, xz - wy);
    m_column1.set(xy - wz, 1.0f - (xx + zz), yz + wx);
    m_column2.set(xz + wy, yz - wx, 1.0f - (xx + yy));
}

// hkRotation::setAxisAngle
void hkRotation::setAxisAngle(const hkVector4& axis, hkReal angle)
{
    hkQuaternion rotation;
    rotation.setAxisAngle(axis, angle);
    set(rotation);
}
