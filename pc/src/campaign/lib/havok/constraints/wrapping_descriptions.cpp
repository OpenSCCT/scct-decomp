// wrapping_descriptions.cpp -- what the library knows about the constraints around others and the ball and socket
//
// Each class hands five functions and a list of members to its description. The names of the members are the
// library's.
#include "../cinfo_functions.h"
#include "ball_and_socket_joint.h"
#include "wrapping_joints.h"

// Constructor of the construction record: whole, and it stays in the world when it breaks.
hkBreakableConstraint::Cinfo::Cinfo()
{
    m_isBroken = false;
    m_thresholdSqrd = 100.0f;
    m_removeWhenBroken = false;
    m_world = 0;
    m_constraint = 0;
}

// Constructor of the construction record: a soft constraint.
hkMalleableConstraint::Cinfo::Cinfo()
{
    m_tau = 0.01f;
    m_damping = 0.001f;
    m_constraint = 0;
}

// Constructor of the construction record: the two points are the middles of the bodies.
hkBallAndSocketConstraint::Cinfo::Cinfo()
{
    m_pivotInA.setZero();
    m_pivotInB.setZero();
}

template void hkCinfoFunctionsOf<hkBreakableConstraint>::initCinfoFunc(void* cinfo);
template void hkCinfoFunctionsOf<hkMalleableConstraint>::initCinfoFunc(void* cinfo);
template void hkCinfoFunctionsOf<hkBallAndSocketConstraint>::initCinfoFunc(void* cinfo);
