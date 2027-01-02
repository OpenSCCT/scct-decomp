// ragdoll_places.cpp -- the places and limits of the ragdoll in the terms of the game and of the physics library
#include "ragdoll_views.h"

// The place of a body in units of the game, with its turn the other way round. The name is invented.
void GetBodyMatrix(const hkTransform &Transform, FLOAT Scale, FMatrix &Result);             // 0x8a9e0

// GetBodyCoords: the place of a body as a coordinate system. The name is invented.
void GetBodyCoords(const hkTransform &Transform, FLOAT Scale, FCoords &Result)
{
    FMatrix Matrix;
    GetBodyMatrix(Transform, Scale, Matrix);
    Result = Matrix.Coords();
}

// VIEW: part of hkRagdollConstraint::Cinfo, to be joined with lib/havok/constraints/ragdoll_constraint.h. The names are invented.
struct FConeLimit : public hkRagdollConstraint::Cinfo {
    void SetConeRange(hkReal MinAngle, hkReal MaxAngle);
};

// SetConeRange: turns the twist axis to the middle of a range of angles. The cone then reaches as far as the range on both sides.
void FConeLimit::SetConeRange(hkReal MinAngle, hkReal MaxAngle)
{
    hkQuaternion Turn;
    Turn.setAxisAngle(m_planeAxisInB, -((MinAngle + MaxAngle) * 0.5f));
    m_twistAxisInB.setRotated(Turn, m_twistAxisInB);
    m_coneMinAngle = (hkReal)cos((MaxAngle - MinAngle) * 0.5f);
}
