// stabilized_box_motion.cpp -- hkStabilizedBoxMotion: a box's motion that keeps only the mean velocities
//
// The names are invented.
#include "motion.h"

int hkStabilizedBoxMotion::getType() const
{
    return TYPE_STABILIZED_BOX;
}

hkStabilizedBoxMotion::hkStabilizedBoxMotion(const hkVector4& position, const hkQuaternion& rotation)
    : hkBoxMotion(position, rotation)
{
}

void hkStabilizedBoxMotion::stepAlone(const hkStepInfo& stepInfo)
{
    integrate(stepInfo.m_deltaTime, m_linearVelocity, m_angularVelocity);
}

// The solver turns about the axes of the inertia.
hkSolvedBody* hkStabilizedBoxMotion::readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body)
{
    m_linearVelocity.setMul(invNumSteps, body->m_linearVelocitySum);
    hkVector4 angular;
    angular.setRotatedInline(m_state.m_transform.m_rotation, body->m_angularVelocitySum);
    m_angularVelocity.setMul(invNumSteps, angular);
    m_linearVelocity(3) = 0.0f;
    m_angularVelocity(3) = 0.0f;
    keepVelocities();
    integrate(stepInfo.m_deltaTime, m_linearVelocity, m_angularVelocity);
    return body + 1;
}
