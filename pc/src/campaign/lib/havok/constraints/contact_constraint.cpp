// contact_constraint.cpp -- the constraint that keeps two bodies apart at their contact points
//
// The names are invented.
#include "contact_constraint.h"
#include "../world/simulation_island.h"

// The directions of the friction at first: any that no surface is likely to have.
hkContactFriction::hkContactFriction()
{
    m_flags = 0;
    for (int i = 0; i < 7; i++) {
        unk_04[i] = 0.0f;
    }
    m_tangent.set(0.267261237f, 0.534522474f, 0.80178374f, 0.80178374f);
}

// More rows for the solver.
static inline void addRows(hkConstraintInfo& info, int sizeOfJacobians, int sizeOfSchemas, int numSolverResults)
{
    info.m_sizeOfJacobians += sizeOfJacobians;
    info.m_sizeOfSchemas += sizeOfSchemas;
    info.m_numSolverResults += numSolverResults;
}

// Frees the number of a contact point.
void hkContactIds::release(int id)
{
    m_data[id] = UNUSED;
}

// Moves the numbers on after the removal of a contact point.
void hkContactIds::indexRemoved(int index)
{
    for (int i = m_size - 1; i >= 0; i--) {
        if (m_data[i] != UNUSED && m_data[i] > index) {
            m_data[i]--;
        }
    }
}

// Gives a contact point a number, one that is free again or a new one.
int hkContactIds::add(unsigned char index)
{
    for (int i = m_size - 1; i >= 0; i--) {
        if (m_data[i] == UNUSED) {
            m_data[i] = index;
            return i;
        }
    }
    pushBack(index);
    return m_size - 1;
}

// Lists the numbers in use.
void hkContactIds::getAll(hkArray<unsigned short>& ids) const
{
    for (int i = 0; i < m_size; i++) {
        if (m_data[i] != UNUSED) {
            ids.pushBack((unsigned short)i);
        }
    }
}

// Forgets a contact point.
void hkContactConstraint::removePoint(unsigned short id)
{
    int index = m_ids[id];
    m_ids.release(id);
    int numPoints = m_properties.getSize();
    hkConstraintInfo info;
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0;
    info.m_numSolverResults = 0;
    if (numPoints == 2) {
        info.m_sizeOfSchemas += 4;
        info.m_sizeOfJacobians += 0x20;
        info.m_numSolverResults += 1;
    }
    numPoints--;
    for (int i = index; i < numPoints; i++) {
        m_properties[i] = m_properties[i + 1];
    }
    m_properties[index].unk_18 = 0;
    m_properties.setSizeUnchecked(numPoints);
    m_points.popBack();
    m_ids.indexRemoved(index);
    info.m_sizeOfSchemas += 4;
    info.m_sizeOfJacobians += 0x30;
    info.m_numSolverResults += 1;
    m_owner->removeConstraintInfo(this, info);
    m_friction.m_flags |= hkContactFriction::POINT_REMOVED;
}

// Tells how much room the rows need.
void hkContactConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfJacobians = 0;
    info.m_numSolverResults = 0;
    info.m_sizeOfSchemas = 0x18;
    int numPoints = m_properties.getSize();
    info.m_maxSizeOfJacobians = numPoints * 0x30 + 0x80;
    info.m_sizeOfJacobians = (numPoints + 2) * 0x30;
    info.m_sizeOfSchemas = numPoints * 4 + 0x2c;
    info.m_numSolverResults = numPoints + 2;
    if (numPoints >= 2) {
        addRows(info, 0x20, 4, 1);
    }
}

// Writes the rows for the solver.
void hkContactConstraint::buildRows(const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkBuildContactRows(m_points.begin(), m_points.getSize(), m_properties.begin(), &m_friction, input, output);
}

// Constructor.
hkContactConstraint::hkContactConstraint()
{
}

template hkContactPointProperties* hkArray<hkContactPointProperties>::insertAt(int i, int numElements);
