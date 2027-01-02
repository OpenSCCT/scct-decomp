// ragdoll_math_copies.cpp -- small functions of the Havok library that the code for ragdolls holds copies of
#include "../lib/havok/rigid_body.h"

typedef void (hkVector4::*VectorMultiply)(hkReal, const hkVector4 &);
typedef hkVector4 &(hkVector4::*VectorAssign)(const hkVector4 &);
typedef hkReal &(hkMatrix3::*MatrixElement)(int, int);
typedef const hkReal &(hkMatrix3::*ConstMatrixElement)(int, int) const;
typedef void (hkEntity::*EntityPush)(const hkVector4 &);

extern const VectorMultiply GSetMul = &hkVector4::setMul;
extern const VectorMultiply GAddMul = &hkVector4::addMul;
extern const MatrixElement GMatrixElement = &hkMatrix3::operator();
extern const ConstMatrixElement GConstMatrixElement = &hkMatrix3::operator();
extern const EntityPush GApplyAngularImpulse = &hkEntity::applyAngularImpulse;

// VIEW: part of hkMatrix3, to be joined with lib/havok/hk_math.h
class hkMatrix3View : public hkMatrix3 {
public:
    void copy(const hkMatrix3 &other);
    void setZero();
};

// VIEW: part of hkQuaternion, to be joined with lib/havok/hk_math.h
class hkQuaternionView : public hkQuaternion {
public:
    hkQuaternionView(const hkRotation &rotation);
    hkQuaternionView(const hkVector4 &axis, hkReal angle);
};

// VIEW: part of hkVector4, to be joined with lib/havok/hk_math.h
class hkVector4View : public hkVector4 {
public:
    void copy(const hkVector4 &other);
};

// VIEW: part of hkTransform, to be joined with lib/havok/hk_math.h
class hkTransformView {
public:
    hkTransformView &operator=(const hkTransformView &other);

    hkVector4 m_columns[4];
};

// VIEW: part of hkEntity, to be joined with lib/havok/rigid_body.h
class hkEntityView : public hkEntity {
public:
    void applyLinearImpulse(const hkVector4 &impulse);
    void applyLinearForce(const hkVector4 &force);
};

// VIEW: an object that holds a counted one; its class is not identified
class hkHolderView {
public:
    void setHeld(hkSerializable *object);

    char            unk_0[0xe8];
    hkSerializable *m_held;
};

// hkMatrix3View::copy: takes the three columns over. The name is invented.
void hkMatrix3View::copy(const hkMatrix3 &other)
{
    m_column0 = other.m_column0;
    m_column1 = other.m_column1;
    m_column2 = other.m_column2;
}

// hkMatrix3View::setZero: all elements are 0. The name is invented.
void hkMatrix3View::setZero()
{
    m_column0.setZero();
    m_column1.setZero();
    m_column2.setZero();
}

// hkQuaternionView::hkQuaternionView: the turn of a rotation matrix
hkQuaternionView::hkQuaternionView(const hkRotation &rotation)
{
    setFromRotation(rotation);
}

// hkQuaternionView::hkQuaternionView: a turn about an axis
hkQuaternionView::hkQuaternionView(const hkVector4 &axis, hkReal angle)
{
    setAxisAngle(axis, angle);
}

// hkVector4View::copy: takes the four numbers over. The name is invented.
void hkVector4View::copy(const hkVector4 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
}

// hkTransformView::operator=: takes the rotation and the translation over
hkTransformView &hkTransformView::operator=(const hkTransformView &other)
{
    m_columns[0] = other.m_columns[0];
    m_columns[1] = other.m_columns[1];
    m_columns[2] = other.m_columns[2];
    m_columns[3] = other.m_columns[3];
    return *this;
}

// hkEntityView::applyLinearImpulse: wakes the body and pushes it. The name follows the function of hkMotion.
void hkEntityView::applyLinearImpulse(const hkVector4 &impulse)
{
    activateIfNeeded();
    m_motion->applyLinearImpulse(impulse);
}

// hkEntityView::applyLinearForce: wakes the body and lets a force act on it. The name follows the function of hkMotion.
void hkEntityView::applyLinearForce(const hkVector4 &force)
{
    activateIfNeeded();
    m_motion->applyLinearForce(force);
}

// hkHolderView::setHeld: holds another object and lets the old one go. The names are invented.
void hkHolderView::setHeld(hkSerializable *object)
{
    if (object)
        object->addReference();
    if (m_held)
        m_held->removeReference();
    m_held = object;
}
