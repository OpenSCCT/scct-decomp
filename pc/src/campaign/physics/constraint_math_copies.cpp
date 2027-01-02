// constraint_math_copies.cpp -- small functions of the Havok library that the code for constraints
// holds copies of
#include "../lib/havok/hk_math.h"

typedef void (hkVector4::*VectorScale)(hkReal);
typedef void (hkVector4::*VectorNormalize)();
typedef hkReal (hkVector4::*VectorLength)() const;
typedef void (hkVector4::*VectorCombine)(const hkVector4 &, const hkVector4 &);
typedef void (hkMatrix3::*MatrixSetRows)(const hkVector4 &, const hkVector4 &, const hkVector4 &);
typedef void (hkQuaternion::*QuaternionNormalize)();

extern const VectorScale GConstraintSetMul = &hkVector4::setMul;
extern const VectorLength GConstraintInverseLength = &hkVector4::inverseLength3;
extern const VectorNormalize GConstraintNormalize = &hkVector4::normalize3;
extern const VectorCombine GConstraintSetCross = &hkVector4::setCross;
extern const VectorCombine GConstraintSetSub = &hkVector4::setSub;
extern const VectorLength GConstraintLength = &hkVector4::length3;
extern const MatrixSetRows GConstraintSetRows = &hkMatrix3::setRows;
extern const QuaternionNormalize GConstraintNormalizeQuaternion = &hkQuaternion::normalize;

// VIEW: part of hkVector4, to be joined with lib/havok/hk_math.h
class hkConstraintVectorView : public hkVector4 {
public:
    hkConstraintVectorView(const hkVector4 &other);

    void copy(const hkVector4 &other);
    hkReal inverseLength4() const;
};

// VIEW: part of hkMatrix3, to be joined with lib/havok/hk_math.h
class hkConstraintMatrixView : public hkMatrix3 {
public:
    void setColumns(const hkVector4 &a, const hkVector4 &b, const hkVector4 &c);
};

// hkConstraintVectorView: the constructor that takes another vector over
hkConstraintVectorView::hkConstraintVectorView(const hkVector4 &other) : hkVector4(other)
{
}

// hkConstraintVectorView::copy: takes the four numbers over. The name is invented.
void hkConstraintVectorView::copy(const hkVector4 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
}

// hkConstraintVectorView::inverseLength4: one divided by the length of all four numbers, 0 for a
// zero vector. The name is invented after inverseLength3.
hkReal hkConstraintVectorView::inverseLength4() const
{
    hkReal lengthSquared = x * x + y * y + z * z + w * w;
    return lengthSquared != 0.0f ? 1.0f / (hkReal)sqrt(lengthSquared) : 0.0f;
}

// hkConstraintMatrixView::setColumns: a matrix from its three columns. The name is invented after
// setRows.
void hkConstraintMatrixView::setColumns(const hkVector4 &a, const hkVector4 &b, const hkVector4 &c)
{
    m_column0 = a;
    m_column1 = b;
    m_column2 = c;
}
