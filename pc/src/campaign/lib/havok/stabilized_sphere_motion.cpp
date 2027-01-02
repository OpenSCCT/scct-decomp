// stabilized_sphere_motion.cpp -- hkStabilizedSphereMotion: a sphere's motion that keeps only the mean velocities
//
// The names are invented.
#include "motion.h"

int hkStabilizedSphereMotion::getType() const
{
    return TYPE_STABILIZED_SPHERE;
}

void hkStabilizedSphereMotion::stepAlone(const hkStepInfo& stepInfo)
{
    integrate(stepInfo.m_deltaTime, m_linearVelocity, m_angularVelocity);
}

hkSolvedBody* hkStabilizedSphereMotion::readSolvedBody(
    const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body)
{
    m_linearVelocity.setMul(invNumSteps, body->m_linearVelocitySum);
    m_angularVelocity.setMul(invNumSteps, body->m_angularVelocitySum);
    m_linearVelocity(3) = 0.0f;
    m_angularVelocity(3) = 0.0f;
    keepVelocities();
    integrate(stepInfo.m_deltaTime, m_linearVelocity, m_angularVelocity);
    return body + 1;
}
