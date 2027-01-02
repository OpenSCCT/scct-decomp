// breakable_joint.cpp -- a constraint that gives way to a strong force
//
// The names of the functions are invented where the class table of the library does not give them.
#include "../hk_world.h"
#include "wrapping_joints.h"

// Takes the strength and the state from a construction record.
void hkBreakableConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_isBroken = cinfo.m_isBroken;
    m_thresholdSqrd = cinfo.m_thresholdSqrd;
    m_removeWhenBroken = cinfo.m_removeWhenBroken;
}

// Fills a construction record.
void hkBreakableConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_isBroken = m_isBroken;
    cinfo.m_thresholdSqrd = m_thresholdSqrd;
    cinfo.m_removeWhenBroken = m_removeWhenBroken;
    cinfo.m_constraint = m_constraint;
    cinfo.m_world = m_world;
}

// Takes the values of a construction record over, those of the base class first.
void hkBreakableConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}

// Destructor: lets the other constraint go.
hkBreakableConstraint::~hkBreakableConstraint()
{
    m_constraint->removeReference();
}

// Tells the solver about the constraint without any rows.
void hkBreakableConstraint::buildNoRows(const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkConstraintResult* results = m_constraint->getResults();
    m_constraint->getNumResults();
    hkBeginConstraint(input, output, results, sizeof(hkConstraintResult));
}

// The results of the other constraint.
hkConstraintResult* hkBreakableConstraint::getResults()
{
    return m_constraint->getResults();
}

// How many results the other constraint has.
int hkBreakableConstraint::getNumResults() const
{
    return m_constraint->getNumResults();
}

// Asks the other constraint.
hkBool hkBreakableConstraint::needsCallback() const
{
    return m_constraint->needsCallback();
}

// The number of this kind of constraint.
int hkBreakableConstraint::getType() const
{
    return 12;
}

// The room of the other constraint.
void hkBreakableConstraint::getInfo(hkConstraintInfo& info) const
{
    m_constraint->getInfo(info);
}

// Looks whether the last step was too much for the constraint. A broken one has no rows.
void hkBreakableConstraint::buildRows(const hkConstraintInput& input, hkConstraintOutput& output)
{
    if (!m_isBroken) {
        hkConstraintResult* results = m_constraint->getResults();
        int numResults = m_constraint->getNumResults();
        hkReal sum = 0.0f;
        for (int i = 0; i < numResults; ++i) {
            sum += results[i].m_impulse * results[i].m_impulse;
        }
        if (sum > m_thresholdSqrd) {
            m_isBroken = true;
            if (m_listener) {
                hkConstraintBrokenEvent event;
                event.m_constraint = m_constraint;
                event.m_impulse = (hkReal)sqrt(sum);
                event.m_removed = m_removeWhenBroken;
                m_listener->constraintBroken(event);
            }
        }
    }
    if (m_isBroken && m_removeWhenBroken) {
        buildNoRows(input, output);
        m_world->removeConstraint(this);
    } else if (!m_isBroken) {
        hkConstraintResult* results = m_constraint->getResults();
        int numResults = m_constraint->getNumResults();
        for (int i = 0; i < numResults; ++i) {
            results[i].m_impulse = 0.0f;
        }
        m_constraint->buildRows(input, output);
    } else {
        buildNoRows(input, output);
    }
}

// Constructor from a construction record.
hkBreakableConstraint::hkBreakableConstraint(const Cinfo& cinfo)
{
    m_constraint = cinfo.m_constraint;
    m_constraint->addReference();
    m_world = cinfo.m_world;
    m_listener = 0;
    setBodyA(m_constraint->getBodyA());
    setBodyB(m_constraint->getBodyB());
    m_userData = cinfo.m_userData;
    setFromCinfo(cinfo);
}

// Constructor: takes the other constraint with the usual strength.
hkBreakableConstraint::hkBreakableConstraint(hkConstraint* constraint, hkWorld* world)
{
    m_constraint = constraint;
    m_constraint->addReference();
    m_world = world;
    m_listener = 0;
    setBodyA(m_constraint->getBodyA());
    setBodyB(m_constraint->getBodyB());
    Cinfo cinfo;
    setFromCinfo(cinfo);
}
